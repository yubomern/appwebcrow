#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <mutex>
#include <vector>
#include <map>
#include <atomic>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// ======================= Config Singleton =======================
class Config {
private:
    std::map<std::string, std::string> data;
    static Config* instance;
    Config() {}
public:
    static Config* getInstance() {
        static std::mutex mtx;
        std::lock_guard<std::mutex> lock(mtx);
        if (!instance) instance = new Config();
        return instance;
    }

    bool load(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '[') continue;
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                data[line.substr(0, pos)] = line.substr(pos + 1);
            }
        }
        file.close();
        return true;
    }

    std::string get(const std::string& key, const std::string& def = "") {
        return data.count(key) ? data[key] : def;
    }
};
Config* Config::instance = nullptr;

// ======================= Client Handler =======================
class ClientHandler {
private:
    int clientSock;
    std::string username, password;

public:
    ClientHandler(int sock, const std::string& user, const std::string& pass)
        : clientSock(sock), username(user), password(pass) {}

    void operator()() {
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        int bytes = recv(clientSock, buffer, sizeof(buffer) - 1, 0);
        if (bytes > 0) {
            std::string msg(buffer);
            std::cout << "📩 Received message: " << msg << std::endl;

            std::string reply = "ACK: Message received by EQMX server (" + username + ")\n";
            send(clientSock, reply.c_str(), reply.size(), 0);
            std::cout << "✅ Sent reply: " << reply << std::endl;
        } else {
            std::cerr << "⚠️ No data received or client disconnected.\n";
        }

        close(clientSock);
    }
};

// ======================= Server Factory =======================
class Server {
private:
    int serverSock;
    std::string host;
    int port;
    std::string username;
    std::string password;

public:
    Server(const std::string& h, int p, const std::string& user, const std::string& pass)
        : host(h), port(p), username(user), password(pass), serverSock(-1) {}

    void start() {
        serverSock = socket(AF_INET, SOCK_STREAM, 0);
        if (serverSock < 0) {
            std::cerr << "❌ Error creating socket\n";
            return;
        }

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        addr.sin_addr.s_addr = inet_addr(host.c_str());

        int opt = 1;
        setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        if (bind(serverSock, (sockaddr*)&addr, sizeof(addr)) < 0) {
            std::cerr << "❌ Bind failed (port busy?)\n";
            close(serverSock);
            return;
        }

        listen(serverSock, 5);
        std::cout << "🚀 EQMX Server started on " << host << ":" << port << std::endl;

        while (true) {
            sockaddr_in clientAddr{};
            socklen_t len = sizeof(clientAddr);
            int clientSock = accept(serverSock, (sockaddr*)&clientAddr, &len);

            if (clientSock >= 0) {
                std::cout << "🔗 Client connected: " << inet_ntoa(clientAddr.sin_addr) << std::endl;
                std::thread(ClientHandler(clientSock, username, password)).detach();
            }
        }
    }
};

// ======================= Factory Pattern =======================
class ServerFactory {
public:
    static Server* createServer() {
        Config* cfg = Config::getInstance();
        std::string host = cfg->get("host", "127.0.0.1");
        int port = std::stoi(cfg->get("port", "1883"));
        std::string user = cfg->get("username", "guest");
        std::string pass = cfg->get("password", "guest");

        return new Server(host, port, user, pass);
    }
};

// ======================= Main =======================
int main() {
    Config* cfg = Config::getInstance();
    if (!cfg->load("conf_auth.txt")) {
        std::cerr << "❌ Failed to load conf_auth.txt\n";
        return 1;
    }

    Server* server = ServerFactory::createServer();
    server->start();

    delete server;
    return 0;
}
