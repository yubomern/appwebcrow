
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <cctype>

#include <crow.h>

#if defined(_WIN32) || defined(_WIN64)
  #define PLATFORM_WINDOWS
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #pragma comment(lib, "Ws2_32.lib")
  using socklen_t = int;
#else
  #include <sys/types.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  #include <netdb.h>
#endif
#define SOCKET_ERROR -1
#define SOCKET_ERRO -1
// cross-platform socket helpers
#ifdef PLATFORM_WINDOWS
  using socket_t = SOCKET;
  const socket_t INVALID_SOCKET_FD = INVALID_SOCKET;
  inline void close_socket(socket_t s) { closesocket(s); }
#else
  using socket_t = int;
  const socket_t INVALID_SOCKET_FD = -1;
  inline void close_socket(socket_t s) { if (s >= 0) close(s); }
#endif

// ---------- Data structures ----------
struct Message {
    std::string id;
    std::string status;
    std::string command;
    std::string username;
    std::string login;
    std::string client_id;
};

struct Outgoing {
    std::string topic;
    std::string payload;
};

struct Trace {
    std::string id;
    std::string status;
    std::string command;
    std::string action;
    bool executed = false;
    std::string who;
    std::string timestamp;
    std::string client_id;
};

// ---------- Globals ----------
std::queue<Message> senderQueue;
std::queue<Outgoing> mqttOutQueue;
std::queue<Message> receiverExecQueue;

std::mutex mtx;
std::condition_variable cv_sender_to_mqtt;
std::condition_variable cv_mqtt_to_receiver;
std::atomic<bool> running(true);

std::vector<Trace> traces;
std::mutex tracesMtx;
std::ofstream logFile;

Message lastReceived;
std::mutex lastReceivedMtx;

std::string lastPublishedJson;
std::mutex lastPublishedMtx;

// ---------- Config ----------
struct Config {
    std::string sender_user = "testsender";
    std::string sender_login = "sender12";
    std::string receiver_user = "testreciever";
    std::string receiver_login = "testreciver12";
    std::string host = "127.0.0.1";
    int port = 1883;
    int web_port = 18084;
    int cmd_port = 5555;
} conf;

// ---------- helpers ----------
static std::string now_iso() {
    using namespace std::chrono;
    auto t = system_clock::now();
    std::time_t tt = system_clock::to_time_t(t);
    std::tm tm;
#if defined(PLATFORM_WINDOWS)
    localtime_s(&tm, &tt);
#else
    localtime_r(&tt, &tm);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

static void log_action(const std::string& s) {
    std::lock_guard<std::mutex> lk(tracesMtx);
    if (logFile.is_open()) {
        logFile << "[" << now_iso() << "] " << s << std::endl;
        logFile.flush();
    }
    // Also write to cout for convenience
    std::cout << "[" << now_iso() << "] " << s << std::endl;
}

static void add_trace(const Trace& t) {
    std::lock_guard<std::mutex> lk(tracesMtx);
    traces.push_back(t);
    std::ostringstream ss;
    ss << t.timestamp << " | " << t.who << " | " << t.action
       << " | id=" << t.id << " cmd=" << t.command << " exec=" << (t.executed ? "true" : "false")
       << " | client_id=" << t.client_id;
    log_action(ss.str());
}

// trim helper
static inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// ---------- Read CONF.txt ----------
bool read_conf(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) return false;
    std::string line;
    std::string section;
    while (std::getline(f, line)) {
        // strip CR
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::string t = trim(line);
        if (t.empty()) continue;
        if (t.size() >= 2 && t.front() == '[' && t.back() == ']') {
            section = t;
            std::transform(section.begin(), section.end(), section.begin(), ::tolower);
            continue;
        }
        auto pos = t.find('=');
        if (pos == std::string::npos) continue;
        std::string key = trim(t.substr(0, pos));
        std::string val = trim(t.substr(pos+1));
        std::string s = section;
        if (s.find("sender") != std::string::npos) {
            if (key == "username") conf.sender_user = val;
            else if (key == "login") conf.sender_login = val;
        } else if (s.find("reciver") != std::string::npos || s.find("receiver") != std::string::npos) {
            if (key == "username") conf.receiver_user = val;
            else if (key == "login") conf.receiver_login = val;
        } else if (s.find("conf_glob") != std::string::npos) {
            if (key == "host") conf.host = val;
            else if (key == "port") conf.port = std::stoi(val);
            else if (key == "web_port") conf.web_port = std::stoi(val);
            else if (key == "cmd_port") conf.cmd_port = std::stoi(val);
        } else {
            if (key == "host") conf.host = val;
            if (key == "port") conf.port = std::stoi(val);
            if (key == "web_port") conf.web_port = std::stoi(val);
            if (key == "cmd_port") conf.cmd_port = std::stoi(val);
        }
    }
    return true;
}

