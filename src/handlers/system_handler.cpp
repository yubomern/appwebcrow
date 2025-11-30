#include "../include/handlers/system_handler.h"
#include "../include/routes/device.h"
void SYSTEM_HANDLER::SYSTEM_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/device-status")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("device-status.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/sys-settings")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        context["path"]="sys-settings";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("sys-settings.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/device-status")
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
            DEV_STATUS *status=new DEV_STATUS();
            int test=GET_DEV_STATUS(serial,user_session,status);
            if(test==2){
                crow::json::wvalue resp;
                resp["status"] = test;
                resp["tamper"]=status->tamperEvident;
                resp["acc"]=status->ACConnect;
                
                resp["ezviz"]=status->EzvizNetwork;
                resp["battery"]=string(status->batteryStatus)+"//"+to_string(status->batteryPercent);
                resp["wired"]=status->wired;
                resp["wifi"]=status->wifi;
                resp["mobile"]=status->mobile;
                resp["cloud"]=status->cloud;
                resp["wname"]=status->wifiName;
                resp["wsignal"]=status->wifiSignal;
                resp["msignal"]=status->mobileSignal;
                resp["r3"]=status->R3AverageNoise;
                resp["rx"]=status->RXAverageNoise;
                std::map<int, string>::iterator it = status->arc.begin();
                int i=0;
                while(it!=status->arc.end()){
                   // printf("id %s\n",it->second.c_str());
                    resp["arc"][i]["id"]=it->first;
                    resp["arc"][i]["status"]=it->second;
                    i++;
                    ++it;

                }
                resp["client"]=getClient(serial);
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
    CROW_ROUTE(app, "/sys-options")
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
            DEV_SYS_PARAM *param=new DEV_SYS_PARAM();
            int test=GET_SYS_PARAM(serial,user_session,param);
            if(test==2){
                crow::json::wvalue resp;
                resp["status"] = test;
                //resp["p1"]=param->zonesfaultArming;
                resp["p2"]=param->systemIndicatorControl;
                resp["p3"]=param->sysVolume;
                resp["p4"]=param->wordVoiceEnabled;
                //resp["p5"]=param->disArmAndClearAlarmVoicePrompt;
                //resp["p6"]=param->armingPromot;
                resp["p7"]=param->armedPromot;
                resp["p8"]=param->disarmedPromot;
                resp["p9"]=param->alarmPromot;
                //resp["p10"]=param->mandatoryArmEnabled;
                resp["p11"]=param->tamperLinkageAlarmEnabled;
                resp["p12"]=param->oneKeyLockEnabled;
                resp["p13"]=param->faultMixedAutoArmEnabled;
                resp["p14"]=param->jammingSensitivity;
                resp["p15"]=param->UKLocalCertificationEnabled;
                resp["p16"]=param->sounderTime;
                resp["p161"]=param->ATPFaultSendDelayTime;
                resp["p17"]=param->faultIndicatorEnabled;
                resp["p18"]=param->ezvizIndicatorEnabled;
                resp["p19"]=param->motionDetectorRestore;
                resp["p20"]=param->armIndicatorLightAlwaysOnEnabled;
                resp["p21"]=param->energySavingMode;
                resp["p22"]=param->tamperDetectionEnabled;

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
    CROW_ROUTE(app, "/sys-faults")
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
            DEV_FAULTS_PARAM *param=new DEV_FAULTS_PARAM();
            int test=GET_SYS_FAULTS_PARAM(serial,user_session,param);
            if(test==2){
                crow::json::wvalue resp;
                resp["status"] = test;
                resp["b1"]=param->ipcDetectEnabled;
                resp["b2"]=param->batteryLostDetectionEnabled;
                resp["b3"]=param->batteryLowDetectionEnabled;
                resp["b4"]=param->LANDetectionEnabled;
                resp["b5"]=param->LANDetectionDelayTime;
                resp["b6"]=param->WIFIDetectionEnabled;
                resp["b7"]=param->WIFIDetectionDelayTime;
                resp["b8"]=param->cellularDetectionEnabled;
                resp["b9"]=param->cellularDetectionDelayTime;
                resp["b10"]=param->mainPowerDetectionEnabled;
                resp["b11"]=param->ACcheckTime;
                resp["b12"]=param->ipcDetectDelayTime;
                resp["b13"]=param->batteryLostDelayTime;
                resp["b14"]=param->batteryLowDelayTime;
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
    CROW_ROUTE(app, "/sys-advance")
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
            DEV_ADVANCE_CFG *param=new DEV_ADVANCE_CFG();
            int test=GET_SYS_ADVANCE_PARAM(serial,user_session,param);
            if(test==2){
                crow::json::wvalue resp;
                resp["status"] = test;
                resp["c1"]=param->armProcessEnabled;
                resp["c2"]=param->preAlarmEnabled;
                resp["c3"]=param->delayTime;
                resp["c4"]=param->disArmAndClearAlarmVoicePrompt;
                resp["c5"]=param->armFaultTipsEnabled;
                resp["ca"]=param->preventionOfArm;
                //resp["cb"]=param->armWithFault;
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
    CROW_ROUTE(app, "/sys-reg")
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
            string mode="";
            int test=GET_SYS_REG_MODE(serial,user_session,mode);
            if(test==2){
                crow::json::wvalue resp;
                resp["status"] = test;
                resp["mode"]=mode;
                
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
    CROW_ROUTE(app, "/sys-time")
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
            DEV_TIME *time=new DEV_TIME();
            int test=GET_SYS_TIME(serial,user_session,time);
            if(test==2){
                crow::json::wvalue resp;
                resp["status"] = test;
                resp["mode"]=time->timeMode;
                resp["local"]=time->localTime;
                resp["zone"]=time->timeZone;
                resp["ip"]=time->ipAddress;
                resp["port"]=time->portNo;
                resp["interval"]=time->synchronizeInterval;
                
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
    CROW_ROUTE(app, "/update-sys-options")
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
            DEV_SYS_PARAM *param=new DEV_SYS_PARAM();
            //param->zonesfaultArming=x["p1"].b();
            param->systemIndicatorControl=x["p2"].b();
            param->sysVolume=x["p3"].i();
            param->wordVoiceEnabled=x["p4"].b();
           //param->disArmAndClearAlarmVoicePrompt=x["p5"].b();
            //param->armingPromot=x["p6"].b();
            param->armedPromot=x["p7"].b();
            param->disarmedPromot=x["p8"].b();
            param->alarmPromot=x["p9"].b();
            //param->mandatoryArmEnabled=x["p10"].b();
            param->tamperLinkageAlarmEnabled=x["p11"].b();
            param->oneKeyLockEnabled=x["p12"].b();
            param->faultMixedAutoArmEnabled=x["p13"].b();
           strcpy(param->jammingSensitivity,string(x["p14"].s()).c_str());
            param->UKLocalCertificationEnabled=x["p15"].b();
            param->sounderTime=x["p16"].i();
            param->ATPFaultSendDelayTime=x["p161"].i();
            param->faultIndicatorEnabled=x["p17"].b();
            param->ezvizIndicatorEnabled=x["p18"].b();
            strcpy(param->motionDetectorRestore,string(x["p19"].s()).c_str());
            param->armIndicatorLightAlwaysOnEnabled=x["p20"].b();
            param->energySavingMode=x["p21"].b();
            param->tamperDetectionEnabled=x["p22"].b();
            string serial=x["serial"].s();
            char *resp=new char[128];
            int test=UPDATE_SYS_PARAM(serial,user_session,param,resp);
    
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
    CROW_ROUTE(app, "/update-sys-faults")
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
            DEV_FAULTS_PARAM *param=new DEV_FAULTS_PARAM();
            param->ipcDetectEnabled=x["b1"].b();
            param->batteryLostDetectionEnabled=x["b2"].b();
            param->batteryLowDetectionEnabled=x["b3"].b();
            param->LANDetectionEnabled=x["b4"].b();
            param->LANDetectionDelayTime=x["b5"].i();
            param->WIFIDetectionEnabled=x["b6"].b();
            param->WIFIDetectionDelayTime=x["b7"].i();
            param->cellularDetectionEnabled=x["b8"].b();
            param->cellularDetectionDelayTime=x["b9"].i();
            param->mainPowerDetectionEnabled=x["b10"].b();
            param->ACcheckTime=x["b11"].i();
            param->ipcDetectDelayTime=x["b12"].i();
            param->batteryLostDelayTime=x["b13"].i();
            param->batteryLowDelayTime=x["b14"].i();
            string serial=x["serial"].s();
            char *resp=new char[128];
            int test=UPDATE_SYS_FAULTS_PARAM(serial,user_session,param,resp);
    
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
    CROW_ROUTE(app, "/update-sys-time")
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
            DEV_TIME *time=new DEV_TIME();
            string serial=x["serial"].s();
            char *resp=new char[128];
            strcpy(time->timeMode,string(x["mode"].s()).c_str());
            strcpy(time->localTime,string(x["local"].s()).c_str());
            strcpy(time->timeZone,string(x["zone"].s()).c_str());
            
            if(string(x["mode"].s())=="NTP"){
                strcpy(time->ipAddress,string(x["ip"].s()).c_str());
                time->portNo=x["port"].i();
                time->synchronizeInterval=x["interval"].i();
            }
            
            int test=UPDATE_SYS_TIME(serial,user_session,time,resp);
    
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
    CROW_ROUTE(app, "/update-sys-advance")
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
            DEV_ADVANCE_CFG *param=new DEV_ADVANCE_CFG();
            param->armProcessEnabled=x["c1"].b();
           // param->preAlarmEnabled=x["c2"].b();
            //param->delayTime=x["c3"].i();
            param->disArmAndClearAlarmVoicePrompt=x["c4"].b();
            param->armFaultTipsEnabled=x["c5"].b();
            int i;
            for(i=0;i<x["ca"].size();i++){
                param->preventionOfArm.push_back(x["ca"][i].s());
            }
            /*for(i=0;i<x["cb"].size();i++){
                param->armWithFault.push_back(x["cb"][i].s());
            }*/
            //f
            string serial=x["serial"].s();
            char *resp=new char[128];
            int test=UPDATE_SYS_ADVANCE_PARAM(serial,user_session,param,resp);
    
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
    CROW_ROUTE(app, "/update-sys-reg")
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
            string serial=x["serial"].s();
            string mode=x["mode"].s();
            char *resp=new char[128];
            int test=UPDATE_SYS_REG_MODE(serial,user_session,mode,resp);
   
            if(test>=0){
                
                crow::json::wvalue response;
                //response["status"] = string(resp);
                response["output"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] =string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    });
    CROW_ROUTE(app, "/device-cmd")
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
            char *resp=new char[128];
            int cmd=x["cmd"].i();
            test=REMOTE_CTRL_CMD(serial,user_session,cmd,resp);
           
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
    CROW_ROUTE(app, "/logs-search")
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
            DEV_LOG *logs=new DEV_LOG();
            logs->searchID=x["searchID"].s();
            logs->majorType=string(x["major"].s())=="all"?"":string(x["major"].s());
            logs->minorType=string(x["minor"].s())=="all"?"":string(x["minor"].s());
            logs->endTime=x["end"].s();
            logs->startTime=x["start"].s();
            int test=GET_SYS_LOGS(serial,user_session,logs);
            if(test==2){
                crow::json::wvalue resp;
                resp["status"] = test;
                resp["count"]=logs->totalMatches;
                if(logs->totalMatches>0){
                    int i=0;
                    while(logs->items){
                        resp["items"][i]["meta"]=logs->items->metaID;
                        resp["items"][i]["date"]=logs->items->startDateTime;
                        resp["items"][i]["name"]=logs->items->userName;
                        resp["items"][i]["ip"]=logs->items->ipAddress;
                        resp["items"][i]["object"]=logs->items->object;
                        resp["items"][i]["param"]=logs->items->params;
                        i++;
                        logs->items=logs->items->next;
                    }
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
    

}

