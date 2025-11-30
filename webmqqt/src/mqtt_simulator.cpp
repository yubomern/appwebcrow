#include "SharedQueue.hpp"
#include <atomic>
#include <thread>
#include <iostream>
#include <chrono>

void mqtt_thread(SharedQueue& queue, std::atomic<bool>& running) {
    int id = 0;
    while (running.load()) {
        Command cmd;
        cmd.id = ++id;
        cmd.status = (id % 2 == 0) ? "alarmed" : "no-alarmed";
        cmd.commande = "CMD_" + std::to_string(id);

        std::cout << "[MQTT] Simulated message -> " << cmd.commande
                  << " (" << cmd.status << ")\n";

        queue.push(cmd);
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }
    std::cout << "[MQTT] Producer stopped.\n";
}
