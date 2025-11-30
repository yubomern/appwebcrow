#pragma once

#include <crow.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <mutex>
#include <queue>
#include <condition_variable>
#include <atomic>
#include <vector>
#include <map>
#include <algorithm>
#include <chrono>
#include <deque>
#include <cctype>
#include <cstring>
#include <sys/types.h>
#include "commandes.h"
#include  <ctime>
#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET socket_t;
#define close_socket closesocket
#pragma comment(lib, "Ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
typedef int socket_t;
#define INVALID_SOCKET (-1)
#define close_socket close
#endif


#include "../include/routes/system.h"
#include "../include/routes/partition.h"
#include "../include/routes/zone.h"
#include "../include/routes/device.h"
#include "../include/models/cmd.h"


// -----------------------------
// Globals & Structures
// -----------------------------
std::queue<std::string> senderQueue;
std::mutex qmtx;
std::condition_variable qcv;
std::atomic<bool> running(true);
DEV_CMD *cmd {} ; 

// logging
std::mutex logmtx;
std::deque<std::string> logBuffer;
const size_t LOG_BUFFER_MAX = 400;
const std::string LOG_FILE = "eqmx_log.txt";

// track connected clients (receiver)
std::mutex clients_mtx;
std::vector<std::string> connected_clients; // peer strings

// config structure
struct Config {
    std::string broker = "127.0.0.1";
    int broker_port = 1886;
    std::string client_id = "eqmx_default_client";
    std::string topic_prefix = "device";
    int web_port = 18084;
    std::string sender_user = "testsender";
    std::string sender_login = "sender12";
    std::string receiver_user = "testreceiver";
    std::string receiver_login = "testreceiver12";
} conf;

// Build a small JSON payload using crow's wvalue
std::string mapToJsonString(const std::map<std::string, std::string>& m) {
    crow::json::wvalue w;
    for (auto& p : m) w[p.first] = p.second;
    std::ostringstream os; os << w.dump();
    return os.str();
}
// --- Data structures ---
struct Message {
    std::string id;
    std::string status;
    std::string command;
    std::string username;
    std::string login;
};

struct Outgoing {
    std::string topic;
    std::string payload;
};

std::queue<Message> senderQueuev2;         // posted by web (sender) -> mqtt publisher
std::queue<Outgoing> mqttOutQueue;      // messages sent to broker
std::queue<Message> receiverExecQueue;  // messages delivered to receiver (after mqtt publish)
std::mutex mtx;
Message lastReceived;
std::mutex lastReceivedMtx;
std::condition_variable  cv_mqtt_to_receiver;
std::condition_variable cv_sender_to_mqtt;
// receiver thread: waits until mqtt publishes a message then executes it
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

        // simulate "execute" only after last mqtt publish occurred for this msg
        // (we are notified only after publish above)
        std::cout << "[RECEIVER] Executing command for id=" << msg.id << " cmd=" << msg.command << "\n";

        // simulate work:
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        // update lastReceived for UI
        {
            std::lock_guard<std::mutex> lk(lastReceivedMtx);
            lastReceived = msg;
        }

        // Prepare a response message to publish by send_receiver_thread
        {
            std::lock_guard<std::mutex> lk(mtx);
            // pack into mqttOutQueue with topic "device/<id>/resp"
            std::map<std::string, std::string> resp;
            resp["id"] = msg.id;
            resp["status"] = msg.status;
            resp["command"] = msg.command;
            resp["execute"] = "true";
            std::string respJson = mapToJsonString(resp);
            Outgoing o; o.topic = "device/" + msg.id + "/resp"; o.payload = respJson;
            mqttOutQueue.push(o);
        }
        // notify any thread that sends receiver responses
        cv_sender_to_mqtt.notify_one();
    }
    std::cout << "[RECEIVER] stopped\n";
}
// -----------------------------
// Utilities
// -----------------------------
static inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static inline std::vector<std::string> split_tokens(const std::string& s, char delim = ' ') {
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string token;
    while (std::getline(ss, token, delim)) out.push_back(token);
    return out;
}

void append_log(const std::string& line) {
    std::lock_guard<std::mutex> lk(logmtx);
    std::ostringstream os;
    tm tt;
    auto t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    
    os << std::time(&t) << "\n";// std::put_time(std::asctime(&tt), "%Y-%m-%d %H:%M:%S") << " " << line;
    std::string s = os.str();
    if (logBuffer.size() >= LOG_BUFFER_MAX) logBuffer.pop_front();
    logBuffer.push_back(s);
    // append persistently
    std::ofstream out(LOG_FILE, std::ios::app);
    if (out.is_open()) out << s << "\n";
    std::cout << s << std::endl;
}

