#include "../include/handlers/DBtables_handler.h"
/* 

curl -i --header "Content-Type: application/json" --request POST --data '{"login":"admin","password":"3q?Z62"}' http://188.165.236.167:18080/UPDATE_DBtables

*/
void DBtables_HANDLER::DBtables_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/UPDATE_DBtables")
    .methods(crow::HTTPMethod::Post)
    ([&](const crow::request& req) {
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST);
        
        int s=x.size();
        if((s==2 || s==3) && x.has("login") && x.has("password")){
            USER_ACCOUNT *user=new USER_ACCOUNT();
            user->login=x["login"].s();
            user->pass=x["password"].s();
            bool check=authified1(user);
            if(!check || user->code!=code_admin)
                return crow::response(crow::status::UNAUTHORIZED);
            int res=0;
            if(x.has("serial")){
                res=DB_UPDATE_ALL_TABLES(x["serial"].s());
                crow::json::wvalue response;
                if(res==0){
                    response["Response"] = "Device not found";
                    return crow::response{crow::status::OK,response};
                }
                else if(res==1){
                    response["Response"] = "Device offline";
                    return crow::response{crow::status::OK,response};
                }
                else if(res==2){
                    response["Response"] = "ok";
                    return crow::response{crow::status::OK,response};
                }
                
            }
            else if(s==2){
                res=DB_UPDATE_ALL_TABLES();
                return crow::response(crow::status::OK);
            }
        }
        return crow::response(crow::status::BAD_REQUEST);
       
    });
}