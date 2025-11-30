// main_qtt.cpp
// Linux-only. Build with: g++ -std=c++17 main_qtt.cpp -pthread -o main_qtt
// Modes: broker, sender, receiver
// Broker reads conf.txt (host, port, max_queue, backlog, sender/reciver blocks)

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <queue>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
#include <memory>

using namespace std;

// --------- Config ----------
struct Config {
    string host = "127.0.0.1";
    uint16_t port = 1886;
    size_t max_queue = 32;
    int backlog = 10;
    // optional credentials parsed (not enforced, just logged)
    string sender_username;
    string sender_login;
    string receiver_username;
    string receiver_login;
};

static Config load_conf(const string &path = "conf.txt") {
    Config cfg;
    ifstream f(path);
    if (!f.is_open()) {
        cerr << "[conf] can't open conf.txt — using defaults\n";
        return cfg;
    }
    string line;
    string cur_section;
    while (getline(f, line)) {
        // trim & ignore comments
        auto posc = line.find('#');
        if (posc != string::npos) line = line.substr(0,posc);
        auto trim = [](string &s) {
            size_t a = s.find_first_not_of(" \t\r\n");
            if (a == string::npos) { s.clear(); return; }
            size_t b = s.find_last_not_of(" \t\r\n");
            s = s.substr(a, b - a + 1);
        };
        trim(line);
        if (line.empty()) continue;
        if (line.size() > 0 && line.front() == '[' && line.back() == ']') {
            cur_section = line;
            continue;
        }
        auto eq = line.find('=');
        if (eq == string::npos) continue;
        string k = line.substr(0, eq), v = line.substr(eq+1);
        trim(k); trim(v);
        if (cur_section == "[#conf_glob]") {
            if (k == "host") cfg.host = v;
            else if (k == "port") cfg.port = (uint16_t)stoi(v);
            else if (k == "max_queue") cfg.max_queue = (size_t)stoul(v);
            else if (k == "backlog") cfg.backlog = stoi(v);
        } else if (cur_section == "[#sender]") {
            if (k == "username") cfg.sender_username = v;
            else if (k == "login") cfg.sender_login = v;
        } else if (cur_section == "[#reciver]" || cur_section == "[#receiver]") {
            if (k == "username") cfg.receiver_username = v;
            else if (k == "login") cfg.receiver_login = v;
        } else {
            // fallback global keys
            if (k == "host") cfg.host = v;
            else if (k == "port") cfg.port = (uint16_t)stoi(v);
        }
    }
    cerr << "[conf] host=" << cfg.host << " port=" << cfg.port << " max_queue=" << cfg.max_queue << "\n";
    return cfg;
}

// ---------- bounded queue ----------
template<typename T>
class BoundedQueue {
    queue<T> q;
    size_t capacity;
    mutex m;
    condition_variable cv_not_empty;
public:
    explicit BoundedQueue(size_t cap=32): capacity(cap) {}
    bool try_push(const T &v) {
        lock_guard<mutex> lk(m);
        if (q.size() >= capacity) return false;
        q.push(v);
        cv_not_empty.notify_one();
        return true;
    }
    T pop() {
        unique_lock<mutex> lk(m);
        cv_not_empty.wait(lk, [&](){ return !q.empty(); });
        T t = q.front(); q.pop();
        return t;
    }
    void notify_all() { cv_not_empty.notify_all(); }
};

// ---------- Broker structures ----------
struct ClientSession;
using ClientPtr = shared_ptr<ClientSession>;

struct Broker {
    mutex m;
    unordered_map<string, vector<weak_ptr<ClientSession>>> subs;
    // subscribe
    void subscribe(const string &topic, ClientPtr c) {
        lock_guard<mutex> lk(m);
        auto &vec = subs[topic];
        for (auto &w : vec) if (!w.expired()) if (w.lock() == c) return;
        vec.push_back(c);
        cerr << "[Broker] client " << c->id << " SUB " << topic << "\n";
    }
    // unsubscribe all
    void unsubscribe_all(ClientPtr c) {
        lock_guard<mutex> lk(m);
        for (auto &kv : subs) {
            auto &vec = kv.second;
            vec.erase(remove_if(vec.begin(), vec.end(),
                        [&](const weak_ptr<ClientSession>&w){
                            return w.expired() || w.lock() == c;
                        }), vec.end());
        }
    }
    // publish
    void publish(const string &topic, const string &payload, ClientPtr publisher) {
        vector<ClientPtr> targets;
        {
            lock_guard<mutex> lk(m);
            auto it = subs.find(topic);
            if (it == subs.end()) return;
            for (auto itw = it->second.begin(); itw != it->second.end();) {
                if (auto s = itw->lock()) { targets.push_back(s); ++itw; }
                else itw = it->second.erase(itw);
            }
        }
        for (auto &recv : targets) {
            if (!recv) continue;
            string notif = "NOTIF " + topic + ":" + payload + "\n";
            bool pushed = recv->outq.try_push(notif);
            if (!pushed && publisher) {
                // notify publisher immediately
                string nack = "ERR QUEUE_FULL " + topic + " client=" + to_string(recv->id) + "\n";
                bool ackpushed = publisher->outq.try_push(nack);
                if (!ackpushed) {
                    // fallback: direct write
                    ssize_t n = write(publisher->sockfd, nack.c_str(), nack.size());
                    (void)n;
                }
            }
        }
    }
};

