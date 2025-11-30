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
#include"../include/models/cms.h"
#include"../include/models/cmd.h"
#include "../include/models/ams.h"
#include"../include/models/ss.h"
#include "crow/middlewares/cors.h"
#include "app.h"
#include <csignal>
//#include "crow_all.h"
using namespace std;

LONG lListen = -1;
extern LONG lLoginID;
extern LONG lListenHandle;
Device *head = nullptr;
int PortAMS;
int ProxyAMS;
int PortCMS;
int ProxyCMS;
const char* HostIP;
const char* ProxyIP;
void signal_handler(int signal) {
    Device *ptr=head;
    while(head){
        //UPDATE_DEV_OFF(ptr);
        ptr=ptr->next;
    }
}
//

void web_thread_func_eqmx(int web_port, crow::SimpleApp &app,char* argv[]) {
    
   
     CustomLogger logger;
     crow::logger::setHandler(&logger);
     //for https use .secure()
     using Session = crow::SessionMiddleware<crow::InMemoryStore>;
     crow::App<crow::CookieParser, Session,crow::CORSHandler> app{Session{
     crow::CookieParser::Cookie("session").max_age(24 * 60 * 60).path("/").httponly(),32,
     // init the store
     crow::InMemoryStore{}}};
     CustomSession session1;
 
     // enables all log
     //app.loglevel(crow::LogLevel::INFO);
     //define your endpoint at the root directory
     /*CROW_ROUTE(app, "/")([](){
          auto page = crow::mustache::load_text("login.html");
          return page;
     });*/
     // Customize CORS
     //origin * //any
     auto& cors = app.get_middleware<crow::CORSHandler>();
     cors.global()
     .headers("Access-Control-Expose-Headers", "Set-Cookie")
     .methods("POST"_method, "GET"_method)
     .origin("*");
     CROW_ROUTE(app, "/401")([](){
          crow::mustache::context context;
          context["path"]="";
          auto page = crow::mustache::load("401.html");
          return page.render(context);
     });
      CROW_ROUTE(app, "/sendermq")([&]() {
         
        auto page = crow::mustache::load("sendereqmx.html");
        return page.render();
        });
          // Serve static sender.html if present; fallback to embedded form
     CROW_ROUTE(app, "/sender")([&]() {
      crow::mustache::context ctx;
      ctx["username"] = "ax eqmx";
      ctx["lastname"] = "eqmx test";
      ctx["role"] = "admin";
      auto page = crow::mustache::load("appsender.html");
      return page.render(ctx);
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
    CROW_ROUTE(app, "/test")([]() { return "<html><body><a href='/dashboard'>Open Dashboard</a></body></html>"; });

     DEVICE_HANDLER device_handler;
     device_handler.DEVICE_ROUTES_HANDLER(app);
     SYSTEM_HANDLER system_handler;
     system_handler.SYSTEM_ROUTES_HANDLER(app);
     GUI_USER_HANDLER gui_user_handler;
     gui_user_handler.GUI_USER_ROUTES_HANDLER(app);
     MODULE_HANDLER module_handler;
     module_handler.MODULE_ROUTES_HANDLER(app);
     NETWORK_HANDLER network_handler;
     network_handler.NETWORK_ROUTES_HANDLER(app);
     PARTITION_HANDLER partition_handler;
     partition_handler.PARTITION_ROUTES_HANDLER(app);
     ZONE_HANDLER zone_handler;
     zone_handler.ZONE_ROUTES_HANDLER(app);
     USER_HANDLER user_handler;
     user_handler.USER_ROUTES_HANDLER(app);
     FACTURE_HANDLER facture_handler;
     facture_handler.FACTURE_ROUTES_HANDLER(app);
     DBtables_HANDLER DBtables_handler;
     DBtables_handler.DBtables_ROUTES_HANDLER(app);

    app.port(atoi(argv[6])).multithreaded().run();
}

int main(int argc, char* argv[])
{
     if (argc<8) {
          std::cerr << "Not matching arguments" <<"\n";
          return EXIT_FAILURE;
     }
     PortCMS = atoi(argv[1]);
     ProxyCMS = atoi(argv[2]);
     PortAMS = atoi(argv[3]);
     ProxyAMS = atoi(argv[4]);
     HostIP = argv[5];
     ProxyIP=argv[7];
     //printf("cms %d %d ams %d %d host %s\n",PortCMS,ProxyCMS,PortAMS,ProxyAMS,HostIP);
     ///signal handler
     //std::signal(SIGINT, signal_handler);
     //std::signal(SIGTERM, signal_handler);
     ///**** Start Service de gestion des alarmes (AMS) ****/////////
     ////Inistialise AMS
     if (NET_EALARM_Init())
          printf("Initialise AMS\n");
     else
          printf("Error Initialise AMS\n");
     // AMS Logs
     //Log type: 0-enable log function (default), 1-error log, 2-error and debugging log, 3-error,debugging, and information log.
     //if(!NET_EALARM_SetLogToFile(1,(char*)"./SDKLogs",FALSE)) printf("error AMS log %d\n",NET_EALARM_GetLastError());
     AMS_LOCAL_CFG();
     //  Alarm listening parameter
     NET_EHOME_ALARM_LISTEN_PARAM struAMSListenPara = {0};
     size_t ipLength = strlen(HostIP);
     memcpy(struAMSListenPara.struAddress.szIP, HostIP, ipLength+1);
     struAMSListenPara.struAddress.wPort = PortAMS;
     struAMSListenPara.fnMsgCb = AlarmMSGCallBack;
     struAMSListenPara.pUserData = nullptr;
     struAMSListenPara.byProtocolType = 2;
     // start alarm listening service
     LONG lHandle = NET_EALARM_StartListen(&struAMSListenPara);
     printf("lhandel%d\n",lHandle);
     if (lHandle < -1)
     {
          printf("NET_AMS_StartListen failed, error code: %d\n",
                    NET_EALARM_GetLastError());
          NET_EALARM_Fini();
          return 0;
     }
     printf("NET_EALARM_StartListen!\n");
     printf("AMS build version %d\n", NET_EALARM_GetBuildVersion());
     ///**** StartStorage Service (SS) ****/////////
     ////Inistialise SS
     if (NET_ESS_Init())
          printf("Initialise SS\n");
     else
          printf("Error Initialise SS\n");
     // SS Logs

     if(!NET_ESS_SetLogToFile(1,(char*)"./SDKLogs",FALSE)) printf("error SS log %d\n",NET_ESS_GetLastError());
     AMS_LOCAL_CFG();
     //  storage listening parameter
     /*NET_EHOME_SS_LISTEN_PARAM struSSListenParam = { 0 };
     memcpy(struSSListenParam.struAddress.szIP, "188.165.236.167", strlen("188.165.236.167"));
     struSSListenParam.struAddress.wPort = 7661;
     memcpy(struSSListenParam.szKMS_UserName, "test", strlen("test"));
     memcpy(struSSListenParam.szKMS_Password, "12345", strlen("12345"));
     memcpy(struSSListenParam.szAccessKey, "test", strlen("test"));
     memcpy(struSSListenParam.szSecretKey, "12345", strlen("12345"));
     struSSListenParam.fnSSMsgCb = SS_Message_Callback;
     struSSListenParam.fnSStorageCb = SS_Storage_Callback;
     struSSListenParam.pUserData = nullptr;
     long m_lSSHandle = NET_ESS_StartListen(&struSSListenParam);
     if (-1 == m_lSSHandle)
     {
     printf("NET_ESS_StartListen Failed, port：%d\n", struSSListenParam.struAddress.wPort);
     }
     else
     {
     printf("NET_ESS_StartListen succ port：%d\n", struSSListenParam.struAddress.wPort);
     }*/
     ////////////////////////////////////////////
     ///*****Start Stream Media Service (SMS)*******//
     // if(NET_ESTREAM_Init()) printf("Initialise SMS\n");
     // else printf("Error Initialise SMS\n");
     //  CMS logs
     // NET_ECMS_SetLogToFile(3,(char*)"../logs",FALSE);

     ///*****Start Service de gestion centrale (CMS)******///
     // Initialise CMS
     if (NET_ECMS_Init())
          printf("Initialise CMS\n");
     else
          printf("Error Initialise CMS\n");
     // CMS logs
     NET_ECMS_SetLogToFile(1, (char *)"./SDKLogs", FALSE);
     // CMS listen Parameters
     NET_EHOME_CMS_LISTEN_PARAM structCMSListenPara = {0};
     memcpy(structCMSListenPara.struAddress.szIP, "0.0.0.0", sizeof("0.0.0.0"));
     structCMSListenPara.struAddress.wPort = PortCMS;
     structCMSListenPara.dwKeepAliveSec = 15;
     structCMSListenPara.dwTimeOutCount = 6;

     DEV_INIT_REG_INFO dev;
     structCMSListenPara.pUserData=&dev;
     structCMSListenPara.fnCB = DEVICE_REGISTER;
     /* local config */
     CMS_LOCAL_CFG();
     // start CMS listen
     lListen = NET_ECMS_StartListen(&structCMSListenPara);
     if (lListen == -1)
     {
          printf("NET_ECMS_StartListen failed, error code: %d\n",
                    NET_ECMS_GetLastError());
          NET_ECMS_Fini();
          return 0;
     }
     printf("NET_ECMS_StartListen!!\n");
     printf("CMS build version %d\n", NET_ECMS_GetBuildVersion());
     ///asyn threads
    // auto fut=std::async(std::launch::async, client);
     auto fut1=std::async(std::launch::async, newDevice);
     /*try {
    

     }catch (const std::exception& e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] threads: " << e.what() << std::endl;
          //fut.wait();
          //fut1.wait();
     }*/
     /********************************************/

     //futapp.get() ;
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
    std::thread web_thr(web_thread_func_eqmx, conf.web_port,std::ref(app),(char **) argv);
    
    std::cout << "Server running. Open http://127.0.0.1:" << std::string( argv[6]) << "/dashboard\n";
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
     

     //app.stop();
}