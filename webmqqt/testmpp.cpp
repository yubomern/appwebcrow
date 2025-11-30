// ======
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <queue>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <atomic>
#include <chrono>
#include <algorithm>
#include <cstring>
#include <csignal>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

// ============================================================================
// Shared structures
// ============================================================================
struct Message {
    string topic;
    string payload;
};

template <typename T>
class SafeQueue {
    queue<T> q;
    mutex m;
    condition_variable cv;
public:
    void push(const T &v) {
        {
            lock_guard<mutex> lk(m);
            q.push(v);
        }
        cv.notify_one();
    }
    T pop() {
        unique_lock<mutex> lk(m);
        cv.wait(lk, [&]{return !q.empty();});
        T v = q.front();
        q.pop();
        return v;
    }
};

// ============================================================================
// Config loader
// ============================================================================
struct Config {
    string sender_user;
    string sender_login;
    string receiver_user;
    string receiver_login;
    string host = "127.0.0.1";
    int port = 1886;
} conf;

bool load_conf(const string &fname) {
    ifstream f(fname);
    if(!f.is_open()) return false;
    string line, section;
    while(getline(f,line)) {
        if(line.empty()) continue;
        if(line[0]=='#') continue;
        if(line.front()=='[' && line.back()==']') {
            section=line.substr(1,line.size()-2);
            continue;
        }
        auto pos=line.find('=');
        if(pos==string::npos) continue;
        string k=line.substr(0,pos);
        string v=line.substr(pos+1);
        auto trim=[](string&s){
            s.erase(remove_if(s.begin(),s.end(),::isspace),s.end());
        };
        trim(k); trim(v);
        if(section=="#sender"){
            if(k=="username") conf.sender_user=v;
            else if(k=="login") conf.sender_login=v;
        } else if(section=="#reciver"){
            if(k=="username") conf.receiver_user=v;
            else if(k=="login") conf.receiver_login=v;
        } else if(section=="#conf_glob"){
            if(k=="host") conf.host=v;
            else if(k=="port") conf.port=stoi(v);
        }
    }
    return true;
}

// ============================================================================
// Logging helpers
// ============================================================================
mutex log_m;
void log_line(const string &msg) {
    lock_guard<mutex> lk(log_m);
    cout << msg << endl;
}

// ============================================================================
// Client session
// ============================================================================
struct ClientSession {
    int sock;
    string name;
    SafeQueue<string> out_q;
    atomic<bool> running{true};
    thread th_in, th_out;

    ClientSession(int s): sock(s) {}

    void start() {
        th_in = thread(&ClientSession::reader,this);
        th_out = thread(&ClientSession::writer,this);
    }

    void stop() {
        running=false;
        shutdown(sock,SHUT_RDWR);
        close(sock);
        if(th_in.joinable()) th_in.join();
        if(th_out.joinable()) th_out.join();
    }

    void enqueue_outgoing(const string &msg){ out_q.push(msg); }

    void reader() {
        char buf[512];
        while(running) {
            ssize_t n=recv(sock,buf,sizeof(buf)-1,0);
            if(n<=0) break;
            buf[n]='\0';
            string s(buf);
            log_line("[RECV "+name+"] "+s);
        }
    }

    void writer() {
        while(running) {
            string msg = out_q.pop();
            send(sock,msg.c_str(),msg.size(),0);
        }
    }
};

// ============================================================================
// Broker (handles subscriptions and dispatch)
// ============================================================================
class Broker {
    mutex m;
    unordered_map<string,vector<shared_ptr<ClientSession>>> subs;
public:
    void subscribe(const string& topic, shared_ptr<ClientSession> cli) {
        lock_guard<mutex> lk(m);
        subs[topic].push_back(cli);
    }

    void publish(const string& topic,const string& payload) {
        lock_guard<mutex> lk(m);
        auto it=subs.find(topic);
        if(it==subs.end()) return;
        for(auto &c:it->second){
            if(c && c->running)
                c->enqueue_outgoing("NOTIF "+topic+":"+payload+"\n");
        }
    }
};

Broker broker;
atomic<bool> running(true);

// ============================================================================
// Server thread
// ============================================================================
void server_thread() {
    int server_fd=socket(AF_INET,SOCK_STREAM,0);
    if(server_fd<0){perror("socket");return;}
    int opt=1;
    setsockopt(server_fd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(conf.port);
    addr.sin_addr.s_addr=INADDR_ANY;

    if(bind(server_fd,(sockaddr*)&addr,sizeof(addr))<0){
        perror("bind");return;
    }
    listen(server_fd,5);
    log_line("[SERVER] Listening on port "+to_string(conf.port));

    while(running){
        sockaddr_in caddr{};
        socklen_t clen=sizeof(caddr);
        int csock=accept(server_fd,(sockaddr*)&caddr,&clen);
        if(csock<0) continue;
        auto cli = make_shared<ClientSession>(csock);
        cli->name = inet_ntoa(caddr.sin_addr);
        cli->start();
        broker.subscribe("default",cli);
        log_line("[SERVER] New client "+cli->name);
    }
    close(server_fd);
}

// ============================================================================
// Sender thread (simulate publisher)
// ============================================================================
void sender_thread() {
    this_thread::sleep_for(1s);
    int s=socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in addr{};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(conf.port);
    inet_pton(AF_INET,conf.host.c_str(),&addr.sin_addr);
    if(connect(s,(sockaddr*)&addr,sizeof(addr))<0){
        perror("connect sender");return;
    }
    log_line("[SENDER] Connected to broker");
    int i=0;
    while(running){
        string msg="msg_"+to_string(i++);
        string full="PUB default "+msg+"\n";
        send(s,full.c_str(),full.size(),0);
        broker.publish("default",msg);
        this_thread::sleep_for(2s);
    }
    close(s);
}

// ============================================================================
// popen thread (launch external app)
// ============================================================================
void popen_thread() {
    log_line("[POPEN] Launching ./app ...");
    FILE* pipe=popen("./app","r");
    if(!pipe){ log_line("[POPEN] Failed"); return; }
    char buf[256];
    while(running && fgets(buf,sizeof(buf),pipe)){
        log_line(string("[APP] ")+buf);
    }
    pclose(pipe);
    log_line("[POPEN] ./app ended");
}

// ============================================================================
// Signal handler
// ============================================================================
void sigint_handler(int){ running=false; }

// ============================================================================
// MAIN
// ============================================================================
int main() {
    signal(SIGINT,sigint_handler);
    if(!load_conf("conf.txt")){
        cerr<<"conf.txt missing\n";
        return 1;
    }

    log_line("[CONF] Host:"+conf.host+" Port:"+to_string(conf.port));
    log_line("[CONF] Sender:"+conf.sender_user+" Receiver:"+conf.receiver_user);

    thread srv(server_thread);
    thread snd(sender_thread);
    thread pop(popen_thread);

    log_line("[MAIN] Press Enter to stop...");
    cin.get();
    running=false;

    if(srv.joinable()) srv.join();
    if(snd.joinable()) snd.join();
    if(pop.joinable()) pop.join();

    log_line("[MAIN] Shutdown complete");
    return 0;
}