// ---------- simple MQTT client (minimal, not production-grade) ----------
class MqttSimpleClient {
public:
    MqttSimpleClient() : sock_(INVALID_SOCKET_FD), connected_(false) {}
    ~MqttSimpleClient() { disconnect(); }

    bool connectToServer(const std::string& host, int port, const std::string& clientId = "cppClient") {
        if (connected_) return true;
#ifdef PLATFORM_WINDOWS
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
            log_action("[MQTT] WSAStartup failed");
            return false;
        }
#endif
        // DNS resolution
        struct addrinfo hints{}, *res = nullptr;
        hints.ai_family = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_protocol = IPPROTO_TCP;
        std::ostringstream portStr; portStr << port;
        int rc = getaddrinfo(host.c_str(), portStr.str().c_str(), &hints, &res);
        if (rc != 0 || !res) {
            log_action("[MQTT] getaddrinfo failed");
#ifdef PLATFORM_WINDOWS
            WSACleanup();
#endif
            return false;
        }

        socket_t s = INVALID_SOCKET_FD;
        for (struct addrinfo* p = res; p; p = p->ai_next) {
            s = (socket_t)socket(p->ai_family, p->ai_socktype, p->ai_protocol);
            if (s == INVALID_SOCKET_FD) continue;
            if (::connect(s, p->ai_addr, (int)p->ai_addrlen) == 0) break;
            close_socket(s);
            s = INVALID_SOCKET_FD;
        }
        freeaddrinfo(res);
        if (s == INVALID_SOCKET_FD) {
#ifdef PLATFORM_WINDOWS
            WSACleanup();
#endif
            log_action("[MQTT] connect failed");
            return false;
        }
        sock_ = s;

        // Build and send CONNECT packet (very minimal MQTT 3.1.1)
        std::vector<uint8_t> pkt;
        buildConnectPacket(pkt, clientId);
        if (!sendAll(pkt.data(), (int)pkt.size())) { cleanupOnError(); return false; }

        // Wait for CONNACK (4 bytes min)
        uint8_t buf[4];
        int r = recv(sock_, (char*)buf, (int)sizeof(buf), 0);
        if (r < 4) {
            log_action("[MQTT] failed to receive CONNACK");
            cleanupOnError();
            return false;
        }
        if (buf[0] != 0x20 || buf[3] != 0x00) {
            std::ostringstream ss; ss << "[MQTT] CONNACK error code=" << (int)buf[3];
            log_action(ss.str());
            cleanupOnError();
            return false;
        }
        connected_ = true;
        log_action(std::string("[MQTT] Connected to ") + host + ":" + std::to_string(port));
        return true;
    }

    void publish(const std::string& topic, const std::string& message) {
        if (!connected_) {
            log_action("[MQTT] publish requested while not connected");
            return;
        }
        std::vector<uint8_t> pkt;
        buildPublishPacket(pkt, topic, message);
        sendAll(pkt.data(), (int)pkt.size());
    }

    void disconnect() {
        if (sock_ != INVALID_SOCKET_FD) {
            uint8_t disc[] = { 0xE0, 0x00 };
            sendAll(disc, 2);
            close_socket(sock_);
            sock_ = INVALID_SOCKET_FD;
        }
        if (connected_) {
#ifdef PLATFORM_WINDOWS
            WSACleanup();
#endif
            connected_ = false;
        }
    }