// ---------- ClientSession ----------
struct ClientSession : enable_shared_from_this<ClientSession> {
    int sockfd;
    int id;
    Broker *broker;
    BoundedQueue<string> outq;
    atomic<bool> running{true};
    thread reader, writer;
    ClientSession(int fd, int _id, Broker *b, size_t qcap): sockfd(fd), id(_id), broker(b), outq(qcap) {}
    void start() {
        auto self = shared_from_this();
        reader = thread([this, self](){
            string acc;
            char buf[1024];
            while (running) {
                ssize_t n = read(sockfd, buf, sizeof(buf));
                if (n <= 0) break;
                acc.append(buf, buf + n);
                size_t pos;
                while ((pos = acc.find('\n')) != string::npos) {
                    string line = acc.substr(0,pos);
                    acc.erase(0,pos+1);
                    trim(line);
                    if (line.empty()) continue;
                    if (starts_with(line, "SUB ")) {
                        string topic = line.substr(4);
                        trim(topic);
                        if (!topic.empty()) broker->subscribe(topic, self);
                        string ok = "OK SUB " + topic + "\n";
                        write_all(sockfd, ok);
                    } else if (starts_with(line, "PUB ")) {
                        string body = line.substr(4);
                        trim(body);
                        auto p = body.find(':');
                        string topic = (p==string::npos) ? body : body.substr(0,p);
                        string payload = (p==string::npos) ? "" : body.substr(p+1);
                        trim(topic); trim(payload);
                        broker->publish(topic, payload, self);
                        string ack = "ACK PUB " + topic + "\n";
                        write_all(sockfd, ack);
                    } else if (starts_with(line, "QUIT")) {
                        running = false;
                        break;
                    } else {
                        string err = "ERR UNKNOWN " + line + "\n";
                        write_all(sockfd, err);
                    }
                }
            }
            running = false;
            broker->unsubscribe_all(self);
            outq.notify_all();
            close_socket();
        });
        writer = thread([this, self](){
            while (running) {
                string msg;
                try { msg = outq.pop(); } catch(...) { break; }
                if (msg.empty()) continue;
                if (!write_all(sockfd, msg)) { running = false; break; }
            }
            running = false;
            close_socket();
        });
    }
    void stop() {
        running = false;
        outq.notify_all();
        close_socket();
    }
private:
    static inline void trim(string &s) {
        const char *ws = " \t\r\n";
        size_t a = s.find_first_not_of(ws);
        if (a==string::npos) { s.clear(); return; }
        size_t b = s.find_last_not_of(ws);
        s = s.substr(a, b-a+1);
    }
    static inline bool starts_with(const string &s, const string &p) {
        return s.size() >= p.size() && s.compare(0, p.size(), p) == 0;
    }
    static bool write_all(int fd, const string &s) {
        const char *p = s.c_str();
        size_t left = s.size();
        while (left > 0) {
            ssize_t w = write(fd, p, left);
            if (w <= 0) return false;
            left -= w;
            p += w;
        }
        return true;
    }
    void close_socket() {
        if (sockfd >= 0) {
            shutdown(sockfd, SHUT_RDWR);
            close(sockfd);
            sockfd = -1;
        }
    }
};

// ---------- Broker server function ----------
void run_broker(const Config &cfg) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    if (srv < 0) { perror("socket"); return; }
    int opt = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(cfg.port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(srv, (sockaddr*)&addr, sizeof(addr)) < 0) { perror("bind"); close(srv); return; }
    if (listen(srv, cfg.backlog) < 0) { perror("listen"); close(srv); return; }
    cerr << "[Broker] started on port " << cfg.port << "\n";

    Broker broker;
    atomic<int> next_id{1};

    while (true) {
        int c = accept(srv, nullptr, nullptr);
        if (c < 0) { perror("accept"); break; }
        int id = next_id.fetch_add(1);
        auto sess = make_shared<ClientSession>(c, id, &broker, cfg.max_queue);
        sess->start();
        cerr << "[Broker] client connected id=" << id << "\n";
        // detach threads inside ClientSession; don't store sessions here (broker keeps weak refs)
    }
    close(srv);
}

