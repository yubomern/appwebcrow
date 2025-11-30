#ifndef NETWORK_HANDLER
#define NETWORK_HANDLER_H
using namespace std;
#include "../routes/network.h"
#include "../handlers/session.h"
class NETWORK_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void NETWORK_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !NETWORK_HANDLER_H