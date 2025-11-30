#ifndef ZONE_HANDLER
#define ZONE_HANDLER_H
using namespace std;
#include "../routes/zone.h"
#include "../handlers/session.h"
class ZONE_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void ZONE_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !ZONE_HANDLER_H