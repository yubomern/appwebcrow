#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <sstream>
#include <memory>
#include <atomic>
#include <algorithm>
#include <chrono>
#include <cstring>
#include <netinet/in.h>
#include <unistd.h>

using namespace std;

// =====================================================
// Thread-safe queue
// =====================================================
template<typename T>
class SafeQueue {
    queue<T> q;
    mutable mutex mtx;
    condition_variable cv;
public:
    void push(const T &v) {
        {
            lock_guard<mutex> lock(mtx);
            q.push(v);
        }
        cv.notify_one();
    }
    T pop() {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [&]{ return !q.empty(); });
        T v = q.front();
        q.pop();
        return v;
    }
    bool empty() const {
        lock_guard<mutex> lock(mtx);
        return q.empty();
    }
};

// Forward declaration
struct Broker;

// =====================================================
// Client session: manages socket connection
// =====================================================
struct ClientSession : enable_shared_from_this<ClientSession> {
    int sockfd;
    string name;
    Broker* broker;
    SafeQueue<string> outgoing;
    atomic<bool> running{true};

    ClientSession(int fd, Broker* b) : sockfd(fd), broker(b) {}

    void enqueue_outgoing(const string& msg) {
        outgoing.push(msg);
    }

    void start();
    void stop() {
        running = false;
        close(sockfd);
    }
};

// =====================================================
// Broker: manages clients and topics
// =====================================================
struct Broker {
    mutex mtx;
    unordered_map<string, vector<shared_ptr<ClientSession>>> subs;

    void subscribe(const string& topic, shared_ptr<ClientSession> c) {
        lock_guard<mutex> lock(mtx);
        subs[topic].push_back(c);
    }

    void publish(const string& topic, const string& payload, shared_ptr<ClientSession> sender) {
        lock_guard<mutex> lock(mtx);
        auto it = subs.find(topic);
        if (it != subs.end()) {
            for (auto &c : it->second) {
                if (c != sender) {
                    c->enqueue_outgoing("NOTIF " + topic + ":" + payload + "\n");
                }
            }
        }
    }
};

// =====================================================
// ClientSession implementation
// =====================================================
void ClientSession::start() {
    auto self = shared_from_this();

    thread reader([this, self]() {
        char buffer[512];
        while (running) {
            ssize_t n = read(sockfd, buffer, sizeof(buffer) - 1);
            if (n <= 0) break;
            buffer[n] = '\0';
            string msg(buffer);
            stringstream ss(msg);
            string cmd;
            ss >> cmd;
            if (cmd == "SUB") {
                string topic; ss >> topic;
                broker->subscribe(topic, self);
                string reply = "OK SUB " + topic + "\n";
                write(sockfd, reply.c_str(), reply.size());
            } else if (cmd == "PUB") {
                string topic; ss >> topic;
                string payload; getline(ss, payload);
                broker->publish(topic, payload, self);
                string reply = "OK PUB " + topic + "\n";
                write(sockfd, reply.c_str(), reply.size());
            } else if (cmd == "QUIT") {
                running = false;
                break;
            }
        }
        stop();
    });

    thread writer([this, self]() {
        while (running) {
            string out = outgoing.pop();
            write(sockfd, out.c_str(), out.size());
        }
    });

    reader.detach();
    writer.detach();
}

// =====================================================
// Broker server
// =====================================================
void run_broker(uint16_t port) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 10);
    cout << "[Broker] Running on port " << port << endl;

    Broker broker;
    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        auto client = make_shared<ClientSession>(client_fd, &broker);
        client->start();
        cout << "[Broker] Client connected" << endl;
    }
}

// =====================================================
// Simple example client (for local testing)
// =====================================================
void run_client(const string& name, uint16_t port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    connect(fd, (sockaddr*)&addr, sizeof(addr));
    cout << "[" << name << "] Connected to broker\n";

    thread listener([fd, name]() {
        char buf[256];
        while (true) {
            ssize_t n = read(fd, buf, sizeof(buf)-1);
            if (n <= 0) break;
            buf[n] = '\0';
            cout << "[" << name << "] <- " << buf;
        }
    });

    string line;
    while (getline(cin, line)) {
        if (line == "exit") break;
        write(fd, line.c_str(), line.size());
        write(fd, "\n", 1);
    }

    close(fd);
    listener.detach();
}

// =====================================================
// Main
// =====================================================
int main(int argc, char** argv) {
    if (argc < 2) {
        cout << "Usage:\n"
             << "  ./eqmx broker <port>\n"
             << "  ./eqmx client <name> <port>\n";
        return 0;
    }

    string mode = argv[1];
    if (mode == "broker" && argc >= 3) {
        uint16_t port = stoi(argv[2]);
        run_broker(port);
    } else if (mode == "client" && argc >= 4) {
        string name = argv[2];
        uint16_t port = stoi(argv[3]);
        run_client(name, port);
    } else {
        cerr << "Invalid args\n";
    }
    return 0;
}
