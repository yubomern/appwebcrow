#include "../include/handlers/session.h"
void CustomLogger::log(std::string message, crow::LogLevel level) {
    try {
        std::ofstream log_file;
        log_file.open("./SDKLogs/crow.log", std::ios::out | std::ios::app);
        if (log_file.fail())
        throw std::ios_base::failure(std::strerror(errno));
        std::string prefix="";
        switch (level) {
            case crow::LogLevel::Debug:
                return;
            case crow::LogLevel::Info:
                prefix = "INFO ";
               // break;
                return;
            case crow::LogLevel::Warning:
                prefix = "WARNING ";
                //break;
                return;
            case crow::LogLevel::Error:
                prefix = "ERROR     ";
                break;
            case crow::LogLevel::Critical:
                prefix = "CRITICAL      ";
                break;
        }
        log_file << std::string("[") + timestamp() + std::string("] [") + prefix + std::string("]") + message << std::endl;
        log_file.close();
    } catch (const std::exception& e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] LogCrow:  " << e.what() << '\n';
    }
}
std::string CustomLogger::timestamp()
        {
            char date[32];
            time_t t = time(0);
            tm my_tm;
            #if defined(_MSC_VER) || defined(__MINGW32__)
            #ifdef CROW_USE_LOCALTIMEZONE
                        localtime_s(&my_tm, &t);
            #else
                        gmtime_s(&my_tm, &t);
            #endif
            #else
            #ifdef CROW_USE_LOCALTIMEZONE
                        localtime_r(&t, &my_tm);
            #else
                        gmtime_r(&t, &my_tm);
            #endif
            #endif
            size_t sz = strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", &my_tm);
            return std::string(date, date + sz);
}
bool CustomSession::GET_USER_SESSION(const crow::request& req,crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler> &app,SESSION *user_session){
    auto& session = app.get_context<CustomSession::Session>(req);
    auto name = session.get<std::string>("user","_NOT_FOUND_");
    auto code = session.get<std::string>("code","_NOT_FOUND_");
    auto lastname = session.get<std::string>("last","_NOT_FOUND_");
    auto role = session.get<std::string>("role","_NOT_FOUND_");
    if(name=="_NOT_FOUND_" || lastname=="_NOT_FOUND_" || code=="_NOT_FOUND_" || role=="_NOT_FOUND_"  ) return false;
    user_session->code=code;
    user_session->name=name;
    user_session->lastname=lastname;
    user_session->role=stoi(role);
    return true;
}
bool CustomSession::GET_LEVEL1_SESSION(const crow::request& req,crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler> &app,SESSION *user_session){
    auto& session = app.get_context<CustomSession::Session>(req);
    auto name = session.get<std::string>("user","_NOT_FOUND_");
    auto code = session.get<std::string>("code","_NOT_FOUND_");
    auto lastname = session.get<std::string>("last","_NOT_FOUND_");
    auto role = session.get<std::string>("role","_NOT_FOUND_");
    if(name=="_NOT_FOUND_" || lastname=="_NOT_FOUND_" || code=="_NOT_FOUND_" || role=="_NOT_FOUND_"  ) return false;
    user_session->code=code;
    user_session->name=name;
    user_session->lastname=lastname;
    user_session->role=stoi(role);
    if(user_session->role!=1) return false;
    return true;
}

bool CustomSession::GET_LEVEL2_SESSION(const crow::request& req,crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler> &app,SESSION *user_session){
    auto& session = app.get_context<CustomSession::Session>(req);
    auto name = session.get<std::string>("user","_NOT_FOUND_");
    auto code = session.get<std::string>("code","_NOT_FOUND_");
    auto lastname = session.get<std::string>("last","_NOT_FOUND_");
    auto role = session.get<std::string>("role","_NOT_FOUND_");
    if(name=="_NOT_FOUND_" || lastname=="_NOT_FOUND_" || code=="_NOT_FOUND_" || role=="_NOT_FOUND_"  ) return false;
    user_session->code=code;
    user_session->name=name;
    user_session->lastname=lastname;
    user_session->role=stoi(role);
    if(user_session->role>2) return false;
    return true;
}

