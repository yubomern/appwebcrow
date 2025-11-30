// app.cpp
// Compile (Linux): g++ app.cpp -o app -lpthread
// Run: ./app
// Open: http://127.0.0.1:18080/

#include "crow_all.h"
#include <iostream>
#include <fstream>
#include <map>
#include <mutex>
#include <thread>
#include <queue>
#include <condition_variable>
#include <atomic>

struct Message {
    std::string id;
    std::string login;
    std::string username;
    std::string command;
    std::string status;
};

std::mutex mtx;
std::queue<Message> msgQueue;
std::map<std::string, std::string> device_status;
std::condition_variable cv;
std::atomic<bool> running(true);

void receiver_thread() {
    while (running) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [] { return !msgQueue.empty() || !running; });
        if (!running) break;

        Message msg = msgQueue.front();
        msgQueue.pop();
        lock.unlock();

        std::cout << "[Receiver] Processing command for device " << msg.id << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        std::lock_guard<std::mutex> lg(mtx);
        device_status[msg.id] = "Processed: " + msg.command;
    }
}

std::string read_html(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) return "<h3>Error loading HTML file.</h3>";
    return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

int main() {
    crow::SimpleApp app;

    // Serve index.html
    CROW_ROUTE(app, "/")([] {
        return crow::response(read_html("index.html"));
    });

    // API endpoint to receive JSON
    CROW_ROUTE(app, "/api/send").methods("POST"_method)([](const crow::request &req) {
        auto j = crow::json::load(req.body);
        if (!j)
            return crow::response(400, "Invalid JSON");

        Message msg;
        msg.id = j.has("id") ? j["id"].s() : "unknown";
        msg.login = j.has("login") ? j["login"].s() : "";
        msg.username = j.has("username") ? j["username"].s() : "";
        msg.command = j.has("command") ? j["command"].s() : "";
        msg.status = j.has("status") ? j["status"].s() : "";

        {
            std::lock_guard<std::mutex> lock(mtx);
            msgQueue.push(msg);
        }
        cv.notify_one();

        crow::json::wvalue resp;
        resp["message"] = "Command received";
        resp["id"] = msg.id;
        resp["command"] = msg.command;
        resp["status"] = "queued";
        return crow::response{resp};
    });

    // Endpoint to show device statuses
    CROW_ROUTE(app, "/api/status")([] {
        std::lock_guard<std::mutex> lock(mtx);
        crow::json::wvalue result;
        for (auto &kv : device_status)
            result[kv.first] = kv.second;
        return crow::response(result);
    });

    std::thread receiver(receiver_thread);
    std::cout << "Server running at http://127.0.0.1:18080\n";

    app.port(18080).multithreaded().run();

    running = false;
    cv.notify_all();
    receiver.join();
    return 0;
}
