#include "../include/handlers/module_handler.h"
void MODULE_HANDLER::MODULE_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/external")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        context["path"]="external";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("external.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/ext-status")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        context["path"]="ext-status";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("ext-status.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/siren")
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
            DEV_SIREN *siren=new DEV_SIREN();
            int test=GET_SIREN_PARAM(serial,user_session,siren);
            if(test==2){
                
                
                std::vector<crow::json::wvalue> myJsonList;
                crow::json::wvalue param;
                param["models"]=siren->models;
                if(siren->id==-1){
                    param["status"] = 3;
                    return crow::response{crow::status::OK,param};
                }
                param["status"] = test;
                
                int i=0;
                int j;
                while(siren ){
                    
                param["siren"][i]["id"]=siren->id;
                param["siren"][i]["name"]=siren->name;
                param["siren"][i]["serial"]=siren->seq;
                param["siren"][i]["related"]=siren->related;
                param["siren"][i]["volume"]=siren->volume;
                param["siren"][i]["location"]=siren->location;
                param["siren"][i]["color"]=siren->sirenColor;
                param["siren"][i]["led"]=siren->LEDEnabled;
                param["siren"][i]["buzzer"]=siren->buzzerEnabled;
                param["siren"][i]["heart"]=siren->heartBeatInterval;
                param["siren"][i]["buzz"]=siren->buzzEnabled;
                param["siren"][i]["disarm"]=siren->disarmTamperEnabled;
                param["siren"][i]["alarm"]=siren->alarmStrobeFlashEnabled;
                param["siren"][i]["sounder"]=siren->sounderAlarmDuration;
               // param["siren"][i]["support"]=siren->supportLinkageSubSystemList;
                param["siren"][i]["bindicator"]=siren->buzzerIndicationEnabled;
                param["siren"][i]["cindicator"]=siren->chimeIndicationEnabled;
                param["siren"][i]["intercom"]=siren->intercomEnabled;
                param["siren"][i]["interdu"]=siren->intercomDuration;
                j=0;
                while(j<siren->subSystem.size()){
                    param["siren"][i]["subsys"][j]=siren->subSystem[j];
                    j++;
                }
                j=0;
                while(j<siren->supportLinkageSubSystemList.size()){
                    param["siren"][i]["support"][j]=siren->supportLinkageSubSystemList[j];
                    j++;
                }
                siren=siren->next;
                i++;
                }
                
                return crow::response{crow::status::OK,param};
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
    CROW_ROUTE(app, "/siren-status")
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
            DEV_SIREN_STATUS *siren=new DEV_SIREN_STATUS();
            int test=GET_SIREN_STATUS(serial,user_session,siren);
            if(test==2){
                
                
                std::vector<crow::json::wvalue> myJsonList;
                crow::json::wvalue param;
                if(siren->id==-1){
                    param["status"] = 3;
                    return crow::response{crow::status::OK,param};
                }
                param["status"] = test;
                int i=0;
                int j;
                while(siren ){
                    
                param[i]["id"]=siren->id;
                param[i]["name"]=siren->name;
                param[i]["serial"]=siren->seq;
                param[i]["status"]=siren->status;
                param[i]["tamper"]=siren->tamperEvident;
                param[i]["charge"]=siren->chargeValue;
                param[i]["signal"]=siren->signal;
                param[i]["model"]=siren->model;
                param[i]["main"]=siren->mainPowerSupply;
                param[i]["intercom"]=siren->intercomServiceEnabled;
                param[i]["temp"]=siren->temperature;
                param[i]["repeater"]=siren->isViaRepeater;
                param[i]["version"]=siren->version;
                param[i]["device"]=siren->deviceNo;
                param[i]["abnormal"]=siren->abnormalOrNot;
                siren=siren->next;
                i++;
                }
                
                return crow::response{crow::status::OK,param};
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
    CROW_ROUTE(app, "/ipc")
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
            DEV_IPC *ipc=new DEV_IPC();
            int test=GET_IPC_PARAM(serial,user_session,ipc);
            if(test==2){
                
                
                std::vector<crow::json::wvalue> myJsonList;
                crow::json::wvalue param;
                if(ipc->channelID==-1){
                    param["status"] = 3;
                    return crow::response{crow::status::OK,param};
                }
                param["status"] = test;
                int i=0;
                int j;
                while(ipc ){
                    
                param[i]["chanid"]=ipc->channelID;
                param[i]["name"]=ipc->name;
                param[i]["zonetype"]=ipc->zoneType;
                param[i]["arm"]=ipc->armMode;
                param[i]["enter"]=ipc->enterDelay;
                param[i]["exit"]=ipc->exitDelay;
                param[i]["stay"]=ipc->stayArmDelayTime;
                param[i]["report"]=ipc->reportSendDelayTime;
                param[i]["timeout"]=ipc->timeout;
                param[i]["timeouttype"]=ipc->timeoutType;
                param[i]["stayenabled"]=ipc->stayAwayEnabled;
                param[i]["silent"]=ipc->silentEnabled;
                param[i]["link"]=ipc->isLinkageZone;
                param[i]["linktime"]=ipc->linkageTime;
                param[i]["protocol"]=ipc->adminProtocol;
                param[i]["addtype"]=ipc->addressingFormatType;
                param[i]["ip"]=ipc->ipAddress;
                param[i]["host"]=ipc->hostname;
                param[i]["mport"]=ipc->managePortNo;
                param[i]["sport"]=ipc->srcInputPort;
                param[i]["user"]=ipc->userName;
                param[i]["status"]=ipc->online;
                param[i]["proxy"]=ipc->streamingProxyChannelId;
                param[i]["res"]=ipc->chanDetectResult;
                param[i]["reportEnabled"]=ipc->reportSendDelayTimeEnabled;
                j=0;
                while(j<ipc->supportLinkageSubSystemList.size()){
                    param[i]["supportsub"][j]=ipc->supportLinkageSubSystemList[j];
                    j++;
                }
                j=0;
                while(j<ipc->supportLinkageZoneList.size()){
                    param[i]["supportzone"][j]=ipc->supportLinkageZoneList[j];
                    j++;
                }
                j=0;
                while(j<ipc->linkageSubSystemList.size()){
                    param[i]["subsys"][j]=ipc->linkageSubSystemList[j];
                    j++;
                }
                j=0;
                param[i]["alreadyzone"]=ipc->alreadyLinkageZoneList;
                while(j<ipc->alreadyLinkageZoneList.size()){
                    param[i]["alreadyzone"][j]=ipc->alreadyLinkageZoneList[j];
                    j++;
                }
                j=0;
                param[i]["linkzone"]=ipc->linkageZoneList;
                while(j<ipc->linkageZoneList.size()){
                    param[i]["linkzone"][j]=ipc->linkageZoneList[j];
                    j++;
                }
                ipc=ipc->next;
                i++;
                }
                
                return crow::response{crow::status::OK,param};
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
    CROW_ROUTE(app, "/ipc-stream")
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
            int id=x["id"].i();
            DEV_IPC_STREAM *stream=new DEV_IPC_STREAM();
            stream->id=id;
            stream->channelID=x["chanid"].i();
            int test=GET_IPC_STREAM(serial,user_session,stream);
            if(test==2){
                crow::json::wvalue param;
                param["status"] = test;
                int i=0;
                int j;
                    
                param["width"]=stream->width;
                param["height"]=stream->heigh;
                param["debit"]=stream->constantBitRate;
                param["type"]=stream->videoQualityControlType;
                param["resowidth"]=stream->videoResolutionWidth;
                param["resoheight"]=stream->videoResolutionHeight;
                param["front"]=stream->frontRecordTime;
                param["after"]=stream->afterRecordTime;
                param["front1"]=stream->front;
                param["after1"]=stream->after;
                param["input"]=stream->videoInputChannelID;
                return crow::response{crow::status::OK,param};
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
    CROW_ROUTE(app, "/update-ipc-stream")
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
            
            string serial = x["serial"].s();
            int id=x["id"].i();
            char *resp=new char[128];
            DEV_IPC_STREAM *stream=new DEV_IPC_STREAM();
            stream->id=id;
            stream->channelID=x["chanid"].i();
            stream->videoInputChannelID=x["input"].i();
            stream->videoResolutionWidth=x["width"].i();
            stream->videoResolutionHeight=x["height"].i();
            stream->constantBitRate=x["debit"].i();
            stream->frontRecordTime=x["front"].i();
            stream->afterRecordTime=x["after"].i();
            strcpy(stream->videoQualityControlType,string(x["type"].s()).c_str());
            int test=UPDATE_IPC_STREAM(serial,user_session,stream,resp);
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
    CROW_ROUTE(app, "/update-siren")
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
            DEV_SIREN *siren=new DEV_SIREN();
            siren->id=x["id"].i();
            siren->volume=x["volume"].i();
            strcpy(siren->name,string(x["name"].s()).c_str());
            strcpy(siren->location,string(x["location"].s()).c_str());
            siren->LEDEnabled=x["led"].b();
            siren->buzzerEnabled=x["buzzer"].b();
            siren->heartBeatInterval=x["heart"].i();
            siren->buzzEnabled=x["buzz"].b();
            siren->disarmTamperEnabled=x["disarm"].b();
            siren->alarmStrobeFlashEnabled=x["alarm"].b();
            siren->sounderAlarmDuration=x["sounder"].i();
            siren->chimeIndicationEnabled=x["cindicator"].b();
            siren->buzzerIndicationEnabled=x["bindicator"].b();
            siren->intercomEnabled=x["intercom"].b();
            siren->intercomDuration=x["interdu"].i();
            int i=0;
            while(i<x["subsys"].size()){
                siren->subSystem.push_back(x["subsys"][i].i());
                i++;
            }
            
            test=UPDATE_SIREN_PARAM(serial,user_session,siren,resp);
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
    CROW_ROUTE(app, "/siren-test")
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
            int test=-1;
            string serial=x["serial"].s();
            int id=x["id"].i();
            char *resp=new char[128];
            test=UPDATE_SIREN_TEST(serial,user_session,id,resp);
          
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
    CROW_ROUTE(app, "/add-siren")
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
            DEV_SIREN *siren=new DEV_SIREN();
            string serial=x["serial"].s();
            strcpy(siren->seq,string(x["serialSiren"].s()).c_str());
            strcpy(siren->model,string(x["type"].s()).c_str());
            char *resp=new char[128];
            test=ADD_SIREN(serial,user_session,siren,resp);
          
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
    CROW_ROUTE(app, "/delete-siren")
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
            int id=x["id"].i();
            char *resp=new char[128];
            
            test=DELETE_SIREN(serial,user_session,id,resp);
            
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
    CROW_ROUTE(app, "/update-ipc")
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
            DEV_IPC *ipc=new DEV_IPC();
            ipc->channelID=x["chanid"].i();
            strcpy(ipc->name,string(x["name"].s()).c_str());
            strcpy(ipc->armMode,string(x["arm"].s()).c_str());
            ipc->enterDelay=x["enter"].i();
            ipc->exitDelay=x["exit"].i();
            ipc->linkageTime=x["linktime"].i();
            ipc->reportSendDelayTime=x["report"].i();
            ipc->reportSendDelayTimeEnabled=x["reportEnabled"].b();
            ipc->silentEnabled=x["silent"].b();
            ipc->stayAwayEnabled=x["stayenabled"].b();
            ipc->stayArmDelayTime=x["stay"].i();
            ipc->timeout=x["timeout"].i();
            strcpy(ipc->timeoutType,string(x["timeouttype"].s()).c_str());
            strcpy(ipc->zoneType,string(x["zonetype"].s()).c_str());
            int i=0;
            while(i<x["subsys"].size()){
                ipc->linkageSubSystemList.push_back(x["subsys"][i].i());
                i++;
            }
            if(x["linkzone"].i()==-1)
                ipc->isLinkageZone=0;
            else{
                ipc->isLinkageZone=1;
                ipc->linkageZoneList.push_back(x["linkzone"].i());
            }
            strcpy(ipc->ipAddress,string(x["ip"].s()).c_str());
            strcpy(ipc->adminProtocol,string(x["protocol"].s()).c_str());
            strcpy(ipc->userName,string(x["user"].s()).c_str());
            strcpy(ipc->password,string(x["pass"].s()).c_str());
            ipc->managePortNo=x["mport"].i();
            ipc->srcInputPort=x["sport"].i();
            test=UPDATE_IPC_PARAM(serial,user_session,ipc,resp);
            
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
    CROW_ROUTE(app, "/add-ipc")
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
            DEV_IPC *ipc=new DEV_IPC();
            strcpy(ipc->ipAddress,string(x["ip"].s()).c_str());
            strcpy(ipc->adminProtocol,string(x["protocol"].s()).c_str());
            strcpy(ipc->userName,string(x["user"].s()).c_str());
            strcpy(ipc->password,string(x["pass"].s()).c_str());
            ipc->managePortNo=x["port"].i();
            test=ADD_IPC(serial,user_session,ipc,resp);
            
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
    CROW_ROUTE(app, "/delete-ipc")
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
            int id=x["id"].i();
            char *resp=new char[128];
            
            test=DELETE_IPC(serial,user_session,id,resp);
            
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
    CROW_ROUTE(app, "/card")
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
        DEV_CARD *card=new DEV_CARD();
        int test=GET_CARD_PARAM(serial,user_session,card);
        if(test==2){
            
            
            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            map<int,string>::iterator it=card->names.begin();
            while(it!=card->names.end()){
                param["users"][to_string(it->first)]=it->second;
                ++it;
            }
            if(card->id==-1){
                param["status"] = 3;
                return crow::response{crow::status::OK,param};
            }
            param["status"] = test;
            int i=0;
            while(card ){
                
            param["card"][i]["id"]=card->id;
            param["card"][i]["enabled"]=card->enabled;
            param["card"][i]["name"]=card->name;
            param["card"][i]["serial"]=card->seq;
            param["card"][i]["username"]=card->username;
            param["card"][i]["type"]=card->type;
    
            card=card->next;
            i++;
            }
            
            return crow::response{crow::status::OK,param};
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
    CROW_ROUTE(app, "/update-card")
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
            DEV_CARD *card=new DEV_CARD();
            card->id=x["id"].i();
            card->enabled=x["enabled"].b();
            strcpy(card->name,string(x["name"].s()).c_str());
            strcpy(card->username,string(x["username"].s()).c_str());
            strcpy(card->type,string(x["type"].s()).c_str());
            strcpy(card->seq,string(x["seq"].s()).c_str());
            test=UPDATE_CARD_PARAM(serial,user_session,card,resp);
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
    CROW_ROUTE(app, "/add-card")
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
            DEV_CARD *card=new DEV_CARD();
            card->userID=x["userID"].i();
            test=ADD_CARD(serial,user_session,card,resp);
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
    CROW_ROUTE(app, "/keyfob")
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
        DEV_KEYFOB *keyfob=new DEV_KEYFOB();
        int test=GET_KEYFOB_PARAM(serial,user_session,keyfob);
        if(test==2){
            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            map<int,string>::iterator it1=keyfob->names.begin();
            while(it1!=keyfob->names.end()){
                param["users"][to_string(it1->first)]=it1->second;
                ++it1;
            }
            if(keyfob->id==-1){
                param["status"] = 3;
                return crow::response{crow::status::OK,param};
            }
            param["status"] = test;
            int i=0;
            map<string,string>::iterator it;
            while(keyfob){
                
            param["keyfob"][i]["id"]=keyfob->id;
            param["keyfob"][i]["enabled"]=keyfob->enabled;
            param["keyfob"][i]["name"]=keyfob->name;
            param["keyfob"][i]["serial"]=keyfob->seq;
            param["keyfob"][i]["username"]=keyfob->relatedNetUserName;
            param["keyfob"][i]["subsys"]=keyfob->subSystem;
            param["keyfob"][i]["suppsys"]=keyfob->supportLinkageSubSystemList;
            param["keyfob"][i]["model"]=keyfob->model;
            param["keyfob"][i]["charge"]=keyfob->charge;
            param["keyfob"][i]["version"]=keyfob->version;
            param["keyfob"][i]["abnormal"]=keyfob->abnormalOrNot;
            it=keyfob->SelKeyList.begin();
            while(it!=keyfob->SelKeyList.end()){
                param["keyfob"][i]["SelKeyList"][it->first]=it->second;
                ++it;
            }
            it=keyfob->CombKeyList.begin();
            while(it!=keyfob->CombKeyList.end()){
                param["keyfob"][i]["CombKeyList"][it->first]=it->second;
                ++it;
            }
            keyfob=keyfob->next;
            i++;
            }
            
            return crow::response{crow::status::OK,param};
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
    CROW_ROUTE(app, "/update-keyfob")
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
        DEV_KEYFOB *keyfob=new DEV_KEYFOB();
        keyfob->id=x["id"].i();
        keyfob->enabled=x["enabled"].b();
        strcpy(keyfob->name,string(x["name"].s()).c_str());
        strcpy(keyfob->relatedNetUserName,string(x["username"].s()).c_str());
        strcpy(keyfob->seq,string(x["seq"].s()).c_str());
        int i=0;
        while(i<x["subsys"].size()){
            keyfob->subSystem.push_back(x["subsys"][i].i());
            i++;
        } 
        test=UPDATE_KEYFOB_PARAM(serial,user_session,keyfob,resp);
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
    CROW_ROUTE(app, "/keypad")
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
        DEV_KEYPAD *keypad=new DEV_KEYPAD();
        int test=GET_KEYPAD_PARAM(serial,user_session,keypad);
        if(test==2){

            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            param["models"]=keypad->models;
            if(keypad->id==-1){
                param["status"] = 3;
                return crow::response{crow::status::OK,param};
            }
            param["status"] = test;
            int i=0;
            while(keypad ){
                param["keypad"][i]["id"]=keypad->id;
                param["keypad"][i]["related"]=keypad->related;
                param["keypad"][i]["name"]=keypad->name;
                param["keypad"][i]["subsys"]=keypad->subSystem;
                param["keypad"][i]["suppsys"]=keypad->supportLinkageSubSystemList;
                param["keypad"][i]["alarmv"]=keypad->alarmVoicePromptEnabled;
                param["keypad"][i]["mute"]=keypad->muteMedicalAlarmEnabled;
                param["keypad"][i]["armby"]=keypad->armByKeyEnabled;
                param["keypad"][i]["armw"]=keypad->armWithoutKeyPasswordEnabled;
                param["keypad"][i]["seq"]=keypad->seq;
                param["keypad"][i]["keypad"]=keypad->keypadAttrib;
                param["keypad"][i]["heart"]=keypad->heartBeatInterval;
                param["keypad"][i]["ex"]=keypad->exCommPacketLoss;
                param["keypad"][i]["timeID"]=keypad->timeSeg->id;
                param["keypad"][i]["enabled"]=keypad->timeSeg->enabled;
                param["keypad"][i]["begin"]=keypad->timeSeg->beginTime;
                param["keypad"][i]["end"]=keypad->timeSeg->endTime;
                param["keypad"][i]["active"]=keypad->activeDelayEnabled;
                param["keypad"][i]["alarmbu"]=keypad->alarmBuzzerEnabled;
                param["keypad"][i]["button"]=keypad->buttonBuzzerEnabled;
                param["keypad"][i]["attr"]=keypad->attribute;
                param["keypad"][i]["company"]=keypad->company;
                param["keypad"][i]["phone"]=keypad->phoneNo;
                param["keypad"][i]["black"]=keypad->backlightBrightness;
                param["keypad"][i]["wake"]=keypad->wakeUpTime;
                param["keypad"][i]["operation"]=keypad->operationMode;
                param["keypad"][i]["arma"]=keypad->armAndDisarmAuthorityCfg;
            
    
                keypad=keypad->next;
                i++;
            }
            
            return crow::response{crow::status::OK,param};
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
    CROW_ROUTE(app, "/keypad-status")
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
        DEV_KEYPAD_STATUS *keypad=new DEV_KEYPAD_STATUS();
        int test=GET_KEYPAD_STATUS(serial,user_session,keypad);
        if(test==2){

            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            if(keypad->id==-1){
                param["status"] = 3;
                return crow::response{crow::status::OK,param};
            }
            param["status"] = test;
            int i=0;
            while(keypad ){
                param[i]["id"]=keypad->id;
                param[i]["name"]=keypad->name;
                param[i]["status"]=keypad->status;
                param[i]["seq"]=keypad->seq;
                param[i]["tamper"]=keypad->tamperEvident;
                param[i]["charge"]=keypad->charge;
                param[i]["chargev"]=keypad->chargeValue;
                param[i]["signal"]=keypad->signal;
                param[i]["temp"]=keypad->temperature;
                param[i]["via"]=keypad->isViaRepeater;
                param[i]["version"]=keypad->version;
                param[i]["abnormal"]=keypad->abnormalOrNot;
                param[i]["no"]=keypad->deviceNo;
                param[i]["model"]=keypad->model;
                keypad=keypad->next;
                i++;
            }
            
            return crow::response{crow::status::OK,param};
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
    CROW_ROUTE(app, "/update-keypad")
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
            DEV_KEYPAD *keypad=new DEV_KEYPAD();
            keypad->id=x["id"].i();
            keypad->heartBeatInterval=x["heart"].i();
            keypad->exCommPacketLoss=x["ex"].i();
            keypad->backlightBrightness=x["back"].i();
            keypad->wakeUpTime=x["wake"].i();
            keypad->alarmVoicePromptEnabled=x["alarmv"].b();
            keypad->muteMedicalAlarmEnabled=x["mute"].b();
            keypad->armByKeyEnabled=x["armby"].b();
            keypad->armWithoutKeyPasswordEnabled=x["armw"].b();
            keypad->activeDelayEnabled=x["active"].b();
            keypad->alarmBuzzerEnabled=x["alarmbu"].b();
            keypad->buttonBuzzerEnabled=x["button"].b();
            keypad->timeSeg->id=x["timeID"].i();
            keypad->timeSeg->enabled=x["enabled"].b();
            strcpy(keypad->name,string(x["name"].s()).c_str());
            strcpy(keypad->timeSeg->beginTime,string(x["begin"].s()).c_str());
            strcpy(keypad->timeSeg->endTime,string(x["end"].s()).c_str());
            strcpy(keypad->operationMode,string(x["operation"].s()).c_str());
            strcpy(keypad->company,string(x["company"].s()).c_str());
            strcpy(keypad->phoneNo,string(x["phone"].s()).c_str());
            strcpy(keypad->armAndDisarmAuthorityCfg,string(x["arma"].s()).c_str());
            int i=0;
            while(i<x["subsys"].size()){
                keypad->subSystem.push_back(x["subsys"][i].i());
                i++;
            }
            
            test=UPDATE_KEYPAD_PARAM(serial,user_session,keypad,resp);
            crow::json::wvalue response;
            if(test>=0){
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
    CROW_ROUTE(app, "/add-keypad")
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
            char *resp=new char[128];
            DEV_KEYPAD *keypad=new DEV_KEYPAD();
            string serial=x["serial"].s();
            strcpy(keypad->seq,string(x["serialKeypad"].s()).c_str());
            strcpy(keypad->model,string(x["type"].s()).c_str());
            test=ADD_KEYPAD(serial,user_session,keypad,resp);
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
}