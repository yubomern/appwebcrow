#ifndef DBtables_HANDLER_H
#define DBtables_HANDLER_H
using namespace std;
#include "../handlers/session.h"
#include "../models/DBtables.h"
#include "../routes/gui_user.h"
class DBtables_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void DBtables_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !DBtables_HANDLER