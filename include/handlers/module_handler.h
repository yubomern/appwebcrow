#ifndef MODULE_HANDLER
#define MODULE_HANDLER_H
using namespace std;
#include "../routes/module.h"
#include "../handlers/session.h"
class MODULE_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void MODULE_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !MODULE_HANDLER_H