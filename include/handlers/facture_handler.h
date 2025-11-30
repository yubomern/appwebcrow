#ifndef FACTURE_HANDLER_H
#define FACTURE_HANDLER_H
using namespace std;
#include "../routes/facture.h"
#include "../handlers/session.h"
class FACTURE_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void FACTURE_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !FACTURE_HANDLER
