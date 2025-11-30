// mqqt_web_app_fixed_portable.cpp
// Compile (Linux): g++ -std=c++17 mqqt_web_app_fixed_portable.cpp -lpthread -o mqqt_web_app
// Compile (Windows): g++ -std=c++17 mqqt_web_app_fixed_portable.cpp -lws2_32 -o mqqt_web_app.exe
// Requires crow_all.h in include path

#include "crow.h"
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
#include <cstring>
#include <future>
#include <string_view>

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET socket_t;
#define close_socket closesocket
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
typedef int socket_t;
#define INVALID_SOCKET (-1)
#define close_socket close
#endif

using namespace std::string_literals;

// === Data Structures ===
struct Message {
    std::string id;
    std::string status;
    std::string command;
    std::string username;
    std::string login;
    std::map<std::string, std::string> raw;
};

struct Outgoing {
    std::string topic;
    std::string payload;
};

// Queues
std::queue<Message> senderQueue;
std::queue<Outgoing> mqttOutQueue;
std::queue<Message> receiverExecQueue;

std::mutex mtx;
std::condition_variable cv_sender_to_mqtt;
std::condition_variable cv_mqtt_to_receiver;
std::atomic<bool> running(true);

// Shared data
Message lastReceived;
std::mutex lastReceivedMtx;

std::map<std::string, std::vector<std::string>> device_map;
std::mutex device_map_mtx;

// Config
struct Config {
    std::string sender_user;
    std::string sender_login;
    std::string receiver_user;
    std::string receiver_login;
    std::string host = "127.0.0.1";
    int port = 1883;
    int web_port = 18084;
    std::string client_id = "cpp_client_crow";
} conf;

// === Helpers ===
static inline std::string trim(const std::string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

bool read_conf(const std::string &path) {
    std::ifstream f(path);
    if (!f.is_open()) return false;
    std::string line, section;
    while (std::getline(f, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            section = line;
            continue;
        }
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;
        std::string key = trim(line.substr(0, pos));
        std::string val = trim(line.substr(pos + 1));
        if (section.find("sender") != std::string::npos) {
            if (key == "username") conf.sender_user = val;
            if (key == "login") conf.sender_login = val;
        } else if (section.find("receiver") != std::string::npos) {
            if (key == "username") conf.receiver_user = val;
            if (key == "login") conf.receiver_login = val;
        } else if (section.find("conf_glob") != std::string::npos) {
            if (key == "host") conf.host = val;
            else if (key == "port") conf.port = std::stoi(val);
            else if (key == "web_port") conf.web_port = std::stoi(val);
            else if (key == "client_id") conf.client_id = val;
        }
    }
    return true;
}

std::string mapToJsonString(const std::map<std::string, std::string> &m) {
    crow::json::wvalue w;
    for (auto &p : m) w[p.first] = p.second;
    return w.dump();
}

// === MQTT Simulation Threads ===
void mqtt_publish_thread(std::string host, int port) {
    std::cout << "[MQTT] Publisher started for " << host << ":" << port << "\n";
    while (running) {
        Message msg;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv_sender_to_mqtt.wait_for(lock, std::chrono::milliseconds(200),
                                       [] { return !senderQueue.empty() || !running; });
            if (!running) break;
            if (senderQueue.empty()) continue;
            msg = senderQueue.front();
            senderQueue.pop();
        }
        std::cout << "[MQTT] PUBLISH id=" << msg.id << " cmd=" << msg.command << "\n";

        // Simulate local delivery
        {
            std::lock_guard<std::mutex> lk(mtx);
            receiverExecQueue.push(msg);
        }
        cv_mqtt_to_receiver.notify_one();
    }
    std::cout << "[MQTT] Publisher stopped\n";
}

