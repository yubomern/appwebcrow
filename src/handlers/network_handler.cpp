#include "../include/handlers/network_handler.h"
void NETWORK_HANDLER::NETWORK_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/network-settings")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        context["path"]="network-settings";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("network-settings.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/network-interfaces")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            
            string serial = x["serial"].s();
            DEV_NETWORK *net=new DEV_NETWORK();
            int test=GET_NETWORK_INETERFACES(serial,user_session,net);
            if(test==2){
                
                
                std::vector<crow::json::wvalue> myJsonList;
                crow::json::wvalue net1;
                net1["status"] = test;
                int i=0;
                int http=net->protocolHTTP;
                while(net){
                
                net1[i]["type"]=net->type;
                net1[i]["id"]=net->id;
                net1[i]["ip"]=net->ip;
                net1[i]["mask"]=net->mask;
                net1[i]["gate"]=net->gateway;
                net1[i]["dns1"]=net->dns1;
                net1[i]["dns2"]=net->dns2;
                net1[i]["mac"]=net->MAC;
                net1[i]["http"]=http;
                net=net->next;
                i++;
                }
                
                return crow::response{crow::status::OK,net1};
            }
            else if(test==-1) {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK,response};
            }
            
        });
    CROW_ROUTE(app, "/hik-connect")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            
            string serial = x["serial"].s();
            DEV_HIK_CONNECT *hik_p=new DEV_HIK_CONNECT();
            int test=GET_HIK_PARAM(serial,user_session,hik_p);
            //printf("%d %s\n",test,hik_p->hostName);
            if(test==2){
                
                crow::json::wvalue hik;
                hik["status"] = test;
                hik["redirect"]=hik_p->redirect;
                hik["enabled"]=hik_p->enabled;
                hik["status1"]=hik_p->registerStatus;
                hik["type"]=hik_p->addressingFormatType;
                hik["ip"]=hik_p->ipAddress;
                hik["hostname"]=hik_p->hostName;
                hik["code"]=hik_p->code;
                hik["test"]=hik_p->periodicTestEnabled;
    
              
                hik["time"]=hik_p->periodicTestTime;
                hik["net"]=hik_p->netWork;
                
                
                return crow::response{crow::status::OK, hik};
            }
            else if(test==-1) {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK,response};
            }
            
    });
   
    CROW_ROUTE(app, "/sys-arc")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            
            string serial = x["serial"].s();
            DEV_ARC *arc=new DEV_ARC();
            DEV_EHOME *ehome=new DEV_EHOME();
            int test=GET_ARC_PARAM(serial,user_session,arc,ehome);
            if(test==2){
                crow::json::wvalue resp;
                resp["status"] = test;
                int i=0;
                while(arc && ehome){
                    resp["ehome"][i]["id"]=ehome->id;
                    resp["ehome"][i]["registerStatus"]=ehome->registerStatus;
                    resp["ehome"][i]["network"]=ehome->netWork;
                    resp["ehome"][i]["time"]=ehome->periodicTestTime;
                    resp["ehome"][i]["test"]=ehome->periodicTestEnabled;
                    resp["ehome"][i]["key"]=ehome->key;
                    resp["ehome"][i]["dev"]=ehome->devID;
                    resp["ehome"][i]["ip"]=ehome->ipAddress;
                    resp["ehome"][i]["hostname"]=ehome->hostName;
                    resp["ehome"][i]["port"]=ehome->port;
                    resp["ehome"][i]["type"]=ehome->addressingFormatType;
                    resp["arc"][i]["id"]=arc->id;
                    resp["arc"][i]["enabled"]=arc->enabled;
                    resp["arc"][i]["spare"]=arc->spareEnabled;
                    resp["arc"][i]["type"]=arc->addrType;
                    resp["arc"][i]["hostname"]=arc->hostName;
                    resp["arc"][i]["ip"]=arc->ipAddress;
                    resp["arc"][i]["center"]=arc->centerAccount;
                    resp["arc"][i]["protocol"]=arc->protocol;
                    resp["arc"][i]["mode"]=arc->transMode;
                    resp["arc"][i]["timeout"]=arc->timeout;
                    resp["arc"][i]["retry"]=arc->retryTime;
                    resp["arc"][i]["test"]=arc->periodicTestEnabled;
                    resp["arc"][i]["time"]=arc->periodicTestTimeCfg;
                    resp["arc"][i]["company"]=arc->company;
                    resp["arc"][i]["pircamp"]=arc->pircamUploadMode;
                    resp["arc"][i]["gmt"]=arc->timeStampGMTEnabled;
                    //resp["arc"][i]["alarm"]=arc->alarmRecheckEnabled;
                    resp["arc"][i]["port"]=arc->port;
                    i++;
                    ehome=ehome->next;
                    arc=arc->next;
                }
                return crow::response{crow::status::OK,resp};
            }
            else if(test==-1) {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK,response};
            }
            
    });
    CROW_ROUTE(app, "/ftp-server")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            
            string serial = x["serial"].s();
            DEV_FTP *ftp_p=new DEV_FTP();
            int test=GET_FTP_PARAM(serial,user_session,ftp_p);
            //printf("%d %s\n",test,hik_p->hostName);
            if(test==2){
                
                crow::json::wvalue ftp;
                int i=0;
                while(ftp_p){
                    ftp[i]["status"] = test;
                    ftp[i]["enabled"]=ftp_p->enabled;
                    ftp[i]["port"]=ftp_p->portNo;
                    ftp[i]["username"]=ftp_p->userName;
                    ftp[i]["password"]=ftp_p->password;
                    ftp[i]["annoy"]=ftp_p->annoyftp;
                    ftp[i]["toprule"]=ftp_p->topDirNameRule;
                    ftp[i]["top"]=ftp_p->topDirName;
                    ftp[i]["subrule"]=ftp_p->subDirNameRule;
                    ftp[i]["sub"]=ftp_p->subDirName;
                    ftp[i]["protocol"]=ftp_p->uploadProtocolType;
                    ftp[i]["type"]=ftp_p->addressingFormatType;
                    ftp[i]["ip"]=ftp_p->ipAddress;
                    ftp[i]["hostname"]=ftp_p->hostname;
                    ftp[i]["depth"]=ftp_p->pathDepth;
                    ftp_p=ftp_p->next;
                    i++;
                }
                return crow::response{crow::status::OK, ftp};
            }
            else if(test==-1) {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK,response};
            }
            
    });
    CROW_ROUTE(app, "/sip-server")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            
            string serial = x["serial"].s();
            DEV_SIP *sip_p=new DEV_SIP();
            int test=GET_SIP_PARAM(serial,user_session,sip_p);
            //printf("%d %s\n",test,hik_p->hostName);
            if(test==2){
                
                crow::json::wvalue sip;
                sip["status"] = test;
                sip["lport"]=sip_p->localPort;
                sip["register"]=sip_p->registerStatus;
                sip["enabled"]=sip_p->enabled;
                sip["type"]=sip_p->addressingFormatType;
                sip["ip"]=sip_p->registrar;
                sip["hostname"]=sip_p->hostName;
                sip["rport"]=sip_p->registrarPort;
                sip["exp"]=sip_p->expires;
                sip["username"]=sip_p->userName;
                sip["twoway"]=sip_p->twoWay;
                sip["protocol"]=sip_p->protocol;
                sip["siren"]=sip_p->sirenID;
                sip["supp"]=sip_p->supp;
                sip["mode"]=sip_p->mode;
                //sip["password"]=sip_p->password;
                
                    
                return crow::response{crow::status::OK, sip};
            }
            else if(test==-1) {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK,response};
            }
            
    });
    CROW_ROUTE(app, "/update-network")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            DEV_NETWORK net={};
            net.id = x["id"].i();
            string type=x["type"].s();
            strcpy(net.type ,type.c_str());
            string ip=x["ip"].s();
            strcpy(net.ip ,ip.c_str());
            string mask=x["mask"].s();
            strcpy(net.mask ,mask.c_str());
            string gate=x["gate"].s();
            strcpy(net.gateway ,gate.c_str());
            string dns1=x["dns1"].s();
            strcpy(net.dns1 ,dns1.c_str());
            string dns2=x["dns2"].s();
            strcpy(net.dns2 ,dns2.c_str());
            string serial=x["serial"].s();
            char *resp=new char[128];
            int test=UPDATE_NETWORK_INETERFACE(serial,user_session,&net,resp);
          
            printf("test %d\n",test);
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                response["output"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] =string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    }); 
    
    CROW_ROUTE(app, "/update-hik-connect")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            DEV_HIK_CONNECT *param=new DEV_HIK_CONNECT();
            param->enabled=x["enabled"].b();
            param->redirect=x["redirect"].b();
            param->periodicTestEnabled=x["test"].b();
            param->periodicTestTime=x["time"].i();
            param->netWork=x["network"].i();
            string type=x["type"].s();
            strcpy(param->addressingFormatType,type.c_str());
            string code=x["code"].s();
            strcpy(param->code,code.c_str());
            string ip=x["ip"].s();
            if(type=="hostname"){
                strcpy(param->hostName,ip.c_str());
                strcpy(param->ipAddress,"");
            } 
            else if(type=="ipaddress"){
                strcpy(param->ipAddress,ip.c_str());
                strcpy(param->hostName,"");
            } 
            //f
            string serial=x["serial"].s();
            char *resp=new char[128];
            int test=UPDATE_HIK_CONNECT(serial,user_session,param,resp);
    
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                response["output"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] =string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    }); 
    CROW_ROUTE(app, "/update-arc")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            int test=-1;
            string serial=x["serial"].s();
            char *resp=new char[128];
            if(x.has("arc")){
                DEV_ARC *arc=new DEV_ARC();
                arc->id=x["arc"]["id"].i();
                arc->enabled=x["arc"]["enabled"].b();
                arc->spareEnabled=x["arc"]["spare"].b();
                strcpy(arc->addrType,string(x["arc"]["type"].s()).c_str());
                strcpy(arc->ipAddress,string(x["arc"]["ip"].s()).c_str());
                strcpy(arc->hostName,string(x["arc"]["hostname"].s()).c_str());
                arc->port=x["arc"]["port"].i();
                strcpy(arc->centerAccount,string(x["arc"]["center"].s()).c_str());
                strcpy(arc->protocol,string(x["arc"]["protocol"].s()).c_str());
                strcpy(arc->transMode,string(x["arc"]["mode"].s()).c_str());
                arc->timeout=x["arc"]["timeout"].i();
                arc->retryTime=x["arc"]["retry"].i();
                arc->periodicTestEnabled=x["arc"]["test"].b();
                arc->periodicTestTimeCfg=x["arc"]["time"].i();
                strcpy(arc->company,string(x["arc"]["company"].s()).c_str());
                strcpy(arc->pircamUploadMode,string(x["arc"]["pircam"].s()).c_str());
                arc->timeStampGMTEnabled=x["arc"]["gmt"].b();
                //arc->alarmRecheckEnabled=x["arc"]["alarm"].b();
                test=UPDATE_ARC_PARAM(serial,user_session,arc,nullptr,resp);
            }
            else if(x.has("ehome")){
                DEV_EHOME *ehome=new DEV_EHOME();
                ehome->id=x["ehome"]["id"].i();
                ehome->enabled=x["ehome"]["enabled"].b();
                ehome->port=x["ehome"]["port"].i();
                strcpy(ehome->key,string(x["ehome"]["key"].s()).c_str());
                strcpy(ehome->devID,string(x["ehome"]["dev"].s()).c_str());
                strcpy(ehome->addressingFormatType,string(x["ehome"]["type"].s()).c_str());
                strcpy(ehome->hostName,string(x["ehome"]["hostname"].s()).c_str());
                strcpy(ehome->ipAddress,string(x["ehome"]["ip"].s()).c_str());
                ehome->netWork=x["ehome"]["network"].i();
                ehome->periodicTestEnabled=x["ehome"]["test"].b();
                ehome->periodicTestTime=x["ehome"]["time"].i();
                test=UPDATE_ARC_PARAM(serial,user_session,nullptr,ehome,resp);
            }
           
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                response["output"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    }); 
    CROW_ROUTE(app, "/update-ftp")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            DEV_FTP *param=new DEV_FTP();
            param->id=x["ftp"]["id"].i();
            param->enabled=x["ftp"]["enabled"].b();
            param->annoyftp=x["ftp"]["annoy"].b();
            param->portNo=x["ftp"]["port"].i();
            string type=x["ftp"]["type"].s();
            strcpy(param->addressingFormatType,type.c_str());
            
            if(type=="hostname"){
                string hostname=x["ftp"]["hostname"].s();
                strcpy(param->hostname,hostname.c_str());
                strcpy(param->ipAddress,"");
            } 
            else if(type=="ipaddress"){
                string ip=x["ftp"]["ip"].s();
                strcpy(param->ipAddress,ip.c_str());
                strcpy(param->hostname,"");
            } 
            //
            string username=x["ftp"]["username"].s();
            strcpy(param->userName,username.c_str());
            string password=x["ftp"]["password"].s();
            strcpy(param->password,password.c_str());
            string protocol=x["ftp"]["protocol"].s();
            strcpy(param->uploadProtocolType,protocol.c_str());
            string toprule=x["ftp"]["toprule"].s();
            strcpy(param->topDirNameRule,toprule.c_str());
            string top=x["ftp"]["top"].s();
            strcpy(param->topDirName,top.c_str());
            string subrule=x["ftp"]["subrule"].s();
            strcpy(param->subDirNameRule,subrule.c_str());
            string sub=x["ftp"]["sub"].s();
            strcpy(param->subDirName,sub.c_str());
            param->pathDepth=x["ftp"]["depth"].i();
            string serial=x["serial"].s();
            char *resp=new char[128];
            
            int test=UPDATE_FTP_PARAM(serial,user_session,param,resp);
    
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                response["output"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] =string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    }); 
    CROW_ROUTE(app, "/test-ftp")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            DEV_FTP *param=new DEV_FTP();
            param->id=x["ftp"]["id"].i();
            param->annoyftp=x["ftp"]["annoy"].b();
            param->portNo=x["ftp"]["port"].i();
            string type=x["ftp"]["type"].s();
            strcpy(param->addressingFormatType,type.c_str());
            
            if(type=="hostname"){
                string hostname=x["ftp"]["hostname"].s();
                strcpy(param->hostname,hostname.c_str());
                strcpy(param->ipAddress,"");
            } 
            else if(type=="ipaddress"){
                string ip=x["ftp"]["ip"].s();
                strcpy(param->ipAddress,ip.c_str());
                strcpy(param->hostname,"");
            } 
            //
            string username=x["ftp"]["username"].s();
            strcpy(param->userName,username.c_str());
            string password=x["ftp"]["password"].s();
            strcpy(param->password,password.c_str());
            string protocol=x["ftp"]["protocol"].s();
            strcpy(param->uploadProtocolType,protocol.c_str());
            string toprule=x["ftp"]["toprule"].s();
            strcpy(param->topDirNameRule,toprule.c_str());
            string top=x["ftp"]["top"].s();
            strcpy(param->topDirName,top.c_str());
            string subrule=x["ftp"]["subrule"].s();
            strcpy(param->subDirNameRule,subrule.c_str());
            string sub=x["ftp"]["sub"].s();
            strcpy(param->subDirName,sub.c_str());
            param->pathDepth=x["ftp"]["depth"].i();
            string serial=x["serial"].s();
            char *resp=new char[128];
            
            int test=FTP_TEST(serial,user_session,param,resp);
    
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                response["output"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] =string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    });
    CROW_ROUTE(app, "/update-sip")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            DEV_SIP *param=new DEV_SIP();
            param->enabled=x["sip"]["enabled"].b();
            param->localPort=x["sip"]["lport"].i();
            param->registerStatus=x["sip"]["register"].i();
            string type=x["sip"]["type"].s();
            strcpy(param->addressingFormatType,type.c_str());
            
            if(type=="hostName"){
                string hostname=x["sip"]["hostname"].s();
                strcpy(param->hostName,hostname.c_str());
                strcpy(param->registrar,"");
            } 
            else if(type=="ipAddress"){
                string ip=x["sip"]["ip"].s();
                strcpy(param->registrar,ip.c_str());
                strcpy(param->hostName,"");
            } 
            param->registrarPort=x["sip"]["rport"].i();
            param->expires=x["sip"]["exp"].i();
            string username=x["sip"]["username"].s();
            strcpy(param->userName,username.c_str());
            string password=x["sip"]["password"].s();
            strcpy(param->password,password.c_str());
            param->sirenID=x["sip"]["siren"].i();
            strcpy(param->mode,string(x["sip"]["mode"].s()).c_str());
            strcpy(param->protocol,string(x["sip"]["protocol"].s()).c_str());
            string serial=x["serial"].s();
            char *resp=new char[128];
            
            int test=UPDATE_SIP_PARAM(serial,user_session,param,resp);
    
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                response["output"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] =string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    });
}