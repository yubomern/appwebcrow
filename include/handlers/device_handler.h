#ifndef DEVICE_HANDLER_H
#define DEVICE_HANDLER_H
using namespace std;
#include "../routes/device.h"
#include "../handlers/session.h"
class DEVICE_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void DEVICE_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !DEVICE_HANDLER_H