// -----------------------------
// INI parser (reads config.ini or CONF.txt)
// -----------------------------
bool read_config_ini(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) return false;
    std::string line, section;
    while (std::getline(f, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (line.size() > 1 && line.front() == '[' && line.back() == ']') {
            section = line.substr(1, line.size() - 2);
            std::transform(section.begin(), section.end(), section.begin(), [](unsigned char c) { return std::tolower(c); });
            continue;
        }
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;
        std::string key = trim(line.substr(0, pos));
        std::string val = trim(line.substr(pos + 1));
        std::string skey = key;
        std::transform(skey.begin(), skey.end(), skey.begin(), [](unsigned char c) { return std::tolower(c); });
        if (section == "conf_glob" || section == "conf" || section == "conf_glob ") {
            if (skey == "broker") conf.broker = val;
            else if (skey == "broker_port") conf.broker_port = std::stoi(val);
            else if (skey == "client_id") conf.client_id = val;
            else if (skey == "topic_prefix") conf.topic_prefix = val;
            else if (skey == "web_port") conf.web_port = std::stoi(val);
        }
        else if (section == "sender") {
            if (skey == "username") conf.sender_user = val;
            else if (skey == "login") conf.sender_login = val;
        }
        else if (section == "receiver" || section == "reciver") {
            if (skey == "username") conf.receiver_user = val;
            else if (skey == "login") conf.receiver_login = val;
        }
        else {
            // tolerate key outside section
            if (skey == "broker") conf.broker = val;
            else if (skey == "broker_port") conf.broker_port = std::stoi(val);
            else if (skey == "web_port") conf.web_port = std::stoi(val);
        }
    }
    return true;
}

// create default config if missing
void ensure_default_config(const std::string& path) {
    std::ifstream f(path);
    if (f.is_open()) { f.close(); return; }
    std::ofstream out(path);
    out << "[conf_glob]\n";
    out << "broker=127.0.0.1\n";
    out << "broker_port=1883\n";
    out << "client_id=eqmx_default_client\n";
    out << "topic_prefix=device\n";
    out << "web_port=18084\n\n";
    out << "[sender]\n";
    out << "username=testsender\n";
    out << "login=sender12\n\n";
    out << "[receiver]\n";
    out << "username=testreceiver\n";
    out << "login=testreceiver12\n";
    out.close();
}

// -----------------------------
// TCP Receiver (accept & parse)
// -----------------------------
void handle_client_socket(socket_t client_sock, std::string peer) {
    {
        std::lock_guard<std::mutex> lk(clients_mtx);
        connected_clients.push_back(peer);
    }
    append_log("[RECV] Connected: " + peer);

    char buf[4096];
    std::string buffer;
    while (running) {
        size_t r = recv(client_sock, buf, sizeof(buf) - 1, 0);
        if (r <= 0) break;
        buf[r] = 0;
        buffer.append(buf, buf + r);

        size_t pos;
        while ((pos = buffer.find('\n')) != std::string::npos) {
            std::string line = trim(buffer.substr(0, pos));
            buffer.erase(0, pos + 1);
            if (line.empty()) continue;
            append_log("[RECV] " + line);

            // parse tokens like IDCodeAppariel=... IDClient=... arg=... IDPARTITION=...
            std::istringstream iss(line);
            std::string tok;
            std::map<std::string, std::string> fields;
            while (iss >> tok) {
                auto p = tok.find('=');
                if (p != std::string::npos) {
                    std::string k = tok.substr(0, p);
                    std::string v = tok.substr(p + 1);
                    fields[k] = v;
                }
            }

            // optional: run command immediately here
            if (fields.count("arg")) {
                int argval = std::atoi(fields["arg"].c_str());
                append_log("[RECV] executing arg -> " + std::to_string(argval));
                // run command in a separate thread to avoid blocking the receiver socket loop
                std::thread([argval]() { comandeprocess(argval); }).detach();
            }
        }
    }

    close_socket(client_sock);
    {
        std::lock_guard<std::mutex> lk(clients_mtx);
        auto it = std::find(connected_clients.begin(), connected_clients.end(), peer);
        if (it != connected_clients.end()) connected_clients.erase(it);
    }
    append_log("[RECV] Disconnected: " + peer);
}

