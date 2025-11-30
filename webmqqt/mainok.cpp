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
#include <chrono>
#include <vector>
#include <map>

#if defined(_WIN32)
#include <WinSock2.h>
#include <WS2tcpip.h>
#else
#include <arpa/inet.h>
#include <unistd.h>
#endif

struct Command {
    std::string topic;
    std::string message;
};

// Shared state
std::queue<Command> commandQueue;
std::mutex queueMutex;
std::condition_variable queueCond;
std::atomic<bool> running(true);

struct Config {
    std::map<std::string, std::string> sender;
    std::map<std::string, std::string> reciver;
    std::map<std::string, std::string> global;
};

// Read CONF.txt and parse sections
Config loadConfig(const std::string &filename) {
    Config conf;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Cannot open config file: " << filename << "\n";
        return conf;
    }

    std::string line, section;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        if (line[0] == '[') {
            size_t end = line.find(']');
            section = line.substr(1, end - 1);
            continue;
        }
        size_t pos = line.find('=');
        if (pos == std::string::npos) continue;
        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        if (section == "#sender")
            conf.sender[key] = value;
        else if (section == "#reciver")
            conf.reciver[key] = value;
        else if (section == "#conf_glob")
            conf.global[key] = value;
    }
    return conf;
}

// Simple MQTT sender
void mqtt_sender_thread(const std::string &server_ip, int port) {
#if defined(_WIN32)
    WSADATA ws;
    WSAStartup(MAKEWORD(2, 2), &ws);
#endif
    int  sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); return; }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip.c_str(), &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("connect");
#if defined(_WIN32)
        closesocket(sock);
        WSACleanup();
#endif
        return;
    }

    std::cout << "[MQTT] Connected to broker " << server_ip << ":" << port << "\n";

    while (running) {
        std::unique_lock<std::mutex> lock(queueMutex);
        queueCond.wait(lock, [] { return !commandQueue.empty() || !running; });

        while (!commandQueue.empty()) {
            Command cmd = commandQueue.front();
            commandQueue.pop();
            lock.unlock();

            std::stringstream payload;
            payload << "{\"topic\":\"" << cmd.topic << "\",\"message\":\"" << cmd.message << "\"}";
            std::cout << "[MQTT] Sending " << payload.str() << "\n";

            // Simulate MQTT publish
            send(sock, payload.str().c_str(), payload.str().size(), 0);
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            lock.lock();
        }
    }

#if defined(_WIN32)
    closesocket(sock);
    WSACleanup();
#else
    close(sock);
#endif
    std::cout << "[MQTT] Disconnected\n";
}

// Serve HTML from external file
std::string readFile(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) return "<h3>File not found: " + path + "</h3>";
    std::stringstream buf;
    buf << file.rdbuf();
    return buf.str();
}

// Web server
void web_server_thread(int web_port) {
    crow::SimpleApp app;

    // Serve main pages
    CROW_ROUTE(app, "/")([] { return readFile("index.html"); });
    CROW_ROUTE(app, "/sender")([] { return readFile("scriptsender.html"); });
    CROW_ROUTE(app, "/reciver")([] { return readFile("scriptreciver.html"); });

    // Send command API
    CROW_ROUTE(app, "/api/send").methods(crow::HTTPMethod::Post)([](const crow::request &req) {
        auto data = crow::json::load(req.body);
        if (!data) return crow::response(400, "Bad JSON");
        Command cmd{ data["topic"].s(), data["message"].s() };
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            commandQueue.push(cmd);
        }
        queueCond.notify_one();
        return crow::response(200, "Queued");
    });

    app.port(web_port).multithreaded().run();
}

int main() {
    Config cfg = loadConfig("CONF.txt");
    std::string host = cfg.global["host"].empty() ? "127.0.0.1" : cfg.global["host"];
    int port = cfg.global["port"].empty() ? 1883 : std::stoi(cfg.global["port"]);
    int web_port = cfg.global["web_port"].empty() ? 18084 : std::stoi(cfg.global["web_port"]);

    std::cout << "[CONF] Sender: " << cfg.sender["username"] << " / " << cfg.sender["login"] << "\n";
    std::cout << "[CONF] Reciver: " << cfg.reciver["username"] << " / " << cfg.reciver["login"] << "\n";
    std::cout << "[CONF] Host: " << host << ":" << port << "  Web port: " << web_port << "\n";

    std::thread mqttThread(mqtt_sender_thread, host, port);
    std::thread webThread(web_server_thread, web_port);

    std::cout << "Press ENTER to quit...\n";
    std::cin.get();
    running = false;
    queueCond.notify_all();

    mqttThread.join();
    webThread.detach();
    return 0;
}
