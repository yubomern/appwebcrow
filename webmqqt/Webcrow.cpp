// mqqt_web_app.cpp
// Compile (Linux): g++ mqqt_web_app.cpp -lpthread -o mqqt_web_app
// Requires crow_all.h in include path

#include "crow.h"
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <vector>
#include <map>
#include <cstring>
#include <future>
#include <thread>
#include <cstdio>
#include <stdio.h>
#include <cstring>
#include <string.h>

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET socket_t;
#define close_socket closesocket
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
typedef int socket_t;
#define INVALID_SOCKET (-1)
#define close_socket close
#endif

// --- Data structures ---
struct Message {
    std::string id;
    std::string status;
    std::string command;
    std::string username;
    std::string login;
    // additional map payload (string values)
    std::map<std::string, std::string> raw;
};

struct Outgoing {
    std::string topic;
    std::string payload;
};

std::queue<Message> senderQueue;         // posted by web -> mqtt publisher
std::queue<Outgoing> mqttOutQueue;      // messages sent to broker
std::queue<Message> receiverExecQueue;  // messages delivered to receiver (after mqtt publish)
std::mutex mtx;
std::condition_variable cv_sender_to_mqtt;
std::condition_variable cv_mqtt_to_receiver;
std::atomic<bool> running(true);

// Keep last received for receiver UI
Message lastReceived;
std::mutex lastReceivedMtx;

// device map (so mp["Q04555581"] works)
std::map<std::string, std::string> device_map;
std::mutex device_map_mtx;

// Config
struct Config {
    std::string sender_user;
    std::string sender_login;
    std::string receiver_user;
    std::string receiver_login;
    std::string host = "127.0.0.1";
    int port = 1883;
    int web_port = 18084;
    std::string client_id = "cpp_client_crow";
    std::string python_server_host = "127.0.0.1";
    int python_server_port = 5000;
} conf;

// simple helper: remove spaces
static inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// Parse CONF.txt simple parser
bool read_conf(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) return false;
    std::string line, section;
    while (std::getline(f, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (line.size() >= 2 && line[0] == '[' && line.back() == ']') {
            section = line;
            continue;
        }
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;
        std::string key = trim(line.substr(0, pos));
        std::string val = trim(line.substr(pos + 1));
        // map keys
        if (section.find("sender") != std::string::npos) {
            if (key == "username") conf.sender_user = val;
            if (key == "login") conf.sender_login = val;
        }
        else if (section.find("reciver") != std::string::npos || section.find("receiver") != std::string::npos) {
            if (key == "username") conf.receiver_user = val;
            if (key == "login") conf.receiver_login = val;
        }
        else if (section.find("conf_glob") != std::string::npos) {
            if (key == "host") conf.host = val;
            else if (key == "port") conf.port = std::stoi(val);
            else if (key == "web_port") conf.web_port = std::stoi(val);
            else if (key == "client_id") conf.client_id = val;
            else if (key == "python_host") conf.python_server_host = val;
            else if (key == "python_port") conf.python_server_port = std::stoi(val);
        }
        else {
            // tolerate top-level keys too
            if (key == "host") conf.host = val;
            if (key == "port") conf.port = std::stoi(val);
            if (key == "client_id") conf.client_id = val;
        }
    }
    return true;
}

// Build a small JSON payload using crow's wvalue
std::string mapToJsonString(const std::map<std::string, std::string>& m) {
    crow::json::wvalue w;
    for (auto& p : m) w[p.first] = p.second;
    std::ostringstream os; os << w.dump();
    return os.str();
}

// Simple TCP function to contact Python device server and get a response (synchronous)
std::string call_python_server(const std::string& host, int port, const std::string& msg, int timeout_ms = 2000) {
#if defined(_WIN32)
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
#if defined(_WIN32)
        WSACleanup();
#endif
        return "ERR: socket";
    }
    sockaddr_in serv{};
    serv.sin_family = AF_INET; serv.sin_port = htons(port);
    if (inet_pton(AF_INET, host.c_str(), &serv.sin_addr) <= 0) {
        close_socket(sock);
#if defined(_WIN32)
        WSACleanup();
#endif
        return "ERR: invalid host";
    }
    // set non-blocking connect approach omitted for brevity; simple connect
    if (connect(sock, (sockaddr*)&serv, sizeof(serv)) < 0) {
        close_socket(sock);
#if defined(_WIN32)
        WSACleanup();
#endif
        return "ERR: connect failed";
    }

    // send message (terminated by newline)
    std::string tosend = msg + "\n";
    send(sock, tosend.c_str(), (int)tosend.size(), 0);

    // read simple response (up to 4096)
    char buf[4096]; std::string resp;
    int n = recv(sock, buf, sizeof(buf) - 1, 0);
    if (n > 0) {
        buf[n] = 0; resp = std::string(buf);
    }
    close_socket(sock);
