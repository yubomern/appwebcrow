


#include <crow.h>
#include <fstream>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <unordered_map>
#include <random>
#include <thread>
#include <cctype>

#include <string>

bool ends_with(const std::string &value, const std::string &ending) {
    if (ending.size() > value.size()) return false;
    return std::equal(ending.rbegin(), ending.rend(), value.rbegin());
}

// Simple URL decode function
std::string url_decode(const std::string &src) {
    std::string ret;
    char ch;
    int i, ii;
    for (i = 0; i < (int)src.length(); i++) {
        if (int(src[i]) == 37) {
            sscanf(src.substr(i + 1, 2).c_str(), "%x", &ii);
            ch = static_cast<char>(ii);
            ret += ch;
            i = i + 2;
        } else {
            ret += src[i];
        }
    }
    return ret;
}




std::string get_mime_type(const std::string& path) {
    if (ends_with(path,".html")) return "text/html";
    if (ends_with(path,".css")) return "text/css";
    if (ends_with(path,".js")) return "application/javascript";
    if (ends_with(path,".png")) return "image/png";
    if (ends_with(path,".jpg") || ends_with(path,".jpeg")) return "image/jpeg";
    if (ends_with(path,".ico")) return "image/x-icon";
    return "text/plain";
}









// ---- Simple Singleton to read config (username/password/frontal_number/runner_port)
class AuthConfig {
public:
    static AuthConfig& instance() {
        static AuthConfig cfg;
        return cfg;
    }

    bool load(const std::string& path) {
        std::ifstream in(path);
        if(!in) return false;
        std::string line;
        while(std::getline(in, line)){
            // skip comments and empty
            if(line.empty() || line[0]=='#') continue;
            auto pos = line.find('=');
            if(pos==std::string::npos) continue;
            std::string k = line.substr(0,pos);
            std::string v = line.substr(pos+1);
            trim(k); trim(v);
            if(k=="username") username = v;
            else if(k=="password") password = v;
            else if(k=="frontal_number") frontal_number = std::stoi(v);
            else if(k=="runner_port") runner_port = std::stoi(v);
        }
        return true;
    }

    std::string username = "admin";
    std::string password = "admin";
    int frontal_number = 1;
    int runner_port = 18080;

private:
    AuthConfig() = default;
    void trim(std::string &s){
        auto is_space = [](int c){ return std::isspace(c); };
        while(!s.empty() && is_space(s.front())) s.erase(s.begin());
        while(!s.empty() && is_space(s.back())) s.pop_back();
    }
};

// ---- Simple Session manager (in-memory) -- thread-safe
class SessionManager {
public:
    static SessionManager& instance(){ static SessionManager m; return m; }

    std::string create_session(const std::string& user){
        std::lock_guard<std::mutex> lk(mutex_);
        std::string token = random_token();
        sessions_[token] = user;
        return token;
    }

    bool valid(const std::string& token){
        std::lock_guard<std::mutex> lk(mutex_);
        return sessions_.count(token)>0;
    }

    void destroy(const std::string& token){
        std::lock_guard<std::mutex> lk(mutex_);
        sessions_.erase(token);
    }

private:
    SessionManager() = default;
    std::string random_token(){
        static std::mt19937_64 rng((unsigned)std::random_device{}());
        std::uniform_int_distribution<unsigned long long> dist;
        unsigned long long r = dist(rng);
        std::ostringstream ss; ss << std::hex << r;
        return ss.str();
    }

    std::mutex mutex_;
    std::unordered_map<std::string,std::string> sessions_;
};