void tcp_receiver_thread(int port) {
#if defined(_WIN32)
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
    socket_t listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == INVALID_SOCKET) {
        append_log("[RECV] socket() failed");
        return;
    }
    int opt = 1;
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
    sockaddr_in serv{}; serv.sin_family = AF_INET; serv.sin_addr.s_addr = INADDR_ANY; serv.sin_port = htons(port);
    if (bind(listen_sock, (sockaddr*)&serv, sizeof(serv)) < 0) {
        append_log("[RECV] bind() failed on port " + std::to_string(port));
        close_socket(listen_sock);
        return;
    }
    listen(listen_sock, 10);
    append_log("[RECV] Listening on port " + std::to_string(port));
    while (running) {
        sockaddr_in client; socklen_t len = sizeof(client);
        socket_t csock = accept(listen_sock, (sockaddr*)&client, &len);
        if (csock < 0) continue;
        char peerbuf[64] = { 0 };
        inet_ntop(AF_INET, &client.sin_addr, peerbuf, sizeof(peerbuf));
        std::string peer = std::string(peerbuf) + ":" + std::to_string(ntohs(client.sin_port));
        std::thread(handle_client_socket, csock, peer).detach();
    }
    close_socket(listen_sock);
#if defined(_WIN32)
    WSACleanup();
#endif
    append_log("[RECV] Receiver thread stopped");
}

// -----------------------------
// TCP Sender thread (connects to broker and sends queued messages)
// -----------------------------
void tcp_sender_thread(const std::string& host, int port) {
#if defined(_WIN32)
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
    while (running) {
        socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock == INVALID_SOCKET) {
            append_log("[SENDER] socket() failed");
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }
        sockaddr_in serv{}; serv.sin_family = AF_INET; serv.sin_port = htons(port);
        if (inet_pton(AF_INET, host.c_str(), &serv.sin_addr) <= 0) {
            append_log("[SENDER] inet_pton failed for host " + host);
            close_socket(sock);
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }
        if (connect(sock, (sockaddr*)&serv, sizeof(serv)) < 0) {
            append_log("[SENDER] connect failed to " + host + ":" + std::to_string(port) + " â€” waiting...");
            close_socket(sock);
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }
        append_log("[SENDER] Connected to broker " + host + ":" + std::to_string(port));
        while (running) {
            std::unique_lock<std::mutex> lk(qmtx);
            qcv.wait_for(lk, std::chrono::milliseconds(300), [] { return !senderQueue.empty() || !running; });
            if (!running) break;
            if (senderQueue.empty()) continue;
            std::string msg = senderQueue.front(); senderQueue.pop();
            lk.unlock();
            // append newline
            msg.push_back('\n');
            size_t sent = send(sock, msg.c_str(), (int)msg.size(), 0);
            if (sent <= 0) {
                append_log("[SENDER] send failed, will reconnect");
                break;
            }
            append_log("[SENDER] Sent: " + msg);
            // optional: inspect arg and run process locally
            auto tokens = split_tokens(msg, ' ');
            for (auto& t : tokens) {
                if (t.rfind("arg=", 0) == 0) {
                    std::string sval = t.substr(4);
                    int v = std::atoi(sval.c_str());
                    append_log("[SENDER] executing local comandeprocess(" + std::to_string(v) + ")");

                    process_run(v);
                    
                    try {
                        int arg_ = v;
                        cmd = new DEV_CMD();

                        sql::Driver* driver = get_driver_instance();
                        std::unique_ptr<sql::Connection> con(driver->connect(HOSTNAME, USER, PASSWD));
                        con->setSchema(DB);

                        std::string sqlQuery = "SELECT ID_DB, input, output, description FROM App_cmd_axpro WHERE code=" + std::to_string(arg_);
                        std::unique_ptr<sql::Statement> stmt(con->createStatement());
                        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));

                        std::string ID_DB;
                        if (res->next()) {
                            ID_DB = res->getString("ID_DB");
                        }

                        if (!ID_DB.empty()) {
                            std::string sqlQuery1 = "SELECT ID_Client, cmd_arg, cmd_code, ID_code_Appareil, date FROM cmd_update_axpro WHERE ID_DB=" + ID_DB;
                            std::unique_ptr<sql::Statement> stmt1(con->createStatement());
                            std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery1));

                            if (res1->next()) {
                                cmd->cmd_code = res1->getInt("cmd_code");
                                cmd->serial = res1->getString("ID_code_Appareil");
                            }

                            std::string updateQuery = "UPDATE cmd_update_axpro SET cmd_status=?, cmd_response=? WHERE ID_DB=?";
                            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(updateQuery));
                            pstmt->setInt(1, 2);
                            pstmt->setString(2, cmd->resp);
                            pstmt->setString(3, ID_DB);
                            pstmt->executeUpdate();

                            std::cout << "Update successful\n";
                        }
                    }
                    catch (sql::SQLException& e) {
                        std::cerr << "[ERR] SQL: " << e.what() << std::endl;
                    }

                                        /*try {
                                            int arg_ = v ;
                                                cmd=new DEV_CMD();
                                                sql::Driver * driver =get_driver_instance();
                                                con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
                                                con->setSchema(DB);
                                                


                            string sqlQuery = "SELECT  ID_DB , input  , output ,description  FROM  App_cmd_axpro  WHERE code=" + to_string(arg_) ;
                            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                            std::unique_ptr<sql::Statement> stmt(con->createStatement());
                            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                            string ID_DB   ;
                            if(res->next()) {
                                ID_DB = res->getString(1);
                                if(!ID_DB.empty()){}
                            string sqlQuery1 = "SELECT ID_Client,cmd_arg,cmd_code,ID_code_Appareil,date FROM `cmd_update_axpro` WHERE ID_DB="+ ID_DB;
                            std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery1));
                            std::unique_ptr<sql::Statement> stmt1(con->createStatement());
                            std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery1));
                            string code_link,arg,code;
                            if (res->next()) {
                            //cmd->login=res->getString(1);
                            cmd->login->code=res->getString(1);
                            cmd->login->role=3;
                            arg=res->getString(2);
                            
                            
                            //
                            cmd->cmd_code=res->getInt(3);
                            cmd->serial=res->getString(4);
                            }
                            //METHODEeqmx(cmd);
                            
                            //printf("out out %s\n",cmd->resp);
                            sqlQuery="UPDATE `cmd_update_axpro` SET cmd_status=?, cmd_response=? WHERE ID_DB=?";
                            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                            pstmt->setInt(1,2);
                            pstmt->setString(2,cmd->resp);
                            pstmt->setInt(3,cmd_id);
                            pstmt->executeUpdate();
                            con->close();

                        }
                        std::cout  <<  "update succesfully" << std::endl;
                            

                    
                }catch (sql::SQLException &e) {
                    cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
                   if (con) con->close();
                }*/
            } 
        }
        close_socket(sock);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
