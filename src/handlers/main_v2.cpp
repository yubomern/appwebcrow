#include <iostream>
#include <thread>
#include <future>
#include <chrono>
#include <csignal>
#include <mutex>
#include <queue>
#include <vector>
#include <fstream>
#include <sstream>
#include <atomic>
#include <cstring>

#include "../include/handlers/session.h"
#include "../include/handlers/device_handler.h"
#include "../include/handlers/system_handler.h"
#include "../include/handlers/gui_user_handler.h"
#include "../include/handlers/module_handler.h"
#include "../include/handlers/network_handler.h"
#include "../include/handlers/zone_handler.h"
#include "../include/handlers/user_handler.h"
#include "../include/handlers/partition_handler.h"
#include "../include/handlers/facture_handler.h"
#include "../include/handlers/DBtables_handler.h"

#include "../include/models/cms.h"
#include "../include/models/cmd.h"
#include "../include/models/ams.h"
#include "../include/models/ss.h"

#include "crow/middlewares/cors.h"
#include "appwebv1.h"
#include "commandes.h"

using namespace std;

LONG lListen = -1;
extern LONG lLoginID;
extern LONG lListenHandle;
Device *head = nullptr;

int PortAMS, ProxyAMS, PortCMS, ProxyCMS;
const char* HostIP;
const char* ProxyIP;






// Signal handler
void signal_handler(int signal) {
    Device *ptr = head;
    while (head) {
        ptr = ptr->next;
    }
}

// -------------------- Web Thread --------------------
void web_thread_func_eqmx(int web_port, char* argv[]) {
    CustomLogger logger;
    crow::logger::setHandler(&logger);
    using Session = crow::SessionMiddleware<crow::InMemoryStore>;
    crow::App<crow::CookieParser, Session, crow::CORSHandler> app{
        Session{
            crow::CookieParser::Cookie("session").max_age(24*60*60).path("/").httponly(),
            32,
            crow::InMemoryStore{}
        }
    };

    auto& cors = app.get_middleware<crow::CORSHandler>();
    cors.global().headers("Access-Control-Expose-Headers", "Set-Cookie")
               .methods("POST"_method,"GET"_method)
               .origin("*");

    DEVICE_HANDLER device_handler; device_handler.DEVICE_ROUTES_HANDLER(app);
    SYSTEM_HANDLER system_handler; system_handler.SYSTEM_ROUTES_HANDLER(app);
    GUI_USER_HANDLER gui_user_handler; gui_user_handler.GUI_USER_ROUTES_HANDLER(app);
    MODULE_HANDLER module_handler; module_handler.MODULE_ROUTES_HANDLER(app);
    NETWORK_HANDLER network_handler; network_handler.NETWORK_ROUTES_HANDLER(app);
    PARTITION_HANDLER partition_handler; partition_handler.PARTITION_ROUTES_HANDLER(app);
    ZONE_HANDLER zone_handler; zone_handler.ZONE_ROUTES_HANDLER(app);
    USER_HANDLER user_handler; user_handler.USER_ROUTES_HANDLER(app);
    FACTURE_HANDLER facture_handler; facture_handler.FACTURE_ROUTES_HANDLER(app);
    DBtables_HANDLER dbtables_handler; dbtables_handler.DBtables_ROUTES_HANDLER(app);

    // -------------------- Publish endpoint --------------------
    CROW_ROUTE(app, "/publish").methods("POST"_method)([](const crow::request& req){
        auto j = crow::json::load(req.body);
        if (!j || !j.has("topic") || !j.has("payload")) return crow::response(400,"need topic & payload");
        if (!g_mqtt || !g_mqtt->running) return crow::response(500,"mqtt not connected");
        bool ok = g_mqtt->publish(j["topic"].s(), j["payload"].s());
        return crow::response(ok?200:500);
    });

    // -------------------- Send message API --------------------
    CROW_ROUTE(app,"/api/send").methods("POST"_method)([](const crow::request& req){
        auto j = crow::json::load(req.body);
        if (!j) return crow::response(400,"invalid json");
        std::string idcode = j.has("IDCodeAppariel") ? j["IDCodeAppariel"].s() : std::string("");
        std::string idclient = j.has("IDClient") ? j["IDClient"].s() : std::string("");
        std::string arg = j.has("arg") ? j["arg"].s() : std::string("");
        std::string part = j.has("IDPARTITION") ? j["IDPARTITION"].s() : std::string("");

        if (idcode.empty() || idclient.empty() || arg.empty() || part.empty())
            return crow::response(400,"missing fields");

        std::ostringstream msg;
        msg << "IDCodeAppariel=" << idcode << " IDClient=" << idclient
            << " arg=" << arg << " IDPARTITION=" << part;

        {
            std::lock_guard<std::mutex> lk(qmtx);
            senderQueue.push(msg.str());
            messagesweb.push_back(msg.str());
        }
        qcv.notify_one();

        insert_cmd(idcode,idclient,std::atoi(arg.c_str()),arg);

        return crow::response(200,"queued");
    });

    // -------------------- EQMX API --------------------
    CROW_ROUTE(app,"/api/eqmx")([&](){
        crow::json::wvalue res;
        std::lock_guard<std::mutex> lk(db_mtx);
        std::vector<crow::json::wvalue> cmds;
        for(auto& r:last10){
            crow::json::wvalue c;
            c["ID_DB"] = r["ID_DB"];
            c["date"] = r["date"];
            c["ID_code_Appareil"] = r["ID_code_Appareil"];
            c["ID_Client"] = r["ID_Client"];
            c["cmd_code"] = r["cmd_code"];
            c["cmd_arg"] = r["cmd_arg"];
            cmds.push_back(c);
        }
        res["msg"] = std::move(cmds);
        return res;
    });

    // -------------------- Last messages --------------------
    CROW_ROUTE(app,"/messages")([](){
        crow::json::wvalue out;
        std::lock_guard<std::mutex> lock(msg_mutex_v);
        out = crow::json::wvalue::list();
        int idx=0;
        for(auto& m:messagesweb){
            out[idx++] = m;
            if(idx>=200) break;
        }
        return out;
    });

    app.port(web_port).multithreaded().run();
}