private:
    socket_t sock_;
    bool connected_;

    bool sendAll(const void* data, int len) {
        const char* p = (const char*)data;
        int sent = 0;
        while (sent < len) {
#ifdef PLATFORM_WINDOWS
            int n = ::send(sock_, p + sent, len - sent, 0);
            if (n == SOCKET_ERROR) {
                std::ostringstream ss; ss << "[MQTT] send error: " << WSAGetLastError();
                log_action(ss.str());
                return false;
            }
#else
            ssize_t n = ::send(sock_, p + sent, len - sent, 0);
            if (n <= 0) {
                log_action("[MQTT] send error");
                return false;
            }
#endif
            sent += (int)n;
        }
        return true;
    }

    void cleanupOnError() {
        if (sock_ != INVALID_SOCKET_FD) {
            close_socket(sock_);
            sock_ = INVALID_SOCKET_FD;
        }
#ifdef PLATFORM_WINDOWS
        WSACleanup();
#endif
        connected_ = false;
    }

    void encodeRemainingLength(std::vector<uint8_t>& out, size_t length) {
        do {
            uint8_t byte = length % 128;
            length /= 128;
            if (length > 0) byte |= 128;
            out.push_back(byte);
        } while (length > 0);
    }

    void buildConnectPacket(std::vector<uint8_t>& out, const std::string& clientId) {
        std::string proto = "MQTT";
        uint8_t protoLevel = 4; // 3.1.1
        uint8_t flags = 0x02; // clean session
        uint16_t keepAlive = 60;

        std::vector<uint8_t> vh;
        // Protocol name length MSB LSB
        vh.push_back(0); vh.push_back((uint8_t)proto.size());
        vh.insert(vh.end(), proto.begin(), proto.end());
        vh.push_back(protoLevel);
        vh.push_back(flags);
        vh.push_back((uint8_t)(keepAlive >> 8));
        vh.push_back((uint8_t)(keepAlive & 0xFF));

        std::vector<uint8_t> payload;
        payload.push_back(0);
        payload.push_back((uint8_t)clientId.size());
        payload.insert(payload.end(), clientId.begin(), clientId.end());

        out.push_back(0x10); // CONNECT
        size_t rem = vh.size() + payload.size();
        encodeRemainingLength(out, rem);
        out.insert(out.end(), vh.begin(), vh.end());
        out.insert(out.end(), payload.begin(), payload.end());
    }

    void buildPublishPacket(std::vector<uint8_t>& out, const std::string& topic, const std::string& msg) {
        std::vector<uint8_t> vh;
        vh.push_back(0); vh.push_back((uint8_t)topic.size());
        vh.insert(vh.end(), topic.begin(), topic.end());
        std::vector<uint8_t> payload(msg.begin(), msg.end());
        out.push_back(0x30); // PUBLISH QoS 0
        size_t rem = vh.size() + payload.size();
        encodeRemainingLength(out, rem);
        out.insert(out.end(), vh.begin(), vh.end());
        out.insert(out.end(), payload.begin(), payload.end());
    }
};

// ---------- CommandServer (TCP socket server that receives ID:..;CMD:.. strings) ----------
class CommandServer {
public:
    CommandServer(int port, MqttSimpleClient& mqttClient)
    : port_(port), mqtt_(mqttClient), stopFlag_(false), listenSock_(INVALID_SOCKET_FD) {}

    void start() {
        stopFlag_.store(false);
        serverThread_ = std::thread(&CommandServer::serverLoop, this);
    }

    void stop() {
        stopFlag_.store(true);
        triggerAcceptBreak();
        if (serverThread_.joinable()) serverThread_.join();
    }

    std::map<std::string, std::string> snapshot() {
        std::lock_guard<std::mutex> lk(mu_);
        std::map<std::string, std::string> out;
        for (auto &p : statuses_) out[p.first] = (p.second.alarmed ? "ALARM" : "OK");
        return out;
    }

private:
    struct ClientStatus {
        std::string id;
        bool alarmed = false;
        std::chrono::system_clock::time_point lastUpdate;
    };

    int port_;
    MqttSimpleClient& mqtt_;
    std::atomic<bool> stopFlag_;
    std::thread serverThread_;
    std::mutex mu_;
    std::map<std::string, ClientStatus> statuses_;
    socket_t listenSock_;

    void triggerAcceptBreak() {
        // connect locally to wake accept
        socket_t s = INVALID_SOCKET_FD;
#ifdef PLATFORM_WINDOWS
        s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
#else
        s = socket(AF_INET, SOCK_STREAM, 0);
#endif
        if (s == INVALID_SOCKET_FD) return;
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = htons((u_short)port_);
        a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        ::connect(s, (sockaddr*)&a, sizeof(a));
        close_socket(s);
    }