#if defined(_WIN32)
    WSACleanup();
#endif
    append_log("[SENDER] Sender thread stopped");
}
}

// -----------------------------
// Web (Crow) server thread
// -----------------------------
std::string read_file_default(const std::string& path, const std::string& fallback) {
    std::ifstream f(path);
    if (!f.is_open()) return fallback;
    std::ostringstream ss; ss << f.rdbuf(); return ss.str();
}

void web_thread_func(int web_port, crow::SimpleApp &app) {
    
     crow::mustache::set_base("./templates");
    // Serve static sender.html if present; fallback to embedded form
    CROW_ROUTE(app, "/sender")([&]() {
         
        auto page = crow::mustache::load("sendereqmx.html");
        return page.render();
        });

    // Dashboard page - UI + AJAX to fetch logs and status (non-blocking)
    CROW_ROUTE(app, "/dashboard")([&]() {
        std::ostringstream html;
        auto page = crow::mustache::load("dasheqmx.html");
        crow::mustache::context ctx;
        ctx["broker"] = conf.broker;
        return page.render(ctx);
        });


    CROW_ROUTE(app, "/approle") ([] {

        auto page = crow::mustache::load("appfinal.html");
        crow::mustache::context ctx;
        ctx["userame"] = "ayoub smayen";
        ctx["lastname"] = "smayen";
        ctx["role"] = "dev";
        ctx["countlinked"] = 10; 
        ctx["count"] = 4;
        ctx["serial"] = "app";
        ctx["client"] = "ax pro ";
        return page.render(ctx);
        });


    // API: send message (from web UI) -> validate -> enqueue
    CROW_ROUTE(app, "/api/send").methods("POST"_method)([&](const crow::request& req) {
        auto j = crow::json::load(req.body);
        if (!j) return crow::response(400, "invalid json");
        std::string idcode = j.has("IDCodeAppariel") ? j["IDCodeAppariel"].s() : std::string("");
        std::string idclient = j.has("IDClient") ? j["IDClient"].s() : std::string("");
        std::string arg = j.has("arg") ? j["arg"].s() : std::string("");
        std::string part = j.has("IDPARTITION") ? j["IDPARTITION"].s() : std::string("");

        if (idcode.empty() || idclient.empty() || arg.empty() || part.empty()) {
            return crow::response(400, "missing fields");
        }
        // basic numeric checks for numeric fields
        for (char c : idclient) if (!isdigit((unsigned char)c)) return crow::response(400, "IDClient must be numeric");
        for (char c : arg) if (!isdigit((unsigned char)c)) return crow::response(400, "arg must be numeric");
        for (char c : part) if (!isdigit((unsigned char)c)) return crow::response(400, "IDPARTITION must be numeric");

        std::ostringstream msg;
        msg << "IDCodeAppariel=" << idcode << " "
            << "IDClient=" << idclient << " "
            << "arg=" << arg << " "
            << "IDPARTITION=" << part;

        {
            std::lock_guard<std::mutex> lk(qmtx);
            senderQueue.push(msg.str());
        }
        qcv.notify_one();
        append_log("[WEB] queued: " + msg.str());
        return crow::response(200, "queued");
        });

    // API: return logs text
    CROW_ROUTE(app, "/api/logs")([]() {
        std::lock_guard<std::mutex> lk(logmtx);
        std::ostringstream os;
        for (auto& l : logBuffer) os << l << "\n";
        return crow::response(os.str());
        });

    // API: clear logs (in-memory only)
    CROW_ROUTE(app, "/api/clearlogs").methods("POST"_method)([]() {
        std::lock_guard<std::mutex> lk(logmtx);
        logBuffer.clear();
        std::ofstream out(LOG_FILE, std::ios::trunc);
        out.close();
        return crow::response(200, "ok");
        });

    // Sender page
    CROW_ROUTE(app, "/senderapp")([] {
            auto page = crow::mustache::load("sender.html");
return page.render();
                 });

    // Receiver dashboard
    CROW_ROUTE(app, "/receiver")([] {
        std::ifstream f("recv.html");
        std::ostringstream ss; ss << f.rdbuf();
        auto page = crow::mustache::load("recvdash.html");
        return page.render();
        });

    // API: status (connected clients)
    CROW_ROUTE(app, "/api/status")([]() {
        crow::json::wvalue w;
        std::lock_guard<std::mutex> lk(clients_mtx);
        w["clients"] = (int)connected_clients.size();
        crow::json::wvalue arr = crow::json::wvalue::list();
        for (size_t i = 0; i < connected_clients.size(); ++i) arr[i] = connected_clients[i];
        w["list"] = std::move(arr);
        return crow::response{ w };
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
        }
        return crow::response{ w };
            });

    // root
    CROW_ROUTE(app, "/")([]() { return "<html><body><a href='/dashboard'>Open Dashboard</a></body></html>"; });

    app.port(web_port).multithreaded().run();
}

