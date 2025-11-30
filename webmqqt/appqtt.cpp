#include "crow.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <mutex>
#include <map>
#include <condition_variable>
#include <atomic>
#include <sstream>
#include <chrono>
#include <vector>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

//-------------------------------------------------------------
// Singleton Logger
//-------------------------------------------------------------
class Logger {
private:
    std::mutex mtx;
    std::ofstream logfile;
    Logger() { logfile.open("logs/app.log", std::ios::app); }
public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }
    void log(const std::string& msg) {
        std::lock_guard<std::mutex> lock(mtx);
        auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        logfile << std::ctime(&now) << " : " << msg << std::endl;
        std::cout << msg << std::endl;
    }
};

//-------------------------------------------------------------
// Config Loader
//-------------------------------------------------------------
struct Config {
    std::string server_ip;
    int server_port;
    int port_web;
    std::string sender_login, sender_password;
    std::string receiver_login, receiver_password;
    std::string IDClient, IDCodeAppariel, IDPartition, arg;
};

Config loadConfig(const std::string& path) {
    Config cfg;
    std::ifstream file(path);
    std::string line;
    while (getline(file, line)) {
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;
        std::string key = line.substr(0, pos);
        std::string val = line.substr(pos + 1);
        if (key == "server_ip") cfg.server_ip = val;
        else if (key == "server_port") cfg.server_port = stoi(val);
        else if (key == "port_web") cfg.port_web = stoi(val);
        else if (key == "sender_login") cfg.sender_login = val;
        else if (key == "sender_password") cfg.sender_password = val;
        else if (key == "receiver_login") cfg.receiver_login = val;
        else if (key == "receiver_password") cfg.receiver_password = val;
        else if (key == "IDClient") cfg.IDClient = val;
        else if (key == "IDCodeAppariel") cfg.IDCodeAppariel = val;
        else if (key == "IDPartition") cfg.IDPartition = val;
        else if (key == "arg") cfg.arg = val;
    }
    return cfg;
}

//-------------------------------------------------------------
// Client Session + Factory
//-------------------------------------------------------------
struct ClientSession {
    std::string username;
    std::string type; // sender or receiver
    bool connected = false;
};

class ClientFactory {
    std::map<std::string, ClientSession> clients;
    std::mutex mtx;
public:
    void addClient(const std::string& user, const std::string& type) {
        std::lock_guard<std::mutex> lock(mtx);
        clients[user] = {user, type, true};
        Logger::getInstance().log("[Client] " + user + " connected as " + type);
    }
    std::vector<ClientSession> list() {
        std::lock_guard<std::mutex> lock(mtx);
        std::vector<ClientSession> list;
        for (auto& [_, c] : clients) list.push_back(c);
        return list;
    }
};

ClientFactory factory;
std::condition_variable cv;
std::mutex cv_mtx;
std::atomic<bool> running(true);

//-------------------------------------------------------------
// TCP Socket Thread (Receiver/Listener)
//-------------------------------------------------------------
void socketServer(const Config& cfg) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr{}, clientAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr(cfg.server_ip.c_str());
    serverAddr.sin_port = htons(cfg.server_port);

    if (bind(sockfd, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        Logger::getInstance().log("[Error] Bind failed.");
        return;
    }
    listen(sockfd, 5);
    Logger::getInstance().log("[Socket] Listening on port " + std::to_string(cfg.server_port));

    while (running) {
        socklen_t len = sizeof(clientAddr);
        int clientSock = accept(sockfd, (sockaddr*)&clientAddr, &len);
        if (clientSock < 0) continue;
        std::thread([clientSock]() {
            char buffer[1024];
            while (true) {
                ssize_t bytes = recv(clientSock, buffer, sizeof(buffer) - 1, 0);
                if (bytes <= 0) break;
                buffer[bytes] = '\0';
                Logger::getInstance().log(std::string("[Received] ") + buffer);
            }
            close(clientSock);
        }).detach();
    }
    close(sockfd);
}

//-------------------------------------------------------------
// Main Web Application
//-------------------------------------------------------------
int main() {
    Config cfg = loadConfig("config.txt");
    Logger::getInstance().log("Starting EQMx Server...");
    std::thread(socketServer, cfg).detach();

    crow::SimpleApp app;

    CROW_ROUTE(app, "/")([]() {
        return crow::response(200, "<h2>EQMx Dashboard</h2><a href='/sender'>Sender</a> | <a href='/receiver'>Receiver</a>");
    });

    CROW_ROUTE(app, "/sender")([]() {
        std::ifstream f("web/sender.html");
        std::stringstream ss; ss << f.rdbuf();
        return crow::response(ss.str());
    });

    CROW_ROUTE(app, "/receiver")([]() {
        std::ifstream f("web/receiver.html");
        std::stringstream ss; ss << f.rdbuf();
        return crow::response(ss.str());
    });

    CROW_ROUTE(app, "/api/login").methods("POST"_method)
    ([&cfg](const crow::request& req){
        auto body = crow::json::load(req.body);
        std::string user = body["username"].s();
        std::string pass = body["password"].s();
        std::string role = body["role"].s();

        bool ok = (role == "sender" && user == cfg.sender_login && pass == cfg.sender_password) ||
                  (role == "receiver" && user == cfg.receiver_login && pass == cfg.receiver_password);

        if (ok) {
            factory.addClient(user, role);
            return crow::response(200, "Login OK");
        } else return crow::response(403, "Invalid credentials");
    });

    CROW_ROUTE(app, "/api/clients")([](){
        auto clients = factory.list();
        crow::json::wvalue json;
        for (size_t i = 0; i < clients.size(); ++i) {
            json[i]["username"] = clients[i].username;
            json[i]["type"] = clients[i].type;
        }
        return crow::response(json);
    });

    CROW_ROUTE(app, "/api/trace")([](){
        std::ifstream log("logs/app.log");
        std::stringstream ss; ss << log.rdbuf();
        return crow::response(ss.str());
    });

    app.port(cfg.port_web).multithreaded().run();
}
