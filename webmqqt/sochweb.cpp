#include <crow.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <vector>
#include <chrono>
#include <map>
#include <atomic>

// ---------------- Configuration structure ----------------
struct Config {
    std::string sender_user;
    std::string sender_pass;
    std::string receiver_user;
    std::string receiver_pass;
    std::string host;
    int port;
    int web_port;
};

// ---------------- Command structure ----------------
struct Command {
    int id;
    std::string status;
    std::string commande;
};

// ---------------- Shared Queue ----------------
class SharedQueue {
private:
    std::queue<Command> q;
    std::mutex mtx;
    std::condition_variable cv;

public:
    void push(const Command& cmd) {
        std::unique_lock<std::mutex> lock(mtx);
        q.push(cmd);
        cv.notify_one();
    }

    Command pop() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]{ return !q.empty(); });
        Command cmd = q.front();
        q.pop();
        return cmd;
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mtx);
        return q.empty();
    }
};

// ---------------- Lire le fichier conf.txt ----------------
Config readConfig(const std::string& filename) {
    Config conf;
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Erreur : impossible d'ouvrir " << filename << std::endl;
        exit(1);
    }

    std::string line;
    std::string section;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        if (line[0] == '[') {
            section = line;
        } else if (line.find('=') != std::string::npos) {
            std::string key = line.substr(0, line.find('='));
            std::string value = line.substr(line.find('=') + 1);
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);

            if (section == "[#sender]") {
                if (key == "username") conf.sender_user = value;
                else if (key == "login") conf.sender_pass = value;
            } else if (section == "[#reciver]") {
                if (key == "username") conf.receiver_user = value;
                else if (key == "login") conf.receiver_pass = value;
            } else if (section == "[#conf_glob]") {
                if (key == "host") conf.host = value;
                else if (key == "port") conf.port = std::stoi(value);
                else if (key == "web_port") conf.web_port = std::stoi(value);
            }
        }
    }

    file.close();
    return conf;
}

// ---------------- MQTT Producer Thread ----------------
void mqtt_thread(SharedQueue& queue, const Config& conf) {
    int id = 0;
    std::cout << "[MQTT] Connecté au broker " << conf.host << ":" << conf.port << std::endl;
    std::cout << "[MQTT] Utilisateur : " << conf.sender_user << std::endl;

    while (true) {
        Command cmd = {
            ++id,
            (id % 2 == 0) ? "alarmed" : "no-alarmed",
            "CMD_" + std::to_string(id)
        };

        std::cout << "[MQTT] Message reçu → " << cmd.commande << " | Status = " << cmd.status << std::endl;
        queue.push(cmd);
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }
}

// ---------------- Web Consumer Thread (Crow) ----------------
void web_thread(SharedQueue& queue, const Config& conf) {
    crow::SimpleApp app;
    std::vector<Command> currentCommands;
    std::mutex data_mtx;

    // API JSON
    CROW_ROUTE(app, "/api/status")
    ([&]() {
        crow::json::wvalue json;
        std::lock_guard<std::mutex> lock(data_mtx);

        for (const auto& c : currentCommands) {
            crow::json::wvalue cmd_json;
            cmd_json["id"] = c.id;
            cmd_json["status"] = c.status;
            cmd_json["commande"] = c.commande;
            json["commands"].push_back(cmd_json);
        }
        return json;
    });

    // Thread consommateur (lit la queue)
    std::thread consumer([&]() {
        while (true) {
            Command cmd = queue.pop();
            {
                std::lock_guard<std::mutex> lock(data_mtx);
                currentCommands.push_back(cmd);
            }
            std::cout << "[WEB] Commande mise à jour : " << cmd.commande << std::endl;
        }
    });

    std::cout << "[WEB] Serveur Crow lancé sur le port " << conf.web_port << std::endl;
    app.port(conf.web_port).multithreaded().run();
    consumer.join();
}

// ---------------- Main ----------------
int main() {
    Config conf = readConfig("conf.txt");
    SharedQueue queue;

    std::thread t_mqtt(mqtt_thread, std::ref(queue), std::cref(conf));
    std::thread t_web(web_thread, std::ref(queue), std::cref(conf));

    t_mqtt.join();
    t_web.join();

    return 0;
}
