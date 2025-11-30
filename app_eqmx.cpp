// eqmx_server.cpp
// Build: g++ -std=c++17 eqmx_server.cpp -pthread -o eqmx_server
// Run:   sudo ./eqmx_server
// Open:  http://localhost:8080
//
// Requires: crow_all.h in same folder or include path (https://github.com/ipkn/crow/releases)

#include "crow_all.h"
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <string>
#include <sstream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

std::mutex clients_mutex;
std::vector<int> clients;
std::vector<std::string> messages;

// Broadcast message to all connected clients
void broadcast_message(const std::string& msg) {
    std::lock_guard<std::mutex> lock(clients_mutex);
    for (auto sock : clients) {
        send(sock, msg.c_str(), msg.size(), 0);
    }
}

// TCP socket server (EQMX simulation)
void start_socket_server() {
    int server_fd, new_socket;
    struct sockaddr_in address{};
    int opt = 1;
    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        return;
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(1883); // EQMX port

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind failed");
        close(server_fd);
        return;
    }

    listen(server_fd, 10);
    std::cout << "✅ Socket server started on port 1883" << std::endl;

    while (true) {
        new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
        if (new_socket >= 0) {
            {
                std::lock_guard<std::mutex> lock(clients_mutex);
                clients.push_back(new_socket);
            }
            std::cout << "🔗 New client connected: " << inet_ntoa(address.sin_addr) << std::endl;
            std::thread([new_socket]() {
                char buffer[1024] = {0};
                while (true) {
                    int valread = read(new_socket, buffer, sizeof(buffer));
                    if (valread <= 0) {
                        close(new_socket);
                        std::lock_guard<std::mutex> lock(clients_mutex);
                        clients.erase(std::remove(clients.begin(), clients.end(), new_socket), clients.end());
                        std::cout << "❌ Client disconnected\n";
                        break;
                    }
                    std::string msg(buffer, valread);
                    {
                        std::lock_guard<std::mutex> mlock(clients_mutex);
                        messages.push_back("[Client] " + msg);
                    }
                    std::cout << "[Received] " << msg << std::endl;
                }
            }).detach();
        }
    }
}

// Crow web server
int main() {
    std::thread socket_thread(start_socket_server);
    socket_thread.detach();

    crow::SimpleApp app;

    // Serve dashboard directly (no file template)
    CROW_ROUTE(app, "/")([]() {
        return R"(
<!DOCTYPE html>
<html>
<head>
  <meta charset='utf-8'>
  <script src="https://cdn.tailwindcss.com"></script>
  <title>EQMX Chat</title>
</head>
<body class="bg-gray-100 p-6">
  <div class="max-w-xl mx-auto bg-white rounded-2xl shadow-lg p-6">
    <h1 class="text-2xl font-bold mb-4 text-center">EQMX Socket Chat</h1>
    <form id="sendForm" class="space-y-3">
      <input class="border rounded w-full p-2" name="IDCodeAppariel" placeholder="Device ID">
      <input class="border rounded w-full p-2" name="IDClient" placeholder="Client ID">
      <input class="border rounded w-full p-2" name="arg" placeholder="Command">
      <input class="border rounded w-full p-2" name="IDPARTITION" placeholder="Partition">
      <button type="submit" class="bg-blue-600 text-white px-4 py-2 rounded hover:bg-blue-700">Send</button>
    </form>
    <h2 class="text-xl font-semibold mt-6">Messages</h2>
    <div id="messages" class="mt-3 h-80 overflow-y-auto border rounded p-2 bg-gray-50"></div>
  </div>
  <script>
    async function refreshMessages() {
      const res = await fetch('/messages');
      const data = await res.json();
      const box = document.getElementById('messages');
      box.innerHTML = data.map(m => `<div class='p-1 border-b text-sm'>${m}</div>`).join('');
    }
    setInterval(refreshMessages, 1000);

    document.getElementById('sendForm').addEventListener('submit', async e => {
      e.preventDefault();
      const fd = new FormData(e.target);
      const obj = {};
      fd.forEach((v, k) => obj[k] = v);
      await fetch('/send', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify(obj)
      });
      e.target.reset();
      refreshMessages();
    });
  </script>
</body>
</html>
        )";
    });

    // Get stored messages
    CROW_ROUTE(app, "/messages")([] {
        crow::json::wvalue x;
        std::lock_guard<std::mutex> lock(clients_mutex);
        x = crow::json::wvalue::list(messages.begin(), messages.end());
        return x;
    });

    // Handle send from dashboard
    CROW_ROUTE(app, "/send").methods("POST"_method)([](const crow::request& req) {
        auto data = crow::json::load(req.body);
        if (!data) return crow::response(400, "Invalid JSON");

        std::string id = data["IDCodeAppariel"].s();
        std::string client = data["IDClient"].s();
        std::string cmd = data["arg"].s();
        std::string partition = data["IDPARTITION"].s();

        std::ostringstream msg;
        msg << "[Server] Device=" << id
            << ", Client=" << client
            << ", CMD=" << cmd
            << ", Partition=" << partition;

        {
            std::lock_guard<std::mutex> lock(clients_mutex);
            messages.push_back(msg.str());
        }

        broadcast_message(msg.str());
        std::cout << "[Sent] " << msg.str() << std::endl;
        return crow::response(200, "Message sent");
    });

    app.port(8080).multithreaded().run();
}
