#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <mutex>
#include <fstream>
#include <map>

#pragma comment(lib, "ws2_32.lib")

// ================== Config Singleton ==================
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

    bool load(const std::string& file) {
        std::ifstream f(file);
        if (!f.is_open()) return false;
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty() || line[0] == '[') continue;
            size_t p = line.find('=');
            if (p != std::string::npos)
                data[line.substr(0, p)] = line.substr(p + 1);
        }
        return true;
    }

    std::string get(const std::string& key, const std::string& def = "") {
        return data.count(key) ? data[key] : def;
    }
};
Config* Config::instance = nullptr;

// ================== Client Thread ==================
DWORD WINAPI clientThread(LPVOID param) {
    SOCKET clientSock = *(SOCKET*)param;
    delete (SOCKET*)param;

    char buffer[1024];
    int bytes;
    while ((bytes = recv(clientSock, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes] = '\0';
        std::cout << "📩 Message received: " << buffer << std::endl;

        // popen example — echo or system command
        FILE* pipe = _popen("echo EQMX_Server_ACK", "r");
        char replyMsg[128];
        if (pipe && fgets(replyMsg, sizeof(replyMsg), pipe)) {
            send(clientSock, replyMsg, strlen(replyMsg), 0);
        }
        if (pipe) _pclose(pipe);
    }

    std::cout << "❌ Client disconnected. Closing thread." << std::endl;
    closesocket(clientSock);
    return 0;
}

// ================== Main EQMX Server ==================
int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "❌ WSAStartup failed\n";
        return 1;
    }

    Config* cfg = Config::getInstance();
    cfg->load("conf_auth.txt");

    std::string host = cfg->get("host", "127.0.0.1");
    int port = std::stoi(cfg->get("port", "1883"));

    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock == INVALID_SOCKET) {
        std::cerr << "❌ Socket creation failed\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(host.c_str());
    addr.sin_port = htons(port);

    if (bind(serverSock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        std::cerr << "❌ Bind failed\n";
        closesocket(serverSock);
        WSACleanup();
        return 1;
    }

    listen(serverSock, 5);
    std::cout << "🚀 EQMX Server (Windows) listening on " << host << ":" << port << std::endl;

    std::atomic<bool> running{ true };

    // Exit thread for shutdown
    std::thread([&]() {
        std::string cmd;
        while (running) {
            std::getline(std::cin, cmd);
            if (cmd == "exit") {
                running = false;
                closesocket(serverSock);
                std::cout << "🛑 Server shutting down..." << std::endl;
                break;
            }
        }
    }).detach();

    while (running) {
        sockaddr_in client{};
        int len = sizeof(client);
        SOCKET clientSock = accept(serverSock, (sockaddr*)&client, &len);
        if (clientSock == INVALID_SOCKET) {
            if (!running) break;
            continue;
        }

        std::cout << "🔗 Client connected: " << inet_ntoa(client.sin_addr) << std::endl;

        SOCKET* sockPtr = new SOCKET(clientSock);
        CreateThread(NULL, 0, clientThread, sockPtr, 0, NULL);
    }

    closesocket(serverSock);
    WSACleanup();
    std::cout << "✅ EQMX Server closed cleanly." << std::endl;
    return 0;
}
