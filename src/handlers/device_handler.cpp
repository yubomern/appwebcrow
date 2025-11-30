#include "../include/handlers/device_handler.h"
#include "../include/handlers/gui_user_handler.h"
void DEVICE_HANDLER::DEVICE_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
  CROW_ROUTE(app, "/all-device")
    .methods("GET"_method)
        ([&](const crow::request& req){
        crow::mustache::context context;
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        ALL_DEVICE *ptr=new ALL_DEVICE();
        int res=GET_ALL_DEVICE(ptr,user_session->code);
        
        if(res>0){
            int i=0;
            
            while(ptr){
                context["device"][i]["name"]=ptr->name;
                context["device"][i]["serial"]=ptr->serial;
                context["device"][i]["ver"]=ptr->ver;
                context["device"][i]["ip"]=ptr->ip;
                context["device"][i]["id"]=ptr->id;
                context["device"][i]["status"]=ptr->status;
                context["device"][i]["pass"]=ptr->pass;
                context["device"][i]["up"]=ptr->up;
                context["device"][i]["down"]=ptr->down;
                context["device"][i]["client"]=ptr->id_client;
                context["device"][i]["arming"]=ptr->arming;
                context["device"][i]["reg"]=ptr->reg;
                context["device"][i]["ftp"]=ptr->ftp;
                context["device"][i]["sip"]=ptr->sip;
                context["device"][i]["add"]=ptr->add;
                if(ptr->zone_count!=-1) context["device"][i]["zone"]=ptr->zone_count;
                ptr=ptr->next;
                i++;
            

            }
            
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("all-device.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/all-device-refresh")
    .methods("GET"_method)
    ([&](const crow::request& req){
        if (!GET_USER_SESSION(req,app,user_session)) {
        return crow::response{crow::status::UNAUTHORIZED};
        }
        crow::json::wvalue data;
        ALL_DEVICE *ptr=new ALL_DEVICE();
        int res=GET_ALL_DEVICE(ptr,user_session->code);
        if(res>0){
            int i=0;
            crow::json::wvalue device;
            while(ptr){
                
                device[i]["name"] = ptr->name;
                device[i]["serial"] = ptr->serial;
                device[i]["ver"] = ptr->ver;
                device[i]["ip"] = ptr->ip;
                device[i]["id"] = ptr->id;
                device[i]["status"] = ptr->status;
                device[i]["pass"] = ptr->pass;
                device[i]["up"] = ptr->up;
                device[i]["down"] = ptr->down;
                device[i]["client"] = ptr->id_client;
                device[i]["arming"]=ptr->arming;
                device[i]["reg"]=ptr->reg;
                device[i]["ftp"]=ptr->ftp;
                device[i]["sip"]=ptr->sip;
                device[i]["add"]=ptr->add;
                device[i]["zone"]=ptr->zone_count;
                ptr=ptr->next;
                i++;
            }
            return crow::response(crow::status::OK,device);
        }
        else if(res==0) return crow::response(crow::status::OK);
        else return crow::response(crow::status::INTERNAL_SERVER_ERROR);
        
    });
    CROW_ROUTE(app, "/online-device")
    .methods("GET"_method)
        ([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        DEV_ADD_REG_INFO *ptr=new DEV_ADD_REG_INFO();
        int i=0;
        if(GET_BASIC_INFO(ptr,user_session)){
            while(ptr){
               // printf("%d ii\n",i);
                context["device"][i]["serial"]=ptr->SerialNum;
                context["device"][i]["full"]=ptr->FullSerialNum;
                //context["device"][i]["in"]=ptr->totalAlarmIn;
                //context["device"][i]["out"]=ptr->totalAlarmOut;
                context["device"][i]["digit"]=ptr->maxDigitChannelNumbr;
                context["device"][i]["audio"]=ptr->two_wayAdudioChan;
                context["device"][i]["ver"]=ptr->SoftVer;
                context["device"][i]["sim"]=ptr->SIMCardPhoneNum;
                ptr=ptr->next;
                i++;
            }
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("online-device.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/")
    .methods("GET"_method)
        ([&](const crow::request& req, crow::response& res){
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");

        res.code = 200;
        if (!GET_USER_SESSION(req,app,user_session))
            res.redirect("/login");
        else if(user_session->code!=code_admin)
            res.redirect("/all-device");
        else
            res.redirect("/index");
        res.end();
    });

  
    //admin index
    CROW_ROUTE(app, "/index")
    .methods("GET"_method)
        ([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session) || user_session->code!=code_admin)  {
        // user is not 
        context["path"]="index";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        Device_DASHBOARD *dash=new Device_DASHBOARD();
        int count=GET_DASHBOARD_INFO(dash);
        if(count>0){
            context["count"]=count;
            int i=0;
            map<string,string>::iterator it;
            int size=dash->connected.size();
            context["countConn"]=size;
            it=dash->connected.begin();
            while(it!=dash->connected.end()){
                context["connected"][i]["serial"]=it->first;
                context["connected"][i]["client"]=it->second;
                i++;
                ++it;
            }
            i=0;
            size=dash->disconnected.size();
            context["countDis"]=size;
            it=dash->disconnected.begin();
            while(it!=dash->disconnected.end()){
                context["disconnected"][i]["serial"]=it->first;
                context["disconnected"][i]["client"]=it->second;
                i++;
                ++it;
            }
            i=0;
            size=dash->stock.size();
            context["countStock"]=size;
            while(i<size){
                context["stock"][i]["serial"]=dash->stock[i];
                i++;
            }
            it=dash->linked.begin();
            i=0;
            size=dash->linked.size();
            context["countlinked"]=size;
            while(it!=dash->linked.end()){
                context["linked"][i]["serial"]=it->first;
                context["linked"][i]["client"]=it->second;
                ++it;
                i++;
            }
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("index.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/index1")
    .methods("GET"_method)
        ([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session) || user_session->code!=code_admin)  {
        // user is not 
        context["path"]="index";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        Device_DASHBOARD *dash=new Device_DASHBOARD();
        int count=GET_DASHBOARD_INFO(dash);
        if(count>0){
            context["count"]=count;
            int i=0;
            map<string,string>::iterator it;
            int size=dash->connected.size();
            context["countConn"]=size;
            it=dash->connected.begin();
            while(it!=dash->connected.end()){
                context["connected"][i]["serial"]=it->first;
                context["connected"][i]["client"]=it->second;
                i++;
                ++it;
            }
            i=0;
            size=dash->disconnected.size();
            context["countDis"]=size;
            it=dash->disconnected.begin();
            while(it!=dash->disconnected.end()){
                context["disconnected"][i]["serial"]=it->first;
                context["disconnected"][i]["client"]=it->second;
                i++;
                ++it;
            }
            i=0;
            size=dash->stock.size();
            context["countStock"]=size;
            while(i<size){
                context["stock"][i]["serial"]=dash->stock[i];
                i++;
            }
            it=dash->linked.begin();
            i=0;
            size=dash->linked.size();
            context["countlinked"]=size;
            while(it!=dash->linked.end()){
                context["linked"][i]["serial"]=it->first;
                context["linked"][i]["client"]=it->second;
                ++it;
                i++;
            }
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("index1.html");
        return page.render(context);
    });
    /*CROW_ROUTE(app, "/add-device")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        
        if (!GET_LEVEL2_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            ALL_DEVICE device={};
            device.serial = x["serial"].s();
            device.id = x["id"].s();
            device.pass = x["pass"].s();
            device.id_client = x["client"].s();
            device.ftp = x["ftp"].s();
            int test=ADD_DEVICE(&device,user_session->code);
            if(test){

                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    });*/
    CROW_ROUTE(app, "/update-device")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        if (!GET_LEVEL2_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            ALL_DEVICE device={};
            device.serial = x["serial"].s();
            device.id = x["id"].s();
            device.pass = x["pass"].s();
            device.id_client = x["client"].s();
            device.ftp=x["ftp"].s();
            
            // Return response to client
            //printf("%s",device.pass.c_str());
            int test=UPDATE_DEVICE(&device,user_session);
            //printf("test %d\n",test);
          
            if(test){
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
        });
    /*CROW_ROUTE(app, "/delete-device")
    .methods("POST"_method)
    ([&](const crow::request& req) {
        
        
        if (!GET_LEVEL2_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        string serial = x["serial"].s();
        bool test=DELETE_DEVICE(serial,user_session);
        
        if(test){
            
            crow::json::wvalue response;
            response["status"] = "success";
            return crow::response{crow::status::OK, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = "failure";
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
        
    });
    CROW_ROUTE(app, "/delete-devices")
    .methods("POST"_method)
    ([&](const crow::request& req) {
        
        
        if (!GET_LEVEL2_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        
        bool test;
        int req_size=x["device"].size();
        if(req_size==0) return crow::response(crow::status::BAD_REQUEST);
        else if(req_size==1) test=DELETE_DEVICE(x["device"][0]["serial"].s(),user_session->code);
        else{
            int i=0;
            vector<string> serial;
            while(i<req_size){
                serial.push_back(x["device"][i]["serial"].s());
                i++;
            }

            test=DELETE_DEVICES(serial,user_session);
        }
        
        if(test){
            
            crow::json::wvalue response;
            response["status"] = "success";
            return crow::response{crow::status::OK, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = "failure";
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
        
    });*/
    CROW_ROUTE(app, "/update-device-name")
        .methods("POST"_method)
        ([&](const crow::request& req) {
            
        
        if (!GET_LEVEL2_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            ALL_DEVICE device={};
            device.serial = x["serial"].s();
            device.name = x["name"].s();
            device.id_client=user_session->code;
            char *resp=new char[128];
            // Return response to client
            int test=UPDATE_DEVICE_NAME(&device,user_session, resp);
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
    
}