// -----------------------------
// MAIN
// -----------------------------
int maineqmx(crow::SimpleApp &app) {
    const std::string cfgfile = "config.ini"; // or CONF.txt
    ensure_default_config(cfgfile);
    if (!read_config_ini(cfgfile)) {
        append_log("[MAIN] Could not read config file, using defaults");
    }
    else {
        append_log("[MAIN] Config loaded from " + cfgfile);
    }
    append_log("[MAIN] Broker: " + conf.broker + ":" + std::to_string(conf.broker_port) + " Web port: " + std::to_string(conf.web_port));

    // start receiver thread
    std::thread recv_thr(tcp_receiver_thread, conf.broker_port);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    // start sender thread
    std::thread sender_thr(tcp_sender_thread, conf.broker, conf.broker_port);
    // start web
    std::thread web_thr(web_thread_func, conf.web_port,std::ref(app));

    std::cout << "Server running. Open http://127.0.0.1:" << conf.web_port << "/dashboard\n";
    std::cout << "Press Enter to stop...\n";
    std::cin.get();

    // shutdown
    running = false;
    qcv.notify_all();

    if (recv_thr.joinable()) recv_thr.join();
    if (sender_thr.joinable()) sender_thr.join();
    // Crow's run() blocks; best-effort: detach web thread so process can exit
    if (web_thr.joinable()) web_thr.detach();

    append_log("[MAIN] Shutdown complete");
    return 0;
}