    void serverLoop() {
#ifdef PLATFORM_WINDOWS
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
            log_action("[CMD-SRV] WSAStartup failed");
            return;
        }
#endif
        listenSock_ = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (listenSock_ == INVALID_SOCKET_FD) {
            log_action("[CMD-SRV] socket() failed");
#ifdef PLATFORM_WINDOWS
            WSACleanup();
#endif
            return;
        }
        sockaddr_in bindAddr{};
        bindAddr.sin_family = AF_INET;
        bindAddr.sin_addr.s_addr = htonl(INADDR_ANY);
        bindAddr.sin_port = htons((u_short)port_);

        int yes = 1;
        setsockopt(listenSock_, SOL_SOCKET, SO_REUSEADDR, (const char*)&yes, sizeof(yes));

        if (bind(listenSock_, (sockaddr*)&bindAddr, sizeof(bindAddr)) == SOCKET_ERROR) {
            std::ostringstream ss; ss << "[CMD-SRV] bind failed";
            log_action(ss.str());
            close_socket(listenSock_);
#ifdef PLATFORM_WINDOWS
            WSACleanup();
#endif
            return;
        }
        if (listen(listenSock_, SOMAXCONN) == SOCKET_ERROR) {
            log_action("[CMD-SRV] listen failed");
            close_socket(listenSock_);
#ifdef PLATFORM_WINDOWS
            WSACleanup();
#endif
            return;
        }
        std::ostringstream ss; ss << "[CMD-SRV] Listening on port " << port_; log_action(ss.str());

        while (!stopFlag_.load()) {
            sockaddr_in clientAddr{};
            socklen_t addrlen = sizeof(clientAddr);
            socket_t client = accept(listenSock_, (sockaddr*)&clientAddr, &addrlen);
            if (client == INVALID_SOCKET_FD) {
                if (stopFlag_.load()) break;
                log_action("[CMD-SRV] accept failed");
                continue;
            }
            std::thread(&CommandServer::handleClient, this, client).detach();
        }

        close_socket(listenSock_);
        listenSock_ = INVALID_SOCKET_FD;
#ifdef PLATFORM_WINDOWS
        WSACleanup();
#endif
        log_action("[CMD-SRV] Server stopped");
    }

    static inline void string_trim(std::string& s) {
        s = trim(s);
    }

    static std::string extractValue(const std::string& s, size_t start) {
        size_t p = s.find(';', start);
        if (p == std::string::npos) p = s.size();
        std::string v = s.substr(start, p - start);
        return trim(v);
    }

    void handleClient(socket_t client) {
        char buf[1024];
#ifdef PLATFORM_WINDOWS
        int r = recv(client, buf, (int)sizeof(buf)-1, 0);
#else
        ssize_t r = recv(client, buf, sizeof(buf)-1, 0);
#endif
        if (r > 0) {
            buf[r] = '\0';
            std::string cmd(buf);
            string_trim(cmd);
            processCommand(cmd);
        }
        close_socket(client);
    }

    void processCommand(const std::string& cmd) {
        // Expect "ID:123;CMD:ALARM" etc.
        size_t pid = cmd.find("ID:");
        size_t pcmd = cmd.find("CMD:");
        if (pid == std::string::npos || pcmd == std::string::npos) {
            log_action("[CMD-SRV] malformed command: " + cmd);
            return;
        }
        std::string id = extractValue(cmd, pid + 3);
        std::string action = extractValue(cmd, pcmd + 4);
        if (id.empty() || action.empty()) return;
        bool alarm = false;
        std::string actionUpper = action;
        std::transform(actionUpper.begin(), actionUpper.end(), actionUpper.begin(), ::toupper);
        if (actionUpper == "ALARM") alarm = true;
        else if (actionUpper == "NOTALARM" || actionUpper == "OK") alarm = false;
        else {
            log_action("[CMD-SRV] unknown action: " + action);
            return;
        }

        {
            std::lock_guard<std::mutex> lk(mu_);
            ClientStatus cs;
            cs.id = id;
            cs.alarmed = alarm;
            cs.lastUpdate = std::chrono::system_clock::now();
            statuses_[id] = cs;
        }

        // Build message & push to queues - emulate it came from client
        Message m;
        m.id = id;
        m.command = actionUpper;
        m.status = alarm ? "ALARM" : "OK";
        m.client_id = "socket_client";

        {
            std::lock_guard<std::mutex> lk(mtx);
            senderQueue.push(m);
        }
        cv_sender_to_mqtt.notify_one();

        // Also publish to MQTT via client if connected
        try {
            std::ostringstream oss;
            oss << "{ \"id\": \"" << id << "\", \"alarmed\": " << (alarm ? "true" : "false") << " }";
            mqtt_.publish("devices/status", oss.str());
        } catch (...) {
            // ignore publish errors
        }

        // add trace and save to eqmx
        Trace t; t.id = id; t.command = actionUpper; t.action = "socket_received"; t.executed = false; t.who = "cmd_server"; t.timestamp = now_iso(); t.client_id = "socket";
        add_trace(t);
        save_eqmx(m);
    }

    void save_eqmx(const Message& msg) {
        std::ofstream eqmx("eqmx.txt", std::ios::app);
        if (eqmx.is_open()) {
            eqmx << now_iso() << " | client_id=" << msg.client_id << " | id=" << msg.id << " | status=" << msg.status << " | command=" << msg.command << " | username=" << msg.username << " | login=" << msg.login << std::endl;
            eqmx.close();
        }
    }
};

