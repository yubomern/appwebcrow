#ifndef USER_HANDLER
#define USER_HANDLER_H
using namespace std;
#include "../routes/user.h"
#include "../handlers/session.h"
class USER_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void USER_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !USER_HANDLER_H