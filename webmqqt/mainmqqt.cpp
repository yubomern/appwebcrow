#include <iostream>
#include <thread>
#include <mutex>
#include <map>
#include <fstream>
#include <sstream>
#include <condition_variable>
#include <atomic>
#include <cstring>
#include <netinet/in.h>
#include <unistd.h>
#include "crow.h"

// ---------- Singleton Logger ----------
class Logger {
public:
    static Logger& instance() {
        static Logger logger;
        return logger;
    }
    void log(const std::string& msg) {
        std::lock_guard<std::mutex> lock(mu_);
        std::cout << msg << std::endl;
        logs_.push_back(msg);
    }
    std::vector<std::string> getLogs() {
        std::lock_guard<std::mutex> lock(mu_);
        return logs_;
    }
private:
    std::mutex mu_;
    std::vector<std::string> logs_;
};

// ---------- Config Loader ----------
struct Config {
    int web_port;
    int tcp_port;
    std::string sender_login, sender_password;
    std::string receiver_login, receiver_password;
    std::string IDCodeAppariel, IDClient, arg, IDPARTITION;

    void load(const std::string& path) {
        std::ifstream f(path);
        std::string line;
        while (std::getline(f, line)) {
            auto pos = line.find('=');
            if (pos == std::string::npos) continue;
            std::string key = line.substr(0, pos);
            std::string val = line.substr(pos + 1);
            if (key == "port_web") web_port = std::stoi(val);
            else if (key == "tcp_port") tcp_port = std::stoi(val);
            else if (key == "sender_login") sender_login = val;
            else if (key == "sender_password") sender_password = val;
            else if (key == "receiver_login") receiver_login = val;
            else if (key == "receiver_password") receiver_password = val;
            else if (key == "IDCodeAppariel") IDCodeAppariel = val;
            else if (key == "IDClient") IDClient = val;
            else if (key == "arg") arg = val;
            else if (key == "IDPARTITION") IDPARTITION = val;
        }
    }
};

// ---------- Global Client Storage ----------
struct Client {
    int socket;
    std::string username;
};
std::mutex clients_mu;
std::map<std::string, Client> clients;
Config cfg;
std::atomic<bool> running{true};

// ---------- TCP Handling ----------
void handle_client(int client_sock, sockaddr_in client_addr) {
    char buffer[1024];
    std::string username;
    while (running) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) break;
        std::string msg(buffer);

        if (msg.find("LOGIN") == 0) {
            std::istringstream ss(msg);
            std::string cmd, user, pass;
            ss >> cmd >> user >> pass;

            if ((user == cfg.sender_login && pass == cfg.sender_password) ||
                (user == cfg.receiver_login && pass == cfg.receiver_password)) {
                username = user;
                {
                    std::lock_guard<std::mutex> lock(clients_mu);
                    clients[user] = {client_sock, user};
                }
                send(client_sock, "LOGIN_OK\n", 9, 0);
                Logger::instance().log("[LOGIN] " + user + " connected.");
            } else {
                send(client_sock, "LOGIN_FAIL\n", 11, 0);
            }
        } else if (msg.find("SEND") == 0) {
            std::istringstream ss(msg);
            std::string cmd, target, payload;
            ss >> cmd >> target;
            getline(ss, payload);
            std::lock_guard<std::mutex> lock(clients_mu);
            if (clients.count(target)) {
                send(clients[target].socket, payload.c_str(), payload.size(), 0);
                Logger::instance().log("[SEND] " + username + " -> " + target + " : " + payload);
            } else {
                send(client_sock, "TARGET_NOT_FOUND\n", 17, 0);
            }
        }
    }
    close(client_sock);
    std::lock_guard<std::mutex> lock(clients_mu);
    clients.erase(username);
    Logger::instance().log("[DISCONNECT] " + username);
}

void tcp_server() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(cfg.tcp_port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_sock, (sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_sock, 5);
    Logger::instance().log("TCP Server listening on port " + std::to_string(cfg.tcp_port));

    while (running) {
        sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(server_sock, (sockaddr*)&client_addr, &client_len);
        std::thread(handle_client, client_sock, client_addr).detach();
    }
    close(server_sock);
}

// ---------- Crow Web Dashboard ----------
void start_dashboard() {
    crow::SimpleApp app;

    CROW_ROUTE(app, "/")([] {
        std::ifstream f("test.html");
        std::stringstream buffer;
        buffer << f.rdbuf();
        return buffer.str();
    });

    CROW_ROUTE(app, "/api/clients")([] {
        crow::json::wvalue resp;
        std::lock_guard<std::mutex> lock(clients_mu);
        int i = 0;
        for (auto& [user, client] : clients)
            resp[i++] = user;
        return resp;
    });

    CROW_ROUTE(app, "/api/trace")([] {
        crow::json::wvalue resp;
        auto logs = Logger::instance().getLogs();
        int i = 0;
        for (auto& log : logs)
            resp[i++] = log;
        return resp;
    });

    Logger::instance().log("Web dashboard running on port " + std::to_string(cfg.web_port));
    app.port(cfg.web_port).multithreaded().run();
}

// ---------- Main ----------
int main() {
    cfg.load("config.txt");
    std::thread tcpThread(tcp_server);
    start_dashboard();
    tcpThread.join();
    return 0;
}