// ---------- Persistence helper ----------
void save_eqmx_msg(const std::string& line) {
    std::ofstream eqmx("eqmx.txt", std::ios::app);
    if (eqmx.is_open()) {
        eqmx << line << std::endl;
        eqmx.close();
    }
}

// ---------- Global MQTT client instance ----------
MqttSimpleClient g_mqttClient;

// ---------- Publisher thread (takes messages from senderQueue and publishes) ----------
void publisher_thread() {
    // try to connect once
    bool mqtt_connected = g_mqttClient.connectToServer(conf.host, conf.port, "eqmx_bridge_cpp");
    if (!mqtt_connected) log_action("[PUBLISHER] MQTT connect failed (continuing in offline mode)");

    while (running.load()) {
        Message msg;
        {
            std::unique_lock<std::mutex> lk(mtx);
            cv_sender_to_mqtt.wait_for(lk, std::chrono::milliseconds(200), []{ return !senderQueue.empty() || !running.load(); });
            if (!running.load()) break;
            if (senderQueue.empty()) continue;
            msg = senderQueue.front();
            senderQueue.pop();
        }

        // Build payload
        std::map<std::string, std::string> pl;
        pl["id"] = msg.id;
        pl["status"] = msg.status;
        pl["command"] = msg.command;
        if (!msg.client_id.empty()) pl["client_id"] = msg.client_id;

        // convert to a JSON-ish string
        std::ostringstream oss;
        oss << "{";
        bool first = true;
        for (auto& kv : pl) {
            if (!first) oss << ", ";
            oss << "\"" << kv.first << "\": \"" << kv.second << "\"";
            first = false;
        }
        oss << "}";

        std::string payload = oss.str();
        std::string topic = "device/" + msg.id + "/cmd";

        // publish via MQTT client if connected
        try {
            g_mqttClient.publish(topic, payload);
        } catch (...) {
            log_action("[PUBLISHER] publish error (ignored)");
        }

        {
            std::lock_guard<std::mutex> lk(lastPublishedMtx);
            lastPublishedJson = payload;
        }

        Trace tr; tr.id = msg.id; tr.status = msg.status; tr.command = msg.command;
        tr.action = "published"; tr.executed = false; tr.who = "publisher"; tr.timestamp = now_iso(); tr.client_id = msg.client_id;
        add_trace(tr);

        save_eqmx_msg(now_iso() + " PUBLISHED id=" + msg.id + " client=" + msg.client_id);

        // enqueue for receiver execution simulation
        {
            std::lock_guard<std::mutex> lk(mtx);
            receiverExecQueue.push(msg);
        }
        cv_mqtt_to_receiver.notify_one();
    }
    log_action("[PUBLISHER] stopped");
}

