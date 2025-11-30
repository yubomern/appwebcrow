#ifndef SYSTEM_HANDLER
#define SYSTEM_HANDLER_H
using namespace std;
#include "../routes/system.h"
#include "../handlers/session.h"
class SYSTEM_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void SYSTEM_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !SYSTEM_HANDLER_H
