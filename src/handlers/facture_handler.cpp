#include "../include/handlers/facture_handler.h"
#include "../include/handlers/gui_user_handler.h"
void FACTURE_HANDLER::FACTURE_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/facture")
    .methods("GET"_method)
        ([&](const crow::request& req){
        crow::mustache::context context;
        
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        AXPRO_FACTURE *axpro=new AXPRO_FACTURE();
        int res=GET_FACTURES(axpro);
        
        if(res>0){
            int i=0;
            
            while(axpro){
                context["device"][i]["client"]=axpro->id_client;
                context["device"][i]["serial"]=axpro->serial;
                context["device"][i]["serial1"]="";
                context["device"][i]["status"]=axpro->status;
                context["device"][i]["date"]=axpro->install_date;
                context["device"][i]["date1"]=axpro->update;
                context["device"][i]["devType"]="AXPRO";
                context["device"][i]["detType"]="";
                i++;
                while(axpro->detectors){
                    context["device"][i]["client"]=axpro->id_client;
                    context["device"][i]["serial"]=axpro->detectors->serial;
                    context["device"][i]["serial1"]=axpro->serial;
                    context["device"][i]["status"]=axpro->detectors->status;
                    context["device"][i]["date"]=axpro->detectors->install_date;
                    context["device"][i]["date1"]=axpro->detectors->update;
                    context["device"][i]["devType"]="Détecteur";
                    context["device"][i]["detType"]=axpro->detectors->type;
                    i++;
                    axpro->detectors=axpro->detectors->next;
                }
                axpro=axpro->next;
                
            }
            
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("facture.html");
        return page.render(context);
    });
    //for crontab
    CROW_ROUTE(app, "/facture1")
    .methods("GET"_method)
        ([&](const crow::request& req){
        crow::mustache::context context;
        AXPRO_FACTURE *axpro=new AXPRO_FACTURE();
        int res=GET_FACTURES(axpro);
        if(res>0)
            return crow::response("succ");
        
        return crow::response("failed");
    });
    //for search bu client 
    CROW_ROUTE(app, "/facture2")
    ([&](const crow::request& req) {
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
      
        if (req.url_params.get("client") != nullptr){
            string client=req.url_params.get("client");
            AXPRO_FACTURE *axpro=new AXPRO_FACTURE();
            axpro->id_client=client;
            //cerr<<"client "<<client<<endl;
            int res=GET_CLIENT_FACTURE(axpro);
            if(res>0){
                crow::json::wvalue param;
                param["response"] = "OK";
                param["status"] = res;
                int i=0;
                while(axpro){
                    param["data"][i]["axpro"]["serial"]=axpro->serial;
                    param["data"][i]["axpro"]["status"]=axpro->status;
                    param["data"][i]["axpro"]["install"]=axpro->install_date;
                    param["data"][i]["axpro"]["update"]=axpro->update;
                    int j=0;
                    while(axpro->detectors){
                        param["data"][i]["axpro"]["detectors"][j]["serial"]=axpro->detectors->serial;
                        param["data"][i]["axpro"]["detectors"][j]["status"]=axpro->detectors->status;
                        param["data"][i]["axpro"]["detectors"][j]["type"]=axpro->detectors->type;
                        param["data"][i]["axpro"]["detectors"][j]["install"]=axpro->detectors->install_date;
                        param["data"][i]["axpro"]["detectors"][j]["update"]=axpro->detectors->update;
                        axpro->detectors=axpro->detectors->next;
                        j++;
                    }
                    axpro=axpro->next;
                    i++;

                }
                return crow::response{crow::status::OK,param};
            }
            else if(res==0){
                crow::json::wvalue param;
                param["response"] = "Device Not found";
                param["status"] = res;
                return crow::response{crow::status::OK,param};
            }
            return crow::response{crow::status::INTERNAL_SERVER_ERROR};
        }
        return crow::response{crow::status::BAD_REQUEST};
    });

}