#if defined(_WIN32)
    WSACleanup();
#endif
    return resp;
}

// Simple TCP publisher that imitates minimal MQTT CONNECT + PUBLISH (NOT full MQTT)
void mqtt_publish_thread(const std::string& host, int port) {
#if defined(_WIN32)
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif

    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "[MQTT] socket() failed\n";
        return;
    }

    sockaddr_in serv{};
    serv.sin_family = AF_INET;
    serv.sin_port = htons(port);
    if (inet_pton(AF_INET, host.c_str(), &serv.sin_addr) <= 0) {
        std::cerr << "[MQTT] invalid host\n";
        close_socket(sock);
#if defined(_WIN32)
        WSACleanup();
#endif
        return;
    }

    if (connect(sock, (sockaddr*)&serv, sizeof(serv)) < 0) {
        std::cerr << "[MQTT] connect failed to " << host << ":" << port << "\n";
        close_socket(sock);
#if defined(_WIN32)
        WSACleanup();
#endif
        return;
    }

    std::cout << "[MQTT] Connected to broker " << host << ":" << port << " using client_id=" << conf.client_id << "\n";

    // Build and send a minimal CONNECT-like payload containing client id
    std::vector<uint8_t> connect_packet;
    connect_packet.push_back(0x10);
    std::string protocol = "MQTT";
    std::string client_id = conf.client_id;
    // craft payload (demo only)
    std::string payload;
    payload += '\x00'; payload += '\x04'; payload += protocol;
    payload += '\x04';
    payload += '\x02';
    payload += '\x00'; payload += '\x3C';
    payload += '\x00'; payload += (char)client_id.size();
    payload += client_id;
    connect_packet.push_back((uint8_t)payload.size());
    connect_packet.insert(connect_packet.end(), payload.begin(), payload.end());
    send(sock, (const char*)connect_packet.data(), connect_packet.size(), 0);
    std::cout << "[MQTT] CONNECT sent\n";

    // main loop: wait for senderQueue items, publish them and notify receiver
    while (running) {
        Message msg;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv_sender_to_mqtt.wait_for(lock, std::chrono::milliseconds(200),
                [] { return !senderQueue.empty() || !running; });
            if (!running) break;
            if (senderQueue.empty()) continue;
            msg = senderQueue.front();
            senderQueue.pop();
        }

        // Build a simple PUBLISH-like payload
        std::string topic = "device/" + msg.id + "/cmd";
        std::map<std::string, std::string> pl = msg.raw;
        pl["id"] = msg.id;
        pl["status"] = msg.status;
        pl["command"] = msg.command;
        std::string jsonPayload = mapToJsonString(pl);

        // Build very simple packet: [byte 0x30][len][topic_len(2)][topic][payload]
        std::vector<uint8_t> packet;
        packet.push_back(0x30);
        uint16_t topic_len = (uint16_t)topic.size();
        std::vector<uint8_t> body;
        body.push_back((topic_len >> 8) & 0xFF);
        body.push_back(topic_len & 0xFF);
        body.insert(body.end(), topic.begin(), topic.end());
        body.insert(body.end(), jsonPayload.begin(), jsonPayload.end());
        packet.push_back((uint8_t)body.size());
        packet.insert(packet.end(), body.begin(), body.end());

        // send (error handling basic)
        size_t sent = send(sock, (const char*)packet.data(), (int)packet.size(), 0);
        if (sent <= 0) {
            std::cerr << "[MQTT] publish failed or broker closed\n";
            break;
        }
        std::cout << "[MQTT] Published topic=" << topic << " payload=" << jsonPayload << "\n";

        // After publishing, notify receiver thread: put into receiverExecQueue
        {
            std::lock_guard<std::mutex> lk(mtx);
            receiverExecQueue.push(msg);
        }
        cv_mqtt_to_receiver.notify_one();
    }

    close_socket(sock);
#if defined(_WIN32)
    WSACleanup();
#endif
    std::cout << "[MQTT] publisher stopped\n";
}

