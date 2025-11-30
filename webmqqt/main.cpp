#include <crow.h>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <map>

#if defined(_WIN32)
#include <WinSock2.h>
#include <WS2tcpip.h>
#else
#include <arpa/inet.h>
#include <unistd.h>
#endif
typedef int SOCKET  ;
struct Command { std::string topic; std::string message; };

std::queue<Command> commandQueue;
std::mutex queueMutex;
std::condition_variable queueCond;
std::atomic<bool> running(true);

struct Config {
    std::map<std::string, std::string> sender;
    std::map<std::string, std::string> reciver;
    std::map<std::string, std::string> global;
};

Config loadConfig(const std::string &filename) {
    Config conf;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Cannot open " << filename << "\n";
        return conf;
    }
    std::string line, section;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (line[0] == '[') { section = line; continue; }
        size_t pos = line.find('=');
        if (pos == std::string::npos) continue;
        std::string key = line.substr(0, pos);
        std::string val = line.substr(pos + 1);
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        val.erase(0, val.find_first_not_of(" \t"));
        val.erase(val.find_last_not_of(" \t") + 1);

        if (section == "[#sender]") conf.sender[key] = val;
        else if (section == "[#reciver]") conf.reciver[key] = val;
        else if (section == "[#conf_glob]") conf.global[key] = val;
    }
    return conf;
}

void mqtt_sender_thread(const std::string &ip, int port) {
#if defined(_WIN32)
    WSADATA w; WSAStartup(MAKEWORD(2,2), &w);
#endif
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return;
    }
    std::cout << "[MQTT] Connected to " << ip << ":" << port << "\n";

    while (running) {
        std::unique_lock<std::mutex> lk(queueMutex);
        queueCond.wait(lk, [] { return !commandQueue.empty() || !running; });
        while (!commandQueue.empty()) {
            Command c = commandQueue.front(); commandQueue.pop();
            lk.unlock();
            std::string msg = "{\"topic\":\"" + c.topic + "\",\"message\":\"" + c.message + "\"}";
            send(sock, msg.c_str(), msg.size(), 0);
            std::cout << "[MQTT] Sent: " << msg << "\n";
            lk.lock();
        }
    }

#if defined(_WIN32)
    closesocket(sock); WSACleanup();
#else
    close(sock);
#endif
}

std::string readFile(const std::string &path) {
    std::ifstream f(path);
    if (!f.is_open()) return "<h4>Missing file: " + path + "</h4>";
    std::stringstream buf; buf << f.rdbuf(); return buf.str();
}

void web_server(int port) {
    crow::SimpleApp app;

    CROW_ROUTE(app, "/")([] { return readFile("index.html"); });
    CROW_ROUTE(app, "/sender")([] { return readFile("scriptsender.html"); });
    CROW_ROUTE(app, "/reciver")([] { return readFile("scriptreciver.html"); });

    CROW_ROUTE(app, "/api/send").methods(crow::HTTPMethod::Post)
    ([](const crow::request &req) {
        auto x = crow::json::load(req.body);
        if (!x) return crow::response(400);
        Command c{ x["topic"].s(), x["message"].s() };
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            commandQueue.push(c);
        }
        queueCond.notify_one();
        return crow::response(200, "Queued");
    });

    app.port(port).multithreaded().run();
}

int main() {
    Config cfg = loadConfig("CONF.txt");
    std::string host = cfg.global["host"].empty() ? "127.0.0.1" : cfg.global["host"];
    int port = cfg.global["port"].empty() ? 1883 : std::stoi(cfg.global["port"]);
    int web_port = cfg.global["web_port"].empty() ? 18084 : std::stoi(cfg.global["web_port"]);

    std::cout << "[CONF] Sender: " << cfg.sender["username"] << " | " << cfg.sender["login"] << "\n";
    std::cout << "[CONF] Reciver: " << cfg.reciver["username"] << " | " << cfg.reciver["login"] << "\n";
    std::cout << "[CONF] Broker: " << host << ":" << port << " Web: " << web_port << "\n";

    std::thread t1(mqtt_sender_thread, host, port);
    std::thread t2(web_server, web_port);

    std::cin.get();
    running = false;
    queueCond.notify_all();
    t1.join();
    t2.detach();
}
