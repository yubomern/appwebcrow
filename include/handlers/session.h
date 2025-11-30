#ifndef SESSION_H
#define SESSION_H
using namespace std;
#include "../models/cms.h"
#include "../crow.h"
#include "../crow/middlewares/session.h"
#include "../crow/mustache.h"
#include "../crow/middleware.h"
#include "crow/middlewares/cors.h"
typedef struct user_session{
    string name="";
    string lastname="";
    string code="";
    int role=0; //0:admin//1:tech normal//2:tech confirme//3:client
}SESSION;
class CustomLogger : public crow::ILogHandler {
 public:
    
    CustomLogger() {};
    void log(std::string message, crow::LogLevel level);
    
    
  private:
    static std::string timestamp();
    
};
class CustomSession{
    public:
        using Session = crow::SessionMiddleware<crow::InMemoryStore>;
        SESSION *user_session=new SESSION();
        
    public:
        bool GET_USER_SESSION(const crow::request& req,crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler> &app,SESSION *session);
        //for admin tasks
        bool GET_LEVEL1_SESSION(const crow::request& req,crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler> &app,SESSION *session);
        //for admin tech(confirmed) tasks
        bool GET_LEVEL2_SESSION(const crow::request& req,crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler> &app,SESSION *session);
};
#endif // !SESSION_H