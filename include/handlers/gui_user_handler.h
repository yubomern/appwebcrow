#ifndef GUI_USER_HANDLER
#define GUI_USER_HANDLER_H
using namespace std;
#include "../routes/gui_user.h"
#include "../handlers/session.h"
class GUI_USER_HANDLER : public CustomSession{
    public:
    //crow::App<crow::CookieParser, Session> app;
    void GUI_USER_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app);
};
#endif // !GUI_USER_HANDLER_H