void receiver_thread() {
    while (running) {
        Message msg;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv_mqtt_to_receiver.wait_for(lock, std::chrono::milliseconds(300),
                                         [] { return !receiverExecQueue.empty() || !running; });
            if (!running) break;
            if (receiverExecQueue.empty()) continue;
            msg = receiverExecQueue.front();
            receiverExecQueue.pop();
        }

        std::cout << "[RECEIVER] Executing id=" << msg.id << " cmd=" << msg.command << "\n";

        std::string local_response = "ok";
        {
            std::lock_guard<std::mutex> dm(device_map_mtx);
            auto &vec = device_map[msg.id];
            if (vec.size() < 2) vec.resize(2);
            vec[0] = "updated";
            vec[1] = "not alarmed";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(150));

        {
            std::lock_guard<std::mutex> lk(lastReceivedMtx);
            lastReceived = msg;
            lastReceived.raw["local_response"] = local_response;
        }

        // Queue outgoing response
        {
            std::lock_guard<std::mutex> lk(mtx);
            Outgoing o;
            o.topic = "device/" + msg.id + "/resp";
            o.payload = mapToJsonString({{"id", msg.id}, {"response", local_response}});
            mqttOutQueue.push(o);
        }
        cv_sender_to_mqtt.notify_one();
    }
    std::cout << "[RECEIVER] stopped\n";
}

void send_receiver_thread() {
    while (running) {
        Outgoing o;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv_sender_to_mqtt.wait_for(lock, std::chrono::milliseconds(200),
                                       [] { return !mqttOutQueue.empty() || !running; });
            if (!running) break;
            if (mqttOutQueue.empty()) continue;
            o = mqttOutQueue.front();
            mqttOutQueue.pop();
        }
        std::cout << "[SENDREC] Published response topic=" << o.topic
                  << " payload=" << o.payload << "\n";
    }
    std::cout << "[SENDREC] stopped\n";
}

// === CROW Web Server (Graceful Shutdown) ===
std::shared_ptr<crow::SimpleApp> webApp;
std::unique_ptr<std::thread> webThread;

void web_thread_func(int web_port) {
    webApp = std::make_shared<crow::SimpleApp>();

    CROW_ROUTE((*webApp), "/api/getdevice/<string>")
    ([](const crow::request &, std::string id) {
        crow::json::wvalue w;
        std::lock_guard<std::mutex> lg(device_map_mtx);
        if (device_map.count(id)) {
            auto &v = device_map[id];
            w["value"] = v.size() > 0 ? v[0] : "";
            w["status"] = v.size() > 1 ? v[1] : "";
        } else {
            w["value"] = "";
            w["status"] = "";
        }
        return crow::response{w};
    });

    CROW_ROUTE((*webApp), "/api/send").methods("POST"_method)
    ([](const crow::request &req) {
        auto j = crow::json::load(req.body);
        if (!j) return crow::response(400, "invalid json");
        Message m;
        m.id = j.has("id") ? j["id"].s() : std::string (std::move("unknown"));
        m.command = j.has("cmd") ? j["cmd"].s() :  std::string (std::move("get"));
        {
            std::lock_guard<std::mutex> lk(mtx);
            senderQueue.push(m);
        }
        cv_sender_to_mqtt.notify_one();
        return crow::response(200, "queued");
    });

    std::cout << "[WEB] Starting on port " << web_port << "...\n";
    webApp->port(static_cast<uint16_t>(web_port))
          .multithreaded()
          .server_name("MQTTWeb"s)
          .loglevel(crow::LogLevel::Info)
          .run_async();
}

void stop_web_server() {
    if (webApp) {
        std::cout << "[WEB] Stopping Crow server...\n";
        webApp->stop();
    }
    if (webThread && webThread->joinable()) webThread->join();
}

// === MAIN ===
int main() {
    read_conf("CONF.txt"s);
    std::cout << "CONF: host=" << conf.host << " port=" << conf.port
              << " web_port=" << conf.web_port << "\n";

    {
        std::lock_guard<std::mutex> lg(device_map_mtx);
        device_map["Q04555581"] = {"initial_value", "not alarmed"};
    }

    std::thread mqttPub(mqtt_publish_thread, conf.host, conf.port);
    std::thread receiver(receiver_thread);
    std::thread sendRec(send_receiver_thread);

    webThread = std::make_unique<std::thread>(web_thread_func, conf.web_port);

    std::cout << "Press ENTER to stop...\n";
    std::cin.get();

    running = false;
    cv_sender_to_mqtt.notify_all();
    cv_mqtt_to_receiver.notify_all();

    stop_web_server();

    if (mqttPub.joinable()) mqttPub.join();
    if (receiver.joinable()) receiver.join();
    if (sendRec.joinable()) sendRec.join();

    std::cout << "[MAIN] Shutdown complete.\n";
    return 0;
}
