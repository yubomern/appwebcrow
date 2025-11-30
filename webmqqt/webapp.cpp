// main.cpp
// Minimal HTTP server + minimal MQTT 3.1.1 client (QoS0) + message queue
// Compile: g++ -std=c++17 main.cpp -pthread -o webapp

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <mutex>
#include <queue>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

// ----------------- Simple INI parser (very small) -----------------
struct Config {
    std::map<std::string,std::string> values;
};

Config parse_conf(const std::string &path) {
    Config c;
    std::ifstream f(path);
    if(!f) return c;
    std::string line, section;
    while(std::getline(f, line)){
        // trim
        auto trim = [](std::string s){
            size_t a = s.find_first_not_of(" \t\r\n");
            if(a==std::string::npos) return std::string();
            size_t b = s.find_last_not_of(" \t\r\n");
            return s.substr(a, b-a+1);
        };
        line = trim(line);
        if(line.empty()|| line[0]=='#' ) continue;
        if(line.front()=='[' && line.back()==']') { section = line; continue; }
        auto pos = line.find('=');
        if(pos==std::string::npos) continue;
        std::string key = trim(line.substr(0,pos));
        std::string val = trim(line.substr(pos+1));
        std::string full = section + "." + key; // e.g. [#sender].username
        c.values[full] = val;
    }
    return c;
}

// ----------------- Simple thread-safe message queue -----------------
struct Message {
    std::string topic;
    std::string payload; // JSON expected
};

class MsgQueue {
public:
    void push(Message m){
        std::unique_lock<std::mutex> lk(mtx);
        q.push(std::move(m));
        cv.notify_one();
    }
    // Wait and pop
    Message wait_and_pop(){
        std::unique_lock<std::mutex> lk(mtx);
        cv.wait(lk, [&]{return !q.empty() || stopped;});
        Message m;
        if(q.empty()) return m;
        m = std::move(q.front()); q.pop();
        return m;
    }
    void stop(){ std::unique_lock<std::mutex> lk(mtx); stopped = true; cv.notify_all(); }
private:
    std::queue<Message> q;
    std::mutex mtx;
    std::condition_variable cv;
    bool stopped{false};
};

MsgQueue globalQueue; // MQTT inbound messages

// ----------------- Minimal MQTT helpers (3.1.1) -----------------
// NOTE: Only implementing CONNECT, SUBSCRIBE, PUBLISH (QoS0) and basic PINGREQ.

static std::string make_utf8str(const std::string &s){
    uint16_t len = htons((uint16_t)s.size());
    std::string out;
    out.append(reinterpret_cast<const char*>(&len), 2);
    out += s;
    return out;
}

static std::string build_connect_packet(const std::string &client_id, const std::string &user, const std::string &pass){
    std::string payload;
    payload += make_utf8str("MQTT"); // Protocol Name
    payload.push_back(0x04); // Protocol Level 4
    // Connect Flags
    unsigned char flags = 0;
    if(!user.empty()) flags |= 0x80;
    if(!pass.empty()) flags |= 0x40;
    payload.push_back(flags);
    // Keep alive
    payload.push_back(0x00); payload.push_back(0x3C); // 60s
    // Client id
    payload += make_utf8str(client_id);
    if(!user.empty()) payload += make_utf8str(user);
    if(!pass.empty()) payload += make_utf8str(pass);

    // Fixed header
    std::string header;
    header.push_back(0x10); // CONNECT
    // remaining length (simple encoding; assuming <128)
    header.push_back((char)payload.size());
    return header + payload;
}

static std::string build_subscribe_packet(uint16_t packet_id, const std::string &topic){
    std::string payload;
    payload += make_utf8str(topic);
    payload.push_back(0x00); // QoS 0
    std::string var;
    // Packet id
    uint16_t pid = htons(packet_id);
    var.append(reinterpret_cast<const char*>(&pid), 2);
    var += payload;
    std::string header;
    header.push_back(0x82); // SUBSCRIBE, bits
    header.push_back((char)var.size());
    return header + var;
}

static std::string build_publish_packet(const std::string &topic, const std::string &msg){
    std::string var;
    var += make_utf8str(topic);
    var += msg; // payload
    std::string header;
    header.push_back(0x30); // PUBLISH, QoS0
    header.push_back((char)var.size());
    return header + var;
}