// -------------------- Main --------------------
int main(int argc, char* argv[]) {
    if(argc<8){ std::cerr<<"Not matching arguments\n"; return EXIT_FAILURE; }

    PortCMS = atoi(argv[1]); ProxyCMS = atoi(argv[2]);
    PortAMS = atoi(argv[3]); ProxyAMS = atoi(argv[4]);
    HostIP = argv[5]; ProxyIP = argv[7];

    if(NET_EALARM_Init()) printf("Initialize AMS\n"); else printf("Error AMS\n");
    AMS_LOCAL_CFG();

    NET_EHOME_ALARM_LISTEN_PARAM struAMSListenPara = {0};
    memcpy(struAMSListenPara.struAddress.szIP,HostIP,strlen(HostIP)+1);
    struAMSListenPara.struAddress.wPort = PortAMS;
    struAMSListenPara.fnMsgCb = AlarmMSGCallBack;

    LONG lHandle = NET_EALARM_StartListen(&struAMSListenPara);
    printf("lHandle=%ld\n",lHandle);

    if(NET_ECMS_Init()) printf("Initialize CMS\n"); else printf("Error CMS\n");
    NET_ECMS_SetLogToFile(1,(char*)"./SDKLogs",FALSE);

    NET_EHOME_CMS_LISTEN_PARAM structCMSListenPara = {0};
    memcpy(structCMSListenPara.struAddress.szIP,"0.0.0.0",sizeof("0.0.0.0"));
    structCMSListenPara.struAddress.wPort = PortCMS;
    DEV_INIT_REG_INFO dev;
    structCMSListenPara.pUserData = &dev;
    structCMSListenPara.fnCB = DEVICE_REGISTER;
    CMS_LOCAL_CFG();
    lListen = NET_ECMS_StartListen(&structCMSListenPara);

    auto fut1 = std::async(std::launch::async,newDevice);
   
     const std::string cfgfile = "config.ini"; // or CONF.txts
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
     std::this_thread::sleep_for(std::chrono::milliseconds(10));
    std::thread web_thr(web_thread_func_eqmx, conf.web_port, argv);

    std::cout<<"Server running. Press Enter to stop...\n";
    std::cin.get();

    running=false; qcv.notify_all();
    if(recv_thr.joinable()) recv_thr.join();
    if(sender_thr.joinable()) sender_thr.join();
    if(web_thr.joinable()) web_thr.detach();

    append_log("[MAIN] Shutdown complete");
    return 0;
}
