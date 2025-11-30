// EQMxClient.cpp
#include <iostream>
#include <string>
#include <thread>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#define SOCKET int
#define INVALID_SOCKET -1
#define SOCKET_ERROR   -1
#endif

class EQMxClient {
private:
    SOCKET sock;
    bool connected = false;

public:
    EQMxClient() : sock(INVALID_SOCKET) {}

    bool connectToServer(const std::string& ip, int port) {
#ifdef _WIN32
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
            std::cerr << "WSAStartup failed\n";
            return false;
        }
#endif
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock == INVALID_SOCKET) {
            std::cerr << "Socket creation failed\n";
            return false;
        }

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);

        if (connect(sock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
            std::cerr << "Connection failed\n";
            closeSocket();
            return false;
        }

        connected = true;
        std::cout << "Connected to EQMx server " << ip << ":" << port << std::endl;
        return true;
    }

    bool login(const std::string& user, const std::string& pass) {
        if (!connected) return false;
        std::string msg = "LOGIN " + user + " " + pass + "\n";
        send(sock, msg.c_str(), msg.size(), 0);

        char buffer[512];
        int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            std::string reply(buffer);
            std::cout << "Server reply: " << reply << std::endl;
            return reply.find("OK") != std::string::npos;
        }
        return false;
    }

    void sendData(const std::string& data) {
        if (connected)
            send(sock, data.c_str(), data.size(), 0);
    }

    void listenLoop() {
        if (!connected) return;
        std::cout << "Listening for messages...\n";
        char buffer[1024];
        while (connected) {
            int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
            if (bytes > 0) {
                buffer[bytes] = '\0';
                std::cout << "[Server] " << buffer << std::endl;
            } else {
                std::cerr << "Disconnected or error\n";
                connected = false;
                break;
            }
        }
    }

    void closeSocket() {
        if (sock != INVALID_SOCKET) {
#ifdef _WIN32
            closesocket(sock);
            WSACleanup();
#else
            close(sock);
#endif
            sock = INVALID_SOCKET;
        }
        connected = false;
    }

    ~EQMxClient() {
        closeSocket();
    }
};

int main() {
    EQMxClient client;
    std::string ip = "163.172.99.182";
    int port = 1886;
    std::string user = "sdkf1";
    std::string pass = "SdkF1sdkf1";

    if (!client.connectToServer(ip, port))
        return 1;

    if (client.login(user, pass)) {
        std::cout << "Login success.\n";
        std::thread listener(&EQMxClient::listenLoop, &client);
        listener.detach();

        while (true) {
            std::string msg;
            std::getline(std::cin, msg);
            if (msg == "quit" || msg == "exit") break;
            client.sendData(msg + "\n");
        }
    } else {
        std::cerr << "Login failed.\n";
    }

    client.closeSocket();
    return 0;
}