// Read exactly n bytes from fd (blocking)
static bool read_n(int fd, void *buf, size_t n){
    char *p = (char*)buf; size_t done = 0;
    while(done < n){
        ssize_t r = ::read(fd, p+done, n-done);
        if(r<=0) return false;
        done += r;
    }
    return true;
}

// ----------------- MQTT client thread -----------------
class MqttClient {
public:
    MqttClient(std::string host, int port, std::string client_id, std::string user, std::string pass, std::string topic_sub)
    : host(host), port(port), client_id(client_id), user(user), pass(pass), topic_sub(topic_sub){ }

    void start(){ th = std::thread(&MqttClient::run, this); }
    void stop(){ running=false; if(th.joinable()) th.join(); }
    bool publish(const std::string &topic, const std::string &msg){
        std::unique_lock<std::mutex> lk(sock_mtx);
        if(sock<0) return false;
        std::string pkt = build_publish_packet(topic, msg);
        ssize_t w = ::write(sock, pkt.data(), pkt.size());
        return w == (ssize_t)pkt.size();
    }
private:
    void run(){
        running = true;
        while(running){
            if(!connect_socket()) { std::this_thread::sleep_for(5s); continue; }
            // send CONNECT
            std::string conn = build_connect_packet(client_id, user, pass);
            if(::write(sock, conn.data(), conn.size()) != (ssize_t)conn.size()){ close_socket(); continue; }
            // read CONNACK
            unsigned char fixed[4];
            if(!read_n(sock, fixed, 4)) { close_socket(); continue; }
            // TODO: validate CONNACK (skip detailed checks)
            // subscribe
            static uint16_t pid = 1;
            std::string sub = build_subscribe_packet(pid++, topic_sub);
            ::write(sock, sub.data(), sub.size());

            // read loop
            while(running){
                unsigned char fh;
                ssize_t r = ::read(sock, &fh, 1);
                if(r<=0){ close_socket(); break; }
                unsigned char type = fh >> 4;
                // read remaining length (simple single-byte)
                unsigned char rem;
                if(!read_n(sock, &rem, 1)){ close_socket(); break; }
                std::vector<char> buf(rem);
                if(!read_n(sock, buf.data(), rem)){ close_socket(); break; }
                if(type==3){ // PUBLISH
                    // topic length
                    uint16_t tlen = (unsigned char)buf[0];
                    tlen = (tlen<<8) | (unsigned char)buf[1];
                    std::string topic(buf.data()+2, buf.data()+2+tlen);
                    std::string payload(buf.data()+2+tlen, rem - (2+tlen));
                    Message m{topic, payload};
                    globalQueue.push(std::move(m));
                }
                // ignore other types for brevity
            }
            // reconnect loop
        }
    }
    bool connect_socket(){
        std::unique_lock<std::mutex> lk(sock_mtx);
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if(sock<0) return false;
        struct sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        if(inet_pton(AF_INET, host.c_str(), &addr.sin_addr)<=0) { close_socket(); return false; }
        if(::connect(sock, (struct sockaddr*)&addr, sizeof(addr))<0){ close_socket(); return false; }
        return true;
    }
    void close_socket(){ std::unique_lock<std::mutex> lk(sock_mtx); if(sock>=0) { close(sock); sock=-1; } }

    std::string host; int port{1883};
    std::string client_id, user, pass, topic_sub;
    std::thread th; std::atomic<bool> running{false};
    int sock{-1}; std::mutex sock_mtx;
};

// ----------------- Tiny HTTP server for static + endpoints -----------------
// Supports: GET / -> app.html
// GET /messages -> returns and clears current last message as JSON
// POST /publish -> accepts JSON body and forwards to MQTT PUBLISH

std::string app_html = R"HTML(
<!doctype html>
<html>
<head><meta charset="utf-8"><title>EQMx Web</title></head>
<body>
<h2>Sender</h2>
<form id="pub">
  id: <input id="id" value="dev1"><br>
  status: <input id="status" value="ok"><br>
  command: <input id="command" value="not alarmed"><br>
  <button type="submit">Send</button>
</form>

<h2>Receiver</h2>
<pre id="inbox">(no messages)</pre>

<script>
async function postPublish(payload){
  await fetch('/publish', { method:'POST', headers:{'Content-Type':'application/json'}, body: JSON.stringify(payload)});
}

document.getElementById('pub').addEventListener('submit', async (e)=>{
  e.preventDefault();
  const payload = { id: document.getElementById('id').value,
                    status: document.getElementById('status').value,
                    command: document.getElementById('command').value };
  await postPublish(payload);
});