// receiver thread: waits until mqtt publishes a message then executes it (and calls Python device server)
void receiver_thread() {
    while (running) {
        Message msg;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv_mqtt_to_receiver.wait_for(lock, std::chrono::milliseconds(300),
                [] { return !receiverExecQueue.empty() || !running; });
            if (!running) break;
            if (receiverExecQueue.empty()) continue;
            msg = receiverExecQueue.front();
            receiverExecQueue.pop();
        }

        std::cout << "[RECEIVER] Executing command for id=" << msg.id << " cmd=" << msg.command << "\n";

        // If command is "getdevice" or "setdevice" or custom JSON, handle accordingly:
        std::string response_from_python;
        if (msg.command.rfind("getdevice", 0) == 0) {
            // call python server: "getdevice <id>"
            std::string cmd = "get " + msg.id;
            response_from_python = call_python_server(conf.python_server_host, conf.python_server_port, cmd);
            // optionally update device_map with returned value (if simple)
            {
                std::lock_guard<std::mutex> dm(device_map_mtx);
                device_map[msg.id] = trim(response_from_python);
            }
        }
        else if (msg.command.rfind("setdevice", 0) == 0) {
            // expected "setdevice <id> <arg>"
            // try to extract arg from raw map or command
            std::string arg;
            if (msg.raw.count("arg")) arg = msg.raw.at("arg");
            else {
                // parse command tokens
                std::istringstream iss(msg.command);
                std::string tok; iss >> tok; // setdevice
                iss >> tok; // id
                iss >> arg;
            }
            std::string cmd = "set " + msg.id + " " + arg;
            response_from_python = call_python_server(conf.python_server_host, conf.python_server_port, cmd);
            // update map
            {
                std::lock_guard<std::mutex> dm(device_map_mtx);
                device_map[msg.id] = arg;
            }
        }
        else {
            // Generic command: forward to python server as-is (prefix with id)
            std::string cmd = msg.command + " " + msg.id;
            response_from_python = call_python_server(conf.python_server_host, conf.python_server_port, cmd);
        }

        // simulate work:
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        // update lastReceived for UI
        {
            std::lock_guard<std::mutex> lk(lastReceivedMtx);
            lastReceived = msg;
            lastReceived.raw["python_response"] = response_from_python;
        }

        // Prepare a response message to publish by send_receiver_thread
        {
            std::lock_guard<std::mutex> lk(mtx);
            std::map<std::string, std::string> resp;
            resp["id"] = msg.id;
            resp["status"] = msg.status;
            resp["command"] = msg.command;
            resp["execute"] = "true";
            resp["python_response"] = response_from_python;
            std::string respJson = mapToJsonString(resp);
            Outgoing o; o.topic = "device/" + msg.id + "/resp"; o.payload = respJson;
            mqttOutQueue.push(o);
        }
        // notify any thread that sends receiver responses
        cv_sender_to_mqtt.notify_one();
    }
    std::cout << "[RECEIVER] stopped\n";
}

// A thread that sends responses placed in mqttOutQueue to the broker.
void send_receiver_thread(const std::string& host, int port) {
#if defined(_WIN32)
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
#if defined(_WIN32)
        WSACleanup();
#endif
        std::cerr << "[SENDREC] socket failed\n"; return;
    }
    sockaddr_in serv{};
    serv.sin_family = AF_INET; serv.sin_port = htons(port);
    inet_pton(AF_INET, host.c_str(), &serv.sin_addr);
    if (connect(sock, (sockaddr*)&serv, sizeof(serv)) < 0) {
        std::cerr << "[SENDREC] connect failed\n"; close_socket(sock);
#if defined(_WIN32)
        WSACleanup();
#endif
        return;
    }

    while (running) {
        Outgoing o;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv_sender_to_mqtt.wait_for(lock, std::chrono::milliseconds(300),
                [] { return !mqttOutQueue.empty() || !running; });
            if (!running) break;
            if (mqttOutQueue.empty()) continue;
            o = mqttOutQueue.front(); mqttOutQueue.pop();
        }

        // Pack and send same simple format as publisher
        std::string topic = o.topic;
        std::string payload = o.payload;
        std::vector<uint8_t> packet;
        packet.push_back(0x30);
        uint16_t topic_len = (uint16_t)topic.size();
        std::vector<uint8_t> body;
        body.push_back((topic_len >> 8) & 0xFF);
        body.push_back(topic_len & 0xFF);
        body.insert(body.end(), topic.begin(), topic.end());
        body.insert(body.end(), payload.begin(), payload.end());
        packet.push_back((uint8_t)body.size());
        packet.insert(packet.end(), body.begin(), body.end());

        send(sock, (const char*)packet.data(), (int)packet.size(), 0);
        std::cout << "[SENDREC] published response topic=" << topic << " payload=" << payload << "\n";
    }

    close_socket(sock);