// ---------- Simple helper client connect & loop ----------
bool connect_to(const string &host, uint16_t port, int &outfd) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); return false; }
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_port = htons(port);
    if (inet_pton(AF_INET, host.c_str(), &srv.sin_addr) <= 0) {
        close(fd); return false;
    }
    if (connect(fd, (sockaddr*)&srv, sizeof(srv)) < 0) {
        perror("connect"); close(fd); return false;
    }
    outfd = fd;
    return true;
}

// ---------- Sender mode ----------
void run_sender(const Config &cfg, const string &name, const string &topic, int messages, int ms_between) {
    int fd;
    if (!connect_to(cfg.host, cfg.port, fd)) {
        cerr << "[sender] connect failed\n"; return;
    }
    cerr << "[sender " << name << "] connected to " << cfg.host << ":" << cfg.port << "\n";
    // optionally send auth lines (not used by broker)
    if (!cfg.sender_username.empty()) {
        string s = "AUTH " + cfg.sender_username + " " + cfg.sender_login + "\n";
        write(fd, s.c_str(), s.size());
    }
    // publish messages
    for (int i=0;i<messages;i++) {
        string payload = name + "_msg_" + to_string(i);
        string cmd = "PUB " + topic + ":" + payload + "\n";
        write(fd, cmd.c_str(), cmd.size());
        // read ack or nack (non-blocking small wait)
        char buf[512];
        ssize_t n = read(fd, buf, sizeof(buf)-1);
        if (n>0) {
            buf[n]=0;
            cout << "[sender " << name << "] RECV: " << buf;
        }
        this_thread::sleep_for(chrono::milliseconds(ms_between));
    }
    string quit = "QUIT\n";
    write(fd, quit.c_str(), quit.size());
    close(fd);
    cerr << "[sender " << name << "] finished\n";
}

// ---------- Receiver mode ----------
void run_receiver(const Config &cfg, const string &name, const string &topic, int runtime_seconds) {
    int fd;
    if (!connect_to(cfg.host, cfg.port, fd)) {
        cerr << "[recv] connect failed\n"; return;
    }
    cerr << "[receiver " << name << "] connected to " << cfg.host << ":" << cfg.port << "\n";
    if (!cfg.receiver_username.empty()) {
        string s = "AUTH " + cfg.receiver_username + " " + cfg.receiver_login + "\n";
        write(fd, s.c_str(), s.size());
    }
    string sub = "SUB " + topic + "\n";
    write(fd, sub.c_str(), sub.size());
    auto deadline = chrono::steady_clock::now() + chrono::seconds(runtime_seconds);
    // read loop
    string acc;
    char buf[1024];
    while (chrono::steady_clock::now() < deadline) {
        ssize_t n = read(fd, buf, sizeof(buf));
        if (n <= 0) break;
        acc.append(buf, buf+n);
        size_t pos;
        while ((pos = acc.find('\n')) != string::npos) {
            string line = acc.substr(0,pos);
            acc.erase(0,pos+1);
            cout << "[" << name << "] " << line << "\n";
        }
    }
    string quit = "QUIT\n"; write(fd, quit.c_str(), quit.size());
    close(fd);
    cerr << "[receiver " << name << "] finished\n";
}

// ---------- main ----------
int main(int argc, char** argv) {
    Config cfg = load_conf("conf.txt");
    if (argc < 2) {
        cerr << "Usage:\n  ./main_qtt broker\n  ./main_qtt sender <name> <topic> <count> <ms_between>\n  ./main_qtt receiver <name> <topic> <seconds>\n";
        return 1;
    }
    string mode = argv[1];
    if (mode == "broker") {
        run_broker(cfg);
    } else if (mode == "sender") {
        if (argc < 6) { cerr << "sender usage\n"; return 1; }
        string name = argv[2];
        string topic = argv[3];
        int cnt = stoi(argv[4]);
        int ms = stoi(argv[5]);
        run_sender(cfg, name, topic, cnt, ms);
    } else if (mode == "receiver") {
        if (argc < 5) { cerr << "receiver usage\n"; return 1; }
        string name = argv[2];
        string topic = argv[3];
        int seconds = stoi(argv[4]);
        run_receiver(cfg, name, topic, seconds);
    } else {
        cerr << "unknown mode\n";
        return 1;
    }
    return 0;
}