async function poll(){
  try{
    const r = await fetch('/messages');
    if(r.ok){
      const txt = await r.text();
      if(txt) document.getElementById('inbox').textContent = txt;
    }
  }catch(e){ /* ignore */ }
}
setInterval(poll, 1000);
</script>
</body>
</html>
)HTML";

// serve http on web_port
void http_server_loop(int web_port, MqttClient *mqtt){
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    int opt=1; setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in addr{}; addr.sin_family=AF_INET; addr.sin_addr.s_addr=INADDR_ANY; addr.sin_port=htons(web_port);
    if(bind(srv, (struct sockaddr*)&addr, sizeof(addr))<0){ perror("bind"); return; }
    if(listen(srv, 10)<0){ perror("listen"); return; }
    for(;;){
        int cl = accept(srv, nullptr, nullptr);
        if(cl<0) continue;
        std::thread([cl, mqtt](){
            char buf[4096]; ssize_t r = ::read(cl, buf, sizeof(buf)-1); if(r<=0){ close(cl); return; }
            buf[r]=0; std::string req(buf, r);
            // parse path
            std::istringstream iss(req);
            std::string method, path; iss >> method >> path;
            if(method=="GET" && path=="/"){
                std::ostringstream res; res << "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: " << app_html.size() << "\r\n\r\n" << app_html;
                auto s = res.str(); write(cl, s.data(), s.size()); close(cl); return;
            }
            if(method=="GET" && path=="/messages"){
                // try to pull next message without blocking
                Message m = globalQueue.wait_and_pop();
                std::string body = "";
                if(!m.payload.empty()) body = m.payload;
                std::ostringstream res; res << "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: " << body.size() << "\r\n\r\n" << body;
                auto s = res.str(); write(cl, s.data(), s.size()); close(cl); return;
            }
            if(method=="POST" && path=="/publish"){
                // find start of body
                auto pos = req.find("\r\n\r\n");
                std::string body = pos!=std::string::npos ? req.substr(pos+4) : std::string();
                // forward to mqtt
                if(mqtt) mqtt->publish("devices/sender", body);
                std::string resp = "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n";
                write(cl, resp.data(), resp.size()); close(cl); return;
            }
            // default 404
            std::string resp = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
            write(cl, resp.data(), resp.size()); close(cl);
        }).detach();
    }
}

int main(){
    auto cfg = parse_conf("conf.txt");
    std::string host = cfg.values.count("[#conf_glob].host")?cfg.values["[#conf_glob].host"]:"127.0.0.1";
    int port = cfg.values.count("[#conf_glob].port")?std::stoi(cfg.values["[#conf_glob].port"]):1883;
    int web_port = cfg.values.count("[#conf_glob].web_port")?std::stoi(cfg.values["[#conf_glob].web_port"]):18084;
    std::string client_id = cfg.values.count("[#conf_glob].client_id")?cfg.values["[#conf_glob].client_id"]:"web_client_01";
    std::string user = cfg.values.count("[#sender].username")?cfg.values["[#sender].username"]:"";
    std::string pass = cfg.values.count("[#sender].login")?cfg.values["[#sender].login"]:"";
    std::string topic_sub = cfg.values.count("[#conf_glob].topic_sub")?cfg.values["[#conf_glob].topic_sub"]:"devices/receiver";

    MqttClient mqtt(host, port, client_id, user, pass, topic_sub);
    mqtt.start();

    // Worker thread to process inbound messages and optionally react
    std::atomic<bool> running{true};
    std::thread worker([&]{
        while(running){
            Message m = globalQueue.wait_and_pop();
            if(m.payload.empty()) continue;
            // simple action: if JSON contains "command":"alarm" then print
            std::cout << "Received on topic="<<m.topic<<" payload="<<m.payload<<"\n";
            // Example: forward trace command back to EQMx
            // If payload contains alarmed -> send trace
            if(m.payload.find("alarmed")!=std::string::npos){
                std::string trace = "{\"id\":\"trace\",\"cmd\":\"trace_received\"}";
                mqtt.publish("devices/trace", trace);
            }
        }
    });

    // start http server (blocks)
    http_server_loop(web_port, &mqtt);

    // cleanup (never reached in this minimal example)
    running=false; globalQueue.stop(); mqtt.stop(); worker.join();
    return 0;
}
