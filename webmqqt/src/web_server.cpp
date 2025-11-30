#include <crow.h>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <sstream>
#include <vector>
#include <iostream>
#include "shared_queue.hpp"

struct Command {
    int id;
    std::string status;
    std::string commande;
};

void start_web_server(SharedQueue &queue, std::atomic<bool> &running) {
    crow::SimpleApp app;
    std::vector<Command> currentCommands;

    // REST endpoint to get JSON of commands
    CROW_ROUTE(app, "/api/status")
    ([&]() {
        crow::json::wvalue result;
        auto &cmdList = result["commands"];
        cmdList = crow::json::wvalue::list();

        for (const auto &c : currentCommands) {
            crow::json::wvalue cmd;
            cmd["id"] = c.id;
            cmd["status"] = c.status;
            cmd["commande"] = c.commande;
            cmdList.push_back(std::move(cmd));
        }

        return result;
    });

    // WebSocket endpoint
    CROW_ROUTE(app, "/ws")
    .websocket(&app)
    .onopen([&](crow::websocket::connection &conn) {
        std::cout << "[WebSocket] Client connected\n";
    })
    .onclose([&](crow::websocket::connection &conn, const std::string &reason) {
        std::cout << "[WebSocket] Client disconnected: " << reason << std::endl;
    })
    .onmessage([&](crow::websocket::connection &conn, const std::string &data, bool is_binary) {
        std::cout << "[WebSocket] Message received: " << data << std::endl;
    });

    // Background consumer
    std::thread consumer([&]() {
        while (running) {
            Command cmd = queue.pop();
            bool alreadyExec = false;

            for (auto &c : currentCommands) {
                if (c.commande == cmd.commande) {
                    alreadyExec = true;
                    break;
                }
            }

            if (!alreadyExec) {
                currentCommands.push_back(cmd);
                std::cout << "[WEB] Added command: " << cmd.commande << std::endl;

                // Broadcast JSON to all websocket clients
                crow::json::wvalue msg;
                auto &arr = msg["commands"];
                arr = crow::json::wvalue::list();
                arr.push_back(crow::json::wvalue{
                    {"id", cmd.id},
                    {"status", cmd.status},
                    {"commande", cmd.commande}
                });

                std::string jsonStr = crow::json::dump(msg);
                for (auto ws : crow::websocket::connections()) {
                    ws->send_text(jsonStr);
                }
            }
        }
    });

    app.port(18089).multithreaded().run();
    consumer.join();
}
