#ifndef PARTITION_HANDLER
#define PARTITION_HANDLER_H
using namespace std;
#include "../routes/partition.h"
#include "../handlers/session.h"
class PARTITION_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void PARTITION_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !PARTITION_HANDLER_H