// ---------- Receiver thread (consumes only the last queued) ----------
void receiver_thread() {
    while (running.load()) {
        Message msg;
        {
            std::unique_lock<std::mutex> lk(mtx);
            cv_mqtt_to_receiver.wait_for(lk, std::chrono::milliseconds(300), []{ return !receiverExecQueue.empty() || !running.load(); });
            if (!running.load()) break;
            if (receiverExecQueue.empty()) continue;
            // drain older
            while (receiverExecQueue.size() > 1) {
                Message dropped = receiverExecQueue.front();
                receiverExecQueue.pop();
                Trace tr; tr.id = dropped.id; tr.command = dropped.command; tr.action = "superseded"; tr.executed = false; tr.who = "receiver"; tr.timestamp = now_iso(); tr.client_id = dropped.client_id;
                add_trace(tr);
            }
            msg = receiverExecQueue.front();
            receiverExecQueue.pop();
        }

        log_action("[RECEIVER] Executing id=" + msg.id + " cmd=" + msg.command);
        std::this_thread::sleep_for(std::chrono::milliseconds(350)); // simulate work

        {
            std::lock_guard<std::mutex> lk(lastReceivedMtx);
            lastReceived = msg;
        }

        Trace exec; exec.id = msg.id; exec.status = msg.status; exec.command = msg.command;
        exec.action = "executed"; exec.executed = true; exec.who = "receiver"; exec.timestamp = now_iso(); exec.client_id = msg.client_id;
        add_trace(exec);

        save_eqmx_msg(now_iso() + " EXECUTED id=" + msg.id + " client=" + msg.client_id);

        // prepare response
        std::map<std::string, std::string> resp;
        resp["id"] = msg.id; resp["status"] = msg.status; resp["command"] = msg.command; resp["execute"] = "true"; resp["client_id"] = msg.client_id;
        std::ostringstream oss;
        oss << "{";
        bool first = true;
        for (auto& kv : resp) {
            if (!first) oss << ", ";
            oss << "\"" << kv.first << "\": \"" << kv.second << "\"";
            first = false;
        }
        oss << "}";
        Outgoing o; o.topic = "device/" + msg.id + "/resp"; o.payload = oss.str();

        {
            std::lock_guard<std::mutex> lk(mtx);
            mqttOutQueue.push(o);
        }
        cv_sender_to_mqtt.notify_one();
    }
    log_action("[RECEIVER] stopped");
}

// ---------- SendReceiver thread (publish responses) ----------
void send_receiver_thread() {
    while (running.load()) {
        Outgoing o;
        {
            std::unique_lock<std::mutex> lk(mtx);
            cv_sender_to_mqtt.wait_for(lk, std::chrono::milliseconds(300), []{ return !mqttOutQueue.empty() || !running.load(); });
            if (!running.load()) break;
            if (mqttOutQueue.empty()) continue;
            o = mqttOutQueue.front(); mqttOutQueue.pop();
        }

        log_action("[SENDREC] publishing resp topic=" + o.topic);
        try {
            g_mqttClient.publish(o.topic, o.payload);
        } catch (...) {
            // ignore
        }

        Trace t; t.id = ""; t.status = ""; t.command = o.payload; t.action = "response_sent"; t.executed = true; t.who = "sendrec"; t.timestamp = now_iso();
        add_trace(t);
    }
    log_action("[SENDREC] stopped");
}

