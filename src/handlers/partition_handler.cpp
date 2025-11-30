#include "../include/handlers/partition_handler.h"
void PARTITION_HANDLER::PARTITION_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/partition")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        context["path"]="partition";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("partition.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/partition-status")([&](const crow::request& req){
        
        crow::mustache::context context;
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        context["path"]="partiton-status";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("partition-status.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/partitions-status")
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
            DEV_PARTITION_STATUS *status=new DEV_PARTITION_STATUS();
            DEV_PARTITION *partition=new DEV_PARTITION();
            int test=GET_PARTITIONS_STATUS(serial,user_session,status);
            int test1=GET_PARTITIONS_PARAM(serial,user_session,partition);
            if(test==2 && test1==2){
                
                
                std::vector<crow::json::wvalue> myJsonList;
                crow::json::wvalue param;
                if(status->id==-1){
                    param["status"] = 3;
                    return crow::response{crow::status::OK,param};
                }
                param["status"] = test;
                int i=0;
                vector<string> st;
                while(status && partition && status->id==partition->id){
                    
                param[i]["id"]=status->id;
                param[i]["name"]=status->name;
                param[i]["status"]=status->arming;
                param[i]["alarm"]=status->alarm;
                param[i]["enabled"]=status->enabled;
                param[i]["delay"]=status->delayTime;
                param[i]["armingE"]=partition->autoArmingEnable;
                param[i]["arming"]=partition->autoArming;
                param[i]["disarming"]=partition->autoDisarming;
                param[i]["disarmingE"]=partition->autoDisarmingEnable;
                param[i]["lateE"]=partition->lateWarningEnable;
                param[i]["late"]=partition->lateWarning;
                param[i]["holidayE"]=partition->holidayEnable;
                param[i]["weekE"]=partition->weekendsExceptEnable;
                param[i]["singleE"]=partition->autoArmAndDisarmSoundPromotSingle;
                param[i]["mandatoryE"]=partition->mandatoryArmEnabled;
                param[i]["week"]=partition->WeekCfg;
                if(!partition->HolidayCfg)
                    param[i]["holiday"]= st;
                else{
                    int j=0;
                    while(partition->HolidayCfg){
                        param[i]["holiday"][j]["start"]=partition->HolidayCfg->start;
                        param[i]["holiday"][j]["end"]=partition->HolidayCfg->end;
                        j++;
                        partition->HolidayCfg=partition->HolidayCfg->next;
                    }
                }
                status=status->next;
                partition=partition->next;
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
    CROW_ROUTE(app, "/partition-param")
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
            DEV_PARTITION *partition=new DEV_PARTITION();
            partition->id=x["id"].i();
            int test=GET_PARTITION_PARAM(serial,user_session,partition);
            if(test==2){
                
                
                std::vector<crow::json::wvalue> myJsonList;
                crow::json::wvalue param;
                if(partition->id==-1){
                    param["status"] = 3;
                    return crow::response{crow::status::OK,param};
                }
                param["status"] = test;
                int i=0; 
                vector<string> st; 
                param["armingE"]=partition->autoArmingEnable;
                param["arming"]=partition->autoArming;
                param["disarming"]=partition->autoDisarming;
                param["disarmingE"]=partition->autoDisarmingEnable;
                param["lateE"]=partition->lateWarningEnable;
                param["late"]=partition->lateWarning;
                param["holidayE"]=partition->holidayEnable;
                param["weekE"]=partition->weekendsExceptEnable;
                param["singleE"]=partition->autoArmAndDisarmSoundPromotSingle;
                param["mandatoryE"]=partition->mandatoryArmEnabled;
                param["week"]=partition->WeekCfg;
                if(!partition->HolidayCfg)
                    param[i]["holiday"]= st;
                else{
                    int j=0;
                    while(partition->HolidayCfg){
                        param["holiday"][j]["start"]=partition->HolidayCfg->start;
                        param["holiday"][j]["end"]=partition->HolidayCfg->end;
                        j++;
                        partition->HolidayCfg=partition->HolidayCfg->next;
                    }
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
    CROW_ROUTE(app, "/hostStatus")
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
            
            string str="";
            string str1=HOST_STATUS(serial,user_session,str);
            if(str1!=""){
                
                return crow::response{crow::status::OK,str1};
            }
            else  {
                return crow::response{crow::status::INTERNAL_SERVER_ERROR};
            }
            
        
    });
    CROW_ROUTE(app, "/partitionSearch")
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
            
            string str="";
            string str1=PARTITION_SEARCH(serial,user_session,str);
            if(str1!=""){
                
                return crow::response{crow::status::OK,str1};
            }
            else  {
                return crow::response{crow::status::INTERNAL_SERVER_ERROR};
            }
            
        
    });
    CROW_ROUTE(app, "/update-partition")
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
            DEV_PARTITION *partition=new DEV_PARTITION();
            partition->id=x["id"].i();
            partition->enabled=x["enabled"].b();
            strcpy(partition->name,string(x["name"].s()).c_str());
            int i=0;
            while(i<x["zones"].size()){
                partition->linkageZones.push_back(x["zones"][i].i());
                i++;
            }
            i=0;
            while(i<x["keypads"].size()){
                partition->linkageKeypads.push_back(x["keypads"][i].i());
                i++;
            }
            i=0;
            while(i<x["cards"].size()){
                partition->linkageCardReaders.push_back(x["cards"][i].i());
                i++;
            }
            i=0;
            while(i<x["sirens"].size()){
                partition->linkageSirens.push_back(x["sirens"][i].i());
                i++;
            }
            i=0;
            while(i<x["relays"].size()){
                partition->linkageRelays.push_back(x["relays"][i].i());
                i++;
            }
            i=0;
            while(i<x["transmitters"].size()){
                partition->linkageTransmitters.push_back(x["transmitters"][i].i());
                i++;
            }
            i=0;
            while(i<x["ipcs"].size()){
                partition->linkageIPCs.push_back(x["ipcs"][i].i());
                i++;
            }
            partition->autoArmingEnable=x["armingE"].b();
            partition->autoDisarmingEnable=x["disarmingE"].b();
            partition->lateWarningEnable=x["lateE"].b();
            partition->holidayEnable=x["holidayE"].b();
            partition->weekendsExceptEnable=x["weekE"].b();
            partition->autoArmAndDisarmSoundPromotSingle=x["singleE"].b();
            partition->mandatoryArmEnabled=x["mandatoryE"].b();
            strcpy(partition->autoArming,string(x["arming"].s()).c_str());
            strcpy(partition->autoDisarming,string(x["disarming"].s()).c_str());
            strcpy(partition->lateWarning,string(x["late"].s()).c_str());
            i=0;
            while(i<x["week"].size()){
                partition->WeekCfg.push_back(x["week"][i].s());
                i++;
            }
            int s1=x["holiday"].size();
            if(s1>0){
                int j=0;

                partition->HolidayCfg=new holiday();
                holiday *curr1=partition->HolidayCfg;
                holiday *prev1=partition->HolidayCfg;
                while(j<s1){
                    if(!curr1){
                        curr1=new holiday();
                        prev1->next=curr1;
                        prev1=curr1;
                    }
                    
                    curr1->start= x["holiday"][j]["start"].s();
                    curr1->end= x["holiday"][j]["end"].s();
                    j++;
                    curr1=curr1->next;
                }
            }
            test=UPDATE_PARTITION_PARAM(serial,user_session,partition,resp);
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = test;
                response["output"] = string(resp);
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    }); 
    CROW_ROUTE(app, "/cmd-partition")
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
            DEV_PARTITION_STATUS *partition=new DEV_PARTITION_STATUS();
            int size=x["id"].size();
            if(size>1){
                int i=0;
                DEV_PARTITION_STATUS *current,*prev;
                current=partition;
                prev=partition;
                while(i<size){
                    if(!current){
                        current=new DEV_PARTITION_STATUS();
                        prev->next=current;
                        prev=prev->next;
                    }
                    current->id=x["id"][i].i();
                    strcpy(current->arming,string(x["cmd"].s()).c_str());
                    i++;
                    current=current->next;
                }
            
            }
            else if(size==1){
                partition->id=x["id"][0].i();
                strcpy(partition->arming,string(x["cmd"].s()).c_str());
            }
            
            test=CMD_PARTITION(serial,user_session,partition,resp);
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = test;
                response["output"] = string(resp);
                if(test==2) response["output"]=partition->arming;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    }); 
    CROW_ROUTE(app, "/clear-partition")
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
            DEV_PARTITION_STATUS *partition=new DEV_PARTITION_STATUS();
            int size=x["id"].size();
            if(size>1){
                int i=0;
                DEV_PARTITION_STATUS *current,*prev;
                current=partition;
                prev=partition;
                while(i<size){
                    if(!current){
                        current=new DEV_PARTITION_STATUS();
                        prev->next=current;
                        prev=prev->next;
                    }
                    current->id=x["id"][i].i();
                    i++;
                    current=current->next;
                }
            
            }
            else{
                partition->id=x["id"].i();
            }
            
            test=CLEAR_PARTITIONS_ALARMS(serial,user_session,partition,resp);
            if(test>=0){
                
                crow::json::wvalue response;
                response["status"] = test;
                response["output"] = string(resp);
                if(test==2) response["output"]=partition->arming;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = string(resp);
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    }); 
}