#if defined(_WIN32)
    WSACleanup();
#endif
    std::cout << "[SENDREC] stopped\n";
}

std::mutex _pymtx;
void  run_py(const std::string &commnnd ) 
{
   FILE *pfile  =NULL  ;
   pfile  = popen (commnnd.c_str() , "r" ) ;
   if(!pfile) return   ;

   std::string line  ;
   char  buffer   [10244] ;
   while (fgets (buffer  , sizeof(buffer ) , pfile )) {
      std::lock_guard<std::mutex> lk (_pymtx );
      line =  std::string (buffer ); 
   
   }
pclose(pfile);


}
// WEB server thread: Crow app
void web_thread_func(int web_port) {
    crow::SimpleApp app;

    // Serve static HTML (with utf-8 content-type)
    CROW_ROUTE(app, "/sender")
        ([]() {
        std::ifstream t("sender_app.html");
        if (!t.is_open()) {
            crow::response r(500, "sender_index.html missing");
            r.set_header("Content-Type", "text/plain; charset=utf-8");
            return r;
        }
        std::stringstream ss; ss << t.rdbuf();
        crow::response r(ss.str());
        r.set_header("Content-Type", "text/html; charset=utf-8");
        return r;
            });

    CROW_ROUTE(app, "/")
        ([]() {
        std::ifstream t("appdash.html");
        if (!t.is_open()) {
            crow::response r(500, "sender_index.html missing");
            r.set_header("Content-Type", "text/plain; charset=utf-8");
            return r;
        }
        std::stringstream ss; ss << t.rdbuf();
        crow::response r(ss.str());
        r.set_header("Content-Type", "text/html; charset=utf-8");
        return r;
            });



    CROW_ROUTE(app, "/receiver")
        ([]() {
        std::ifstream t("recever_app.html");
        if (!t.is_open()) {
            crow::response r(500, "receiver_app.html missing");
            r.set_header("Content-Type", "text/plain; charset=utf-8");
            return r;
        }
/*
CROW_ROUTE(app, "/dash")
        ([]() {
        std::ifstream t("appdash.html");
        if (!t.is_open()) {
            crow::response r(500, "receiver ");
            r.set_header("Content-Type", "text/plain; charset=utf-8");
            return r;
        }*/
        std::stringstream ss; ss << t.rdbuf();
        crow::response r(ss.str());
        r.set_header("Content-Type", "text/html; charset=utf-8");
        return r;
            });

    // API: send from web -> server pushes to senderQueue
    CROW_ROUTE(app, "/api/send").methods("POST"_method)
        ([](const crow::request& req) {
        auto j = crow::json::load(req.body);
        if (!j) return crow::response(400, "invalid json");
        std::string username = j.has("username") ? j["username"].s() : std::string("");
        std::string login = j.has("login") ? j["login"].s() : std::string("");
        if (username != conf.sender_user || login != conf.sender_login) {
            return crow::response(403, "auth failed");
        }
        Message m;
        // support both lowercase keys and your specified camelcase keys
        std::string id;
        if (j.has("IDCodeAppareil")) id = j["IDCodeAppareil"].s();
        else if (j.has("id")) id = j["id"].s();
        m.id = id;
        m.status = j.has("status") ? (j["status"].t() == crow::json::type::String ? j["status"].s() : std::string("")) : std::string("");
        // command may be provided or derived
        if (j.has("command")) m.command = j["command"].s();
        else if (j.has("action")) m.command = j["action"].s();
        else if (j.has("cmd")) m.command = j["cmd"].s();
        else {
            // default to setdevice if arg provided (common use)
            if (j.has("arg")) {
                m.command = "set";
            }
            else {
                m.command = "get";
                // Remplacez la ligne suivante :
                // m.status = j.has("status") ? (j["status"].is_string() ? j["status"].s() : std::string("")) : std::string("");
                // par :

                m.status = (j.has("status") && j["status"].t() == crow::json::type::String) ? j["status"].s() : std::string("");
            }
        }
        m.username = username; m.login = login;

        // store raw values into m.raw (convert everything to string)
                // store raw values into m.raw (convert everything to string)
        for (auto& kv : j) {
            std::string key = std::string(kv.key());
            const auto& val = kv; // kv is un seul `crow::json::rvalue`, pas une pair
            if (val.t() ==  crow::json::type::String) m.raw[key] = val.s();
           
            // Remplacez la ligne suivante dans la boucle for (auto& kv : j):
            // else if (val.is_number()) m.raw[key] = std::to_string((long long)val.i());

            // Par ce code qui utilise le type du rvalue :
            else if (val.t() == crow::json::type::Number) m.raw[key] = std::to_string((long long)val.i());
            else {
                // try dump
                std::ostringstream os; os << val;
                m.raw[key] = os.str();
            }
        }
        // ensure ID fields also present as friendly keys:
        if (m.raw.count("IDCodeAppareil") == 0 && !m.id.empty()) m.raw["IDCodeAppareil"] = m.id;

        {
            std::lock_guard<std::mutex> lk(mtx);
            senderQueue.push(m);
        }
        cv_sender_to_mqtt.notify_one();
        return crow::response(200, "queued");
            });

    // API: receiver get last
    CROW_ROUTE(app, "/api/last")
        ([]() {
        crow::json::wvalue w;
        {
            std::lock_guard<std::mutex> lk(lastReceivedMtx);
            w["id"] = lastReceived.id;
            w["status"] = lastReceived.status;
            w["command"] = lastReceived.command;
            w["username"] = lastReceived.username;
            w["login"] = lastReceived.login;
            crow::json::wvalue raw;
            for (auto& p : lastReceived.raw) raw[p.first] = p.second;
            w["raw"] = std::move(raw);
        }
        crow::response r{ w };
        r.set_header("Content-Type", "application/json; charset=utf-8");
        return r;
            });

    // API: receiver send response manually (optional)
    CROW_ROUTE(app, "/api/response").methods("POST"_method)
        ([](const crow::request& req) {
        auto j = crow::json::load(req.body);
        if (!j) return crow::response(400, "invalid json");
        std::string username = j.has("username") ? j["username"].s() : std::string("");
        std::string login = j.has("login") ? j["login"].s() : std::string("");
        if (username != conf.receiver_user || login != conf.receiver_login) {
            return crow::response(403, "auth failed");
        }
        bool execute = j.has("execute") ? j["execute"].b() : true;
        std::string id = j.has("id") ? j["id"].s() : lastReceived.id;
        std::map<std::string, std::string> resp;
        resp["id"] = id;
        resp["execute"] = execute ? "true" : "false";
        std::string payload = mapToJsonString(resp);
        {
            std::lock_guard<std::mutex> lk(mtx);
            Outgoing o; o.topic = "device/" + id + "/resp"; o.payload = payload;
            mqttOutQueue.push(o);
        }
        cv_sender_to_mqtt.notify_one();
        return crow::response(200, "response queued");
            });

    // API: get device map value
    CROW_ROUTE(app, "/api/getdevice/<string>")
        ([](const crow::request&, std::string id) {
        crow::json::wvalue w;
        std::lock_guard<std::mutex> lg(device_map_mtx);
        if (device_map.count(id)) w["value"] = device_map[id];
        else w["value"] = "";
        crow::response r{ w };
        r.set_header("Content-Type", "application/json; charset=utf-8");
        return r;
            });

    app.port(web_port).multithreaded().run();
}

