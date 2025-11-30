// mqtt_web_html.cpp
// Compile (Linux): g++ mqtt_web_html.cpp -o mqtt_web_html -lpthread
// Requires crow_all.h (https://github.com/CrowCpp/Crow/releases)

#include "crow.h"
#include <iostream>
#include <map>
#include <string>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <queue>
#include <atomic>
#include <sstream>

struct Message {
    std::string id;
    std::string command;
    std::map<std::string, std::string> args;
};

std::mutex mtx;
std::condition_variable cv;
std::queue<Message> msgQueue;
std::map<std::string, std::string> device_map;
std::atomic<bool> running(true);

std::string mapToJson(const std::map<std::string, std::string>& m) {
    crow::json::wvalue w;
    for (auto &kv : m) w[kv.first] = kv.second;
    std::ostringstream os; os << w.dump();
    return os.str();
}

void receiver_thread() {
    while (running) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait_for(lock, std::chrono::milliseconds(300), []{ return !msgQueue.empty() || !running; });
        if (!running) break;
        if (msgQueue.empty()) continue;

        Message msg = msgQueue.front();
        msgQueue.pop();
        lock.unlock();

        std::cout << "[RECEIVER] Executing command for ID=" << msg.id << " CMD=" << msg.command << "\n";

        // Simulate a device operation
        std::string result;
        if (msg.command == "setdevice") {
            std::string arg = msg.args.count("arg") ? msg.args.at("arg") : "0";
            {
                std::lock_guard<std::mutex> lg(mtx);
                device_map[msg.id] = arg;
            }
            result = "Device " + msg.id + " updated to value " + arg;
        } else if (msg.command == "getdevice") {
            std::lock_guard<std::mutex> lg(mtx);
            result = device_map.count(msg.id) ? device_map[msg.id] : "unknown";
        } else {
            result = "Unknown command";
        }

        std::cout << "[RECEIVER] " << result << std::endl;
    }
}

int main() {
    crow::SimpleApp app;

    // Preload one device
    device_map["Q04555581"] = "1310";

    // --- Web routes ---

    // HTML: sender interface
    CROW_ROUTE(app, "/sender")
    ([]{
        std::ostringstream os;
        os << "<html><head><title>Sender</title></head><body>";
        os << "<h2>MQTT Sender (C++)</h2>";
        os << "<form id='form'><input name='id' placeholder='IDCodeAppareil' value='Q04555581'><br>"
              "<input name='command' placeholder='command (setdevice/getdevice)' value='setdevice'><br>"
              "<input name='arg' placeholder='arg' value='999'><br>"
              "<button type='button' onclick='sendMsg()'>Send</button></form>"
              "<pre id='output'></pre>"
              "<script>"
              "async function sendMsg(){"
              "let data={id:form.id.value,command:form.command.value,arg:form.arg.value};"
              "let res=await fetch('/api/send',{method:'POST',body:JSON.stringify(data)});"
              "document.getElementById('output').innerText=await res.text();}"
              "</script>";
        os << "</body></html>";
        return crow::response(os.str());
    });

    // HTML: receiver dashboard
    CROW_ROUTE(app, "/receiver")
    ([]{
        std::ostringstream os;
        os << "<html><head><title>Receiver</title></head><body>";
        os << "<h2>Receiver Dashboard</h2>";
        os << "<button onclick='loadDevices()'>Load Devices</button>"
              "<pre id='dev'></pre>"
              "<script>"
              "async function loadDevices(){"
              "let res=await fetch('/api/devices');"
              "document.getElementById('dev').innerText=await res.text();}"
              "</script>";
        os << "</body></html>";
        return crow::response(os.str());
    });

    // API endpoint: send command (POST)
    CROW_ROUTE(app, "/api/send").methods("POST"_method)
    ([](const crow::request& req){
        auto j = crow::json::load(req.body);
        if (!j) return crow::response(400, "Invalid JSON");

        Message msg;
        msg.id = j.has("id") ? j["id"].s() : std::string("");
        msg.command = j.has("command") ? j["command"].s() : std::string("getdevice");
        if (j.has("arg")) msg.args["arg"] = j["arg"].s();

        {
            std::lock_guard<std::mutex> lock(mtx);
            msgQueue.push(msg);
        }
        cv.notify_one();
        return crow::response(200, "Command queued for device " + msg.id);
    });

    // API endpoint: list devices
    CROW_ROUTE(app, "/api/devices")
    ([]{
        std::lock_guard<std::mutex> lock(mtx);
        return crow::response(mapToJson(device_map));
    });

    // Start receiver thread
    std::thread recv(receiver_thread);

    std::cout << "Server running on http://127.0.0.1:18084\n";
    app.port(18084).multithreaded().run();

    running = false;
    cv.notify_all();
    if (recv.joinable()) recv.join();

    return 0;
}