// ---------- Web server thread (Crow) ----------
void web_server_thread(int port) {
    crow::SimpleApp app;

    // Serve static pages
    CROW_ROUTE(app, "/")([](){
        std::ifstream f("start.html");
        if (!f.is_open()) return crow::response(404, "start.html missing");
        std::stringstream ss; ss << f.rdbuf();
        crow::response r(ss.str()); r.set_header("Content-Type", "text/html"); return r;
    });

    CROW_ROUTE(app, "/sender")([](){
        std::ifstream f("sender.html");
        if (!f.is_open()) return crow::response(404, "sender.html missing");
        std::stringstream ss; ss << f.rdbuf();
        crow::response r(ss.str()); r.set_header("Content-Type", "text/html"); return r;
    });

    CROW_ROUTE(app, "/receiver")([](){
        std::ifstream f("receiver.html");
        if (!f.is_open()) return crow::response(404, "receiver.html missing");
        std::stringstream ss; ss << f.rdbuf();
        crow::response r(ss.str()); r.set_header("Content-Type", "text/html"); return r;
    });

    CROW_ROUTE(app, "/dashboard")([](){
        std::ifstream f("dashboard.html");
        if (!f.is_open()) return crow::response(404, "dashboard.html missing");
        std::stringstream ss; ss << f.rdbuf();
        crow::response r(ss.str()); r.set_header("Content-Type", "text/html"); return r;
    });

    // API: send (from sender UI)
    CROW_ROUTE(app, "/api/send").methods("POST"_method)
    ([](const crow::request& req){
        try {
            auto j = crow::json::load(req.body);
            if (!j) return crow::response(400, "invalid json");
            std::string username = j.has("username") ? j["username"].s() : std::string("");
            std::string login = j.has("login") ? j["login"].s() : std::string("");
            std::string client_id = j.has("client_id") ? j["client_id"].s() : std::string("");

            bool auth_ok = (username == conf.sender_user && login == conf.sender_login) ||
                           (username == "appdemo" && login == "demo");
            if (!auth_ok) return crow::response(403, "auth failed");

            Message m;
            m.id = j.has("id") ? j["id"].s() : std::string("");
            m.status = j.has("status") ? j["status"].s() : std::string("");
            m.command = j.has("command") ? j["command"].s() : std::string("");
            m.username = username; m.login = login; m.client_id = client_id;

            {
                std::lock_guard<std::mutex> lk(mtx);
                senderQueue.push(m);
            }
            cv_sender_to_mqtt.notify_one();

            Trace t; t.id = m.id; t.status = m.status; t.command = m.command; t.action = "sent"; t.executed = false; t.who = "sender"; t.timestamp = now_iso(); t.client_id = client_id;
            add_trace(t);

            save_eqmx_msg(now_iso() + " QUEUED id=" + m.id + " client=" + m.client_id);

            crow::response r(200, "queued");
            r.set_header("Content-Type", "text/plain");
            return r;
        } catch (const std::exception& ex) {
            crow::response r(500, std::string("internal error: ") + ex.what());
            r.set_header("Content-Type", "text/plain");
            return r;
        }
    });

    // API: last
    CROW_ROUTE(app, "/api/last")([](){
        crow::json::wvalue w;
        {
            std::lock_guard<std::mutex> lk(lastReceivedMtx);
            if (!lastReceived.id.empty()) {
                w["id"] = lastReceived.id;
                w["status"] = lastReceived.status;
                w["command"] = lastReceived.command;
                w["who"] = lastReceived.username;
                w["client_id"] = lastReceived.client_id;
                crow::response r(w.dump()); r.set_header("Content-Type", "application/json"); return r;
            }
        }
        std::lock_guard<std::mutex> lk2(lastPublishedMtx);
        if (!lastPublishedJson.empty()) {
            auto j = crow::json::load(lastPublishedJson);
            if (j) {
// crow::response r(j.dump());
// r.set_header("Content-Type", "application/json"); return r; }
      crow::response r;
r.write(j.dump());  // ✅ correct
r.set_header("Content-Type", "application/json");
            w["raw"] = lastPublishedJson; crow::response r(w.dump()); r.set_header("Content-Type", "application/json"); return r;
        }
        w["id"] = ""; w["status"] = ""; w["command"] = ""; w["client_id"] = "";
        crow::response r(w.dump()); r.set_header("Content-Type", "application/json"); return r;
    });

    // API: manual response
    CROW_ROUTE(app, "/api/response").methods("POST"_method)
    ([](const crow::request& req){
        try {
            auto j = crow::json::load(req.body);
            if (!j) return crow::response(400, "invalid json");
            std::string username = j.has("username") ? j["username"].s() : std::string("");
            std::string login = j.has("login") ? j["login"].s() : std::string("");
            std::string client_id = j.has("client_id") ? j["client_id"].s() : std::string("");
            bool auth_ok = (username == conf.receiver_user && login == conf.receiver_login) || (username == "appdemo" && login == "demo");
            if (!auth_ok) return crow::response(403, "auth failed");
            bool execute = j.has("execute") ? j["execute"].b() : true;
            std::string id = j.has("id") ? j["id"].s() : std::string("");
            if (id.empty()) {
                std::lock_guard<std::mutex> lk(lastReceivedMtx);
                id = lastReceived.id;
                client_id = lastReceived.client_id;
            }
            std::map<std::string, std::string> resp;
            resp["id"] = id;
            resp["execute"] = execute ? "true" : "false";
            resp["client_id"] = client_id;
            std::ostringstream oss;
            oss << "{";
            bool first = true;
            for (auto &kv : resp) {
                if (!first) oss << ", ";
                oss << "\"" << kv.first << "\": \"" << kv.second << "\"";
                first = false;
            }
            oss << "}";
            {
                std::lock_guard<std::mutex> lk(mtx);
                Outgoing o; o.topic = "device/" + id + "/resp"; o.payload = oss.str();
                mqttOutQueue.push(o);
            }
            cv_sender_to_mqtt.notify_one();
            Trace t; t.id = id; t.action = "manual_response"; t.executed = execute; t.who = "receiver_manual"; t.timestamp = now_iso(); t.client_id = client_id;
            add_trace(t);
            save_eqmx_msg(now_iso() + " MANUAL_RESPONSE id=" + id + " client=" + client_id);
            crow::response r(200, "response queued"); r.set_header("Content-Type", "text/plain"); return r;
        } catch (const std::exception& ex) {
            crow::response r(500, std::string("internal error: ") + ex.what()); r.set_header("Content-Type", "text/plain"); return r;
        }
    });

    // API: traces
    CROW_ROUTE(app, "/api/traces")([](){
        crow::json::wvalue::list arr;
        {
            std::lock_guard<std::mutex> lk(tracesMtx);
            for (const auto& t : traces) {
                crow::json::wvalue el;
                el["id"] = t.id;
                el["status"] = t.status;
                el["command"] = t.command;
                el["action"] = t.action;
                el["executed"] = t.executed;
                el["who"] = t.who;
                el["timestamp"] = t.timestamp;
                el["client_id"] = t.client_id;
                arr.push_back(el);
            }
        }
        crow::response r(crow::json::wvalue(arr).dump());
        r.set_header("Content-Type", "application/json");
        return r;
    });

    // API: read eqmx log
    CROW_ROUTE(app, "/api/eqmx")([](){
        crow::json::wvalue::list arr;
        std::ifstream f("eqmx.txt");
        if (f.is_open()) {
            std::string line;
            while (std::getline(f, line)) {
                crow::json::wvalue el;
                el["entry"] = line;
                arr.push_back(el);
            }
            f.close();
        }
        crow::response r(crow::json::wvalue(arr).dump());
        r.set_header("Content-Type", "application/json");
        return r;
    });

    app.port(port).multithreaded().run();
}

// ---------- main ----------
int main(int argc, char** argv) {
    logFile.open("app.log", std::ios::app);
    if (!logFile.is_open()) std::cerr << "Warning: cannot open app.log\n";

    if (!read_conf("CONF.txt")) {
        std::cerr << "[CONF] not found, using defaults\n";
        log_action("CONF missing; using defaults");
    } else {
        log_action("CONF loaded");
    }
    log_action("web_port=" + std::to_string(conf.web_port) + " host=" + conf.host + " port=" + std::to_string(conf.port) + " cmd_port=" + std::to_string(conf.cmd_port));

    // start background threads
    std::thread cmdServerThread;
    CommandServer* cmdServerPtr = nullptr;
    try {
        cmdServerPtr = new CommandServer(conf.cmd_port, g_mqttClient);
        cmdServerPtr->start();
    } catch (...) {
        log_action("[MAIN] Failed to start CommandServer");
    }

    std::thread pub(publisher_thread);
    std::thread rec(receiver_thread);
    std::thread sendrec(send_receiver_thread);
    std::thread web(web_server_thread, conf.web_port);

    std::cout << "Server running. Open http://127.0.0.1:" << conf.web_port << "/\n";
    std::cout << "Press Enter to stop...\n";
    std::cin.get();

    // shutdown
    running.store(false);
    cv_sender_to_mqtt.notify_all();
    cv_mqtt_to_receiver.notify_all();

    if (pub.joinable()) pub.join();
    if (rec.joinable()) rec.join();
    if (sendrec.joinable()) sendrec.join();

    // attempt to stop CommandServer gracefully
    if (cmdServerPtr) {
        cmdServerPtr->stop();
        delete cmdServerPtr;
        cmdServerPtr = nullptr;
    }

    // Crow's run() blocks; we detach web thread
    if (web.joinable()) web.detach();

    g_mqttClient.disconnect();

    log_action("Shutting down");
    if (logFile.is_open()) logFile.close();

    return 0;
}