int main(int argc, char** argv){
    // Load config
    auto& cfg = AuthConfig::instance();
    if(!cfg.load("config.txt")){
        std::cerr << "Warning: config.txt not found or could not be read — using defaults" << std::endl;
    }

    crow::SimpleApp app;

    // Serve root -> redirect to static/index.html
    CROW_ROUTE(app, "/")([]{
        crow::response r; r.code = 302; r.add_header("Location","/static/login.html"); return r;
    });

    // Serve static files under /static/<path>
    CROW_ROUTE(app, "/static/<path>")([](const crow::request&, crow::response& res, std::string path){
        std::string full = std::string("./static/") + path;
        std::ifstream in(full, std::ios::binary);
        if(!in) { res.code = 404; res.end(); return; }
        std::ostringstream ss; ss << in.rdbuf();
        res.set_header("Content-Type", get_mime_type(full));
        res.write(ss.str());
        res.end();
    });

    // Config endpoint used by frontend to learn frontal_number and port
    CROW_ROUTE(app, "/config")([&cfg](){
        crow::json::wvalue j;
        j["frontal_number"] = cfg.frontal_number;
        j["runner_port"] = cfg.runner_port;
        j["username_hint"] = cfg.username; // convenience for demo only (DO NOT DO IN PROD)
        return crow::response{j};
    });

    // Login POST: expects application/x-www-form-urlencoded or JSON {username,password}
    CROW_ROUTE(app, "/login").methods("POST"_method)([](const crow::request& req){
        std::string user, pass;
        // Try form-encoded
        if(req.get_header_value("Content-Type").find("application/json")!=std::string::npos){
            auto body = crow::json::load(req.body);
            if(body) { user = body["username"].s(); pass = body["password"].s(); }
        } else {
            // parse a=b&c=d
            auto parse_kv = [&](const std::string& body){
                std::istringstream ss(body);
                std::string token;
                while(std::getline(ss, token, '&')){
                    auto pos = token.find('=');
                    if(pos==std::string::npos) continue;
                    std::string k = token.substr(0,pos);
                    std::string v = token.substr(pos+1);
                    if(k=="username") user = url_decode(v);
                    else if(k=="password") pass = url_decode(v);
                }
            };
            parse_kv(req.body);
        }

        auto& cfg = AuthConfig::instance();
        if(user==cfg.username && pass==cfg.password){
            // success — create session token and set cookie
            std::string token = SessionManager::instance().create_session(user);
            crow::response r;
            r.code = 302;
            r.add_header("Set-Cookie", std::string("session=")+token+"; HttpOnly; Path=/");
            r.add_header("Location", "/secure");
            return r;
        }
        crow::response r(401);
        r.body = "Invalid credentials";
        return r;
    });

    // Secure page — serves static/secure.html but checks session
    CROW_ROUTE(app, "/secure")([](const crow::request& req){
        // read cookie
        std::string cookie = req.get_header_value("Cookie");
        std::string token;
        auto find_token = cookie.find("session=");
        if(find_token!=std::string::npos){
            auto start = find_token + std::string("session=").size();
            auto end = cookie.find(';', start);
            token = cookie.substr(start, (end==std::string::npos? std::string::npos : end-start));
        }
        if(!token.empty() && SessionManager::instance().valid(token)){
            // serve secure.html from disk
            std::ifstream in("./static/secure.html", std::ios::binary);
            if(!in) return crow::response(500);
            std::ostringstream ss; ss << in.rdbuf();
            crow::response r;
            r.set_header("Content-Type","text/html");
            r.write(ss.str());
            return r;
        }
        crow::response r; r.code = 302; r.add_header("Location","/static/login.html"); return r;
    });

    // Logout
    CROW_ROUTE(app, "/logout")([](const crow::request& req){
        std::string cookie = req.get_header_value("Cookie");
        std::string token;
        auto find_token = cookie.find("session=");
        if(find_token!=std::string::npos){
            auto start = find_token + std::string("session=").size();
            auto end = cookie.find(';', start);
            token = cookie.substr(start, (end==std::string::npos? std::string::npos : end-start));
        }
        if(!token.empty()) SessionManager::instance().destroy(token);
        crow::response r; r.code = 302; r.add_header("Set-Cookie","session=; Max-Age=0; Path=/"); r.add_header("Location","/static/login.html"); return r;
    });

    // Start server on runner_port
    int port = AuthConfig::instance().runner_port;
    std::cout << "Starting crow server on port " << port << " (runner)" << std::endl;
    app.port(port).multithreaded().run();
    return 0;
}