#include "../include/handlers/user_handler.h"
void USER_HANDLER::USER_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/users")([&](const crow::request& req){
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
            auto page = crow::mustache::load("user.html");
            return page.render(context);
    });
    CROW_ROUTE(app, "/users")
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
        DEV_USER *user=new DEV_USER();
        int test=GET_USERS_PARAM(serial,user_session,user);
        if(test==2){
            
            
            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            if(user->userID==-1){
                param["status"] = 3;
                return crow::response{crow::status::OK,param};
            }
            param["status"] = test;
            int i=0;
            while(user){
            param[i]["id"]=user->userID;
            param[i]["no"]=user->userNo;
            param[i]["name"]=user->userName;
            
            
            param[i]["single"]=user->singleKeypadEnable;
            param[i]["keypad"]=user->invalidkeypadPassword;
            param[i]["duress"]=user->invalidDuressPassword;
            param[i]["operate"]=user->userOperateType;
            param[i]["enabled"]=user->enabled;
            param[i]["tag"]=user->tag_name;
            param[i]["keyfob"]=user->keyfob_name;
            if(user->perm){
                param[i]["local"]=user->perm->local;
                param[i]["remote"]=user->perm->remote;
                param[i]["type"]=user->perm->subUserType;
                param[i]["level"]=user->perm->userType;
                param[i]["perm"]["logsView"]=user->perm->logsView;
                param[i]["perm"]["parameterCfg"]=user->perm->parameterCfg;
                param[i]["perm"]["restartShutdown"]=user->perm->restartShutdown;
                param[i]["perm"]["upgrade"]=user->perm->upgrade;
                param[i]["perm"]["remoteArm"]=user->perm->remoteArm;
                param[i]["perm"]["localArm"]=user->perm->localArm;
                param[i]["perm"]["remoteDisarm"]=user->perm->remoteDisarm;
                param[i]["perm"]["localDisarm"]=user->perm->localDisarm;
                param[i]["perm"]["clearAlarm"]=user->perm->clearAlarm;
                param[i]["perm"]["zoneBypass"]=user->perm->zoneBypass;
                param[i]["perm"]["zoneBypassRecover"]=user->perm->zoneBypassRecover;
                param[i]["perm"]["remoteAutomatisation"]=user->perm->remoteAutomatisation;
                param[i]["perm"]["localAutomatisation"]=user->perm->localAutomatisation;
                param[i]["perm"]["subSysManagement"]=user->perm->subSysManagement;
                param[i]["perm"]["ptz"]=user->perm->ptz;
                param[i]["supportLinkageSubSystemList"]=user->perm->supportLinkageSubSystemList;
                param[i]["subSystem"]=user->perm->subSystem;
                param[i]["local_supportLinkageSubSystemList"]=user->perm->local_supportLinkageSubSystemList;
                param[i]["local_subSystem"]=user->perm->local_subSystem;
            }
            user=user->next_user;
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
    CROW_ROUTE(app, "/update-user")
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
        DEV_USER *user=new DEV_USER();
        user->userID=x["id"].i();
        strcpy(user->userName,string(x["name"].s()).c_str());
        user->enabled=x["enabled"].i();
        user->userOperateType=x["operate"].i();
        user->singleKeypadEnable=x["single"].i();
        if(x.has("keypad"))
            strcpy(user->keypadPassword,string(x["keypad"].s()).c_str());
        if(x.has("duress"))
            strcpy(user->duressPassword,string(x["duress"].s()).c_str());
        int i;
        
        i=0;
        while(i<x["keyfob"].size()){
        user->keyfob.push_back(x["keyfob"][i].i());
        i++;
        }
        
        i=0;
        while(i<x["tag"].size()){
        user->tag.push_back(x["tag"][i].i());
        i++;
        }
        
        
        
        test=UPDATE_USER_PARAM(serial,user_session,user,resp);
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
    CROW_ROUTE(app, "/delete-user")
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
        DEV_USER *user=new DEV_USER();
        test=DELETE_USER(serial,user_session,id,resp);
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
    CROW_ROUTE(app, "/add-user")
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
        DEV_USER *user=new DEV_USER();
        strcpy(user->userName,string(x["name"].s()).c_str());
        if(x.has("keypad"))
            strcpy(user->keypadPassword,string(x["keypad"].s()).c_str());
        if(x.has("duress"))
            strcpy(user->duressPassword,string(x["duress"].s()).c_str());
        user->singleKeypadEnable=x["single"].i();
        user->userOperateType=2;
        
        test=ADD_USER(serial,user_session,user,resp);
        if(test==2){
            test=GET_USER_PARAM(serial,user_session,user);
            if(test==2){
            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            param["status"] = test;
            int i=0;
            param[i]["id"]=user->userID;
            param[i]["no"]=user->userNo;
            param[i]["name"]=user->userName;
            
            
            param[i]["single"]=user->singleKeypadEnable;
            param[i]["keypad"]=user->invalidkeypadPassword;
            param[i]["duress"]=user->invalidDuressPassword;
            param[i]["operate"]=user->userOperateType;
            param[i]["enabled"]=user->enabled;
            param[i]["tag"]=user->tag;
            param[i]["keyfob"]=user->keyfob;
            if(user->perm){
                param[i]["local"]=user->perm->local;
                param[i]["remote"]=user->perm->remote;
                param[i]["type"]=user->perm->subUserType;
                param[i]["level"]=user->perm->userType;
                param[i]["perm"]["logsView"]=user->perm->logsView;
                param[i]["perm"]["parameterCfg"]=user->perm->parameterCfg;
                param[i]["perm"]["restartShutdown"]=user->perm->restartShutdown;
                param[i]["perm"]["upgrade"]=user->perm->upgrade;
                param[i]["perm"]["remoteArm"]=user->perm->remoteArm;
                param[i]["perm"]["localArm"]=user->perm->localArm;
                param[i]["perm"]["remoteDisarm"]=user->perm->remoteDisarm;
                param[i]["perm"]["localDisarm"]=user->perm->localDisarm;
                param[i]["perm"]["clearAlarm"]=user->perm->clearAlarm;
                param[i]["perm"]["zoneBypass"]=user->perm->zoneBypass;
                param[i]["perm"]["zoneBypassRecover"]=user->perm->zoneBypassRecover;
                param[i]["perm"]["remoteAutomatisation"]=user->perm->remoteAutomatisation;
                param[i]["perm"]["localAutomatisation"]=user->perm->localAutomatisation;
                param[i]["perm"]["subSysManagement"]=user->perm->subSysManagement;
                param[i]["perm"]["ptz"]=user->perm->ptz;
                param[i]["supportLinkageSubSystemList"]=user->perm->supportLinkageSubSystemList;
                param[i]["subSystem"]=user->perm->subSystem;
                param[i]["local_supportLinkageSubSystemList"]=user->perm->local_supportLinkageSubSystemList;
                param[i]["local_subSystem"]=user->perm->local_subSystem;
            }
            return crow::response{crow::status::OK,param};
            }
        }
        if(test>=0){
            
            crow::json::wvalue response;
            response["status"] = string(resp);
            response["output"] = test;
            return crow::response{crow::status::OK, response};
        }
            
        crow::json::wvalue response;
        response["status"] = string(resp);
        return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        
            
    });
    CROW_ROUTE(app, "/update-user-perm")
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
        DEV_USER_PERM *perm=new DEV_USER_PERM();
        perm->userID=x["id"].i();
        strcpy(perm->userType,string(x["type"].s()).c_str());
        strcpy(perm->subUserType,string(x["subtype"].s()).c_str());
        perm->remote=x["remote"].i();
        perm->local=x["local"].i();
        perm->logsView=x["perm"]["logsView"].b();
        perm->parameterCfg=x["perm"]["parameterCfg"].b();
        perm->restartShutdown=x["perm"]["restartShutdown"].b();
        perm->upgrade=x["perm"]["upgrade"].b();
        perm->remoteArm=x["perm"]["remoteArm"].b();
        perm->localArm=x["perm"]["localArm"].b();
        perm->remoteDisarm=x["perm"]["remoteDisarm"].b();
        perm->localDisarm=x["perm"]["localDisarm"].b();
        perm->clearAlarm=x["perm"]["clearAlarm"].b();
        perm->zoneBypass=x["perm"]["zoneBypass"].b();
        perm->zoneBypassRecover=x["perm"]["zoneBypassRecover"].b();
        perm->remoteAutomatisation=x["perm"]["remoteAutomatisation"].b();
        perm->localAutomatisation=x["perm"]["localAutomatisation"].b();
        perm->subSysManagement=x["perm"]["subSysManagement"].b();
        perm->ptz=x["perm"]["ptz"].b();
        int i=0;
        if(perm->remote==1){
        while(i<x["subSys"].size() && x["subSys"][i]!=-1 ){
            perm->subSystem.push_back(x["subSys"][i].i());
            i++;
        }
        }
        i=0;
        if(perm->local==1){
        while(i<x["subSys"].size() && x["subSys"][i]!=-1 ){
            perm->local_subSystem.push_back(x["subSys"][i].i());
            i++;
        }
        }
        
        test=UPDATE_USER_PERM(serial,user_session,perm,resp);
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