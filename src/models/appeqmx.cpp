// eqmx_receiver.cpp
// Connects to Python EQMX Server on 127.0.0.1:1883
// Receives messages and prints them live.
//
// Compile (Linux/Mac):
//     g++ eqmx_receiver.cpp -o eqmx_receiver
// Run:
//     ./eqmx_receiver
//
// Compile (Windows):
//     g++ eqmx_receiver.cpp -o eqmx_receiver.exe -lws2_32
// Run:
//     eqmx_receiver.exe

#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <cstring>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#else
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <unistd.h>
#endif

std::atomic<bool> running(true);

void receive_messages(int sock) {
    char buffer[1024];
    while (running) {
        memset(buffer, 0, sizeof(buffer));
#ifdef _WIN32
        int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
#else
        ssize_t bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
#endif
        if (bytes > 0) {
            buffer[bytes] = '\0';
            std::cout << "[SERVER] " << buffer << std::endl;
        } else if (bytes == 0) {
            std::cout << "Connection closed by server.\n";
            running = false;
            break;
        } else {
            std::cerr << "Error receiving data.\n";
            running = false;
            break;
        }
    }
}

int main() {
    const char* SERVER_IP = "127.0.0.1";
    const int SERVER_PORT = 1883;

#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "❌ Error: Unable to create socket\n";
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    std::cout << "🔗 Connecting to EQMX Server (" << SERVER_IP << ":" << SERVER_PORT << ")...\n";
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "❌ Connection failed. Make sure Python server is running.\n";
#ifdef _WIN32
        closesocket(sock);
        WSACleanup();
#else
        close(sock);
#endif
        return 1;
    }

    std::cout << "✅ Connected to EQMX Server!\n";

    // Optionally send identification info
    std::string id_msg = "IDCodeAppariel=Q04555581 IDClient=99999990 arg=1310 IDPARTITION=3";
    send(sock, id_msg.c_str(), id_msg.size(), 0);
    std::cout << "📤 Sent to server: " << id_msg << std::endl;

    // Start thread to continuously receive messages
    std::thread receiver_thread(receive_messages, sock);

    // Wait for user to type 'exit' to stop
    std::string cmd;
    while (running) {
        std::getline(std::cin, cmd);
        if (cmd == "exit" || cmd == "quit") {
            running = false;
            break;
        }
        if (!cmd.empty()) {
            send(sock, cmd.c_str(), cmd.size(), 0);
        }
    }

    std::cout << "⏹ Closing connection...\n";
#ifdef _WIN32
    closesocket(sock);
    WSACleanup();
#else
    close(sock);
#endif

    if (receiver_thread.joinable())
        receiver_thread.join();

    std::cout << "💡 Disconnected.\n";
    return 0;
}
