#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fstream>
#include <sstream>

class HTTPServer {
private:
    int server_fd;
    int port;
    
public:
    HTTPServer(int port = 8080) : port(port) {}
    
    ~HTTPServer() {
        if (server_fd > 0) {
            close(server_fd);
        }
    }
    
    bool start() {
        // Create socket file descriptor
        server_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (server_fd == 0) {
            std::cerr << "Socket creation failed" << std::endl;
            return false;
        }
        
        // Set socket options
        int opt = 1;
        if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
            std::cerr << "Setsockopt failed" << std::endl;
            return false;
        }
        
        // Bind socket to port
        sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port);
        
        if (bind(server_fd, (sockaddr*)&address, sizeof(address)) < 0) {
            std::cerr << "Bind failed" << std::endl;
            return false;
        }
        
        // Listen for connections
        if (listen(server_fd, 3) < 0) {
            std::cerr << "Listen failed" << std::endl;
            return false;
        }
        
        std::cout << "Server started on port " << port << std::endl;
        return true;
    }
    
    void run() {
        while (true) {
            // Accept connection
            sockaddr_in client_addr;
            socklen_t client_len = sizeof(client_addr);
            int client_socket = accept(server_fd, (sockaddr*)&client_addr, &client_len);
            
            if (client_socket < 0) {
                std::cerr << "Accept failed" << std::endl;
                continue;
            }
            
            // Handle client request
            handleClient(client_socket);
            close(client_socket);
        }
    }
    
private:
    void handleClient(int client_socket) {
        char buffer[1024] = {0};
        read(client_socket, buffer, 1024);
        
        std::string request(buffer);
        
        // Check if it's a GET request for our HTML file
        if (request.find("GET /") != std::string::npos) {
            serveHTML(client_socket, "appdash.html");
        } else {
            send404(client_socket);
        }
    }
    
    void serveHTML(int client_socket, const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            send404(client_socket);
            return;
        }
        
        // Read file content
        std::stringstream content;
        content << file.rdbuf();
        std::string html_content = content.str();
        
        // Prepare HTTP response
        std::string response = 
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: " + std::to_string(html_content.length()) + "\r\n"
            "Connection: close\r\n"
            "\r\n" + html_content;
        
        send(client_socket, response.c_str(), response.length(), 0);
        std::cout << "Served " << filename << " to client" << std::endl;
    }
    
    void send404(int client_socket) {
        std::string response = 
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/plain\r\n"
            "Connection: close\r\n"
            "\r\n"
            "404 Not Found";
        
        send(client_socket, response.c_str(), response.length(), 0);
    }
};

int main() {
    HTTPServer server(8089);
    
    if (!server.start()) {
        std::cerr << "Failed to start server" << std::endl;
        return 1;
    }
    
    std::cout << "Server running at http://localhost:8080" << std::endl;
    std::cout << "Press Ctrl+C to stop the server" << std::endl;
    
    server.run();
    
    return 0;
}
