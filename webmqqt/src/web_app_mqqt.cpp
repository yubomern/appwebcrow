#include "SharedQueue.hpp"
#include <atomic>
#include <thread>
#include <iostream>

void mqtt_thread(SharedQueue&, std::atomic<bool>&);
void start_web_server(SharedQueue&, std::atomic<bool>&);

int main() {
    SharedQueue queue;
    std::atomic<bool> running(true);

    std::thread mqttProd([&](){ mqtt_thread(queue, running); });
    std::thread webSrv([&](){ start_web_server(queue, running); });

    mqttProd.join();
    webSrv.join();

    return 0;
}