int main(int argc, char** argv) {
    // Read config
    if (!read_conf("CONF.txt")) {
        std::cerr << "Could not read CONF.txt, using defaults\n";
    }
    std::cout << "CONF: host=" << conf.host << " port=" << conf.port << " web_port=" << conf.web_port << " client_id=" << conf.client_id << "\n";

    // initialize sample device_map entry from requirements (you can load from file)
    {
        std::lock_guard<std::mutex> lg(device_map_mtx);
        device_map["Q04555581"] = "initial_value";
    }

    // start threads
    std::thread mqttPub(mqtt_publish_thread, conf.host, conf.port);
    std::thread receiver(receiver_thread);
    std::thread senderWeb(web_thread_func, conf.web_port);
    std::thread sendRec(send_receiver_thread, conf.host, conf.port);
    std::string  cm= "python3 get.py" ;
    std::thread runpyapp  (run_py  , cm ) ;
    cm = "python3 set.py " ;
    std::future  <void> runingf = std::async  (std::launch ::async,  run_py , cm ) ;
    
    
    runingf .get();

    std::cout << "Press Enter to stop...\n";
    std::cin.get();

    running = false;
    cv_sender_to_mqtt.notify_all();
    cv_mqtt_to_receiver.notify_all();

    if (mqttPub.joinable()) mqttPub.join();
    if (receiver.joinable()) receiver.join();
    if (sendRec.joinable()) sendRec.join();
    if (senderWeb.joinable()) senderWeb.detach();
    if(runpyapp  .joinable() )  runpyapp  .join() ;

    std::cout << "Shutdown complete\n";
    return 0;
}
