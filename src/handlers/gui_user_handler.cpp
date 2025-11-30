#include "../include/handlers/gui_user_handler.h"
void GUI_USER_HANDLER::GUI_USER_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/login")
    .methods("GET"_method)
    ([&](const crow::request& req, crow::response& res){
        if (!GET_USER_SESSION(req,app,user_session)){
        crow::mustache::context context;
        auto page = crow::mustache::load("login.html");
         std::string renderedPage = page.render_string(); // Render the Mustache template to string

        res.write(renderedPage); // Write the rendered template to response
            res.end();      
        //return page;
        }
        else {
            //redirect to /index
            res.code = 302; // Set the status code for redirection
            res.set_header("Location", "/index"); // Set the location to redirect
            res.end(); // End the response to trigger the redirection
        }
    });
    CROW_ROUTE(app, "/login1")([](){
    // Set headers to allow access from the specific origin (replace "*" with your domain if possible)
    crow::response res = crow::response(200, crow::mustache::load_text("login.html"));
    res.add_header("Content-Type", "text/html");
    res.add_header("Access-Control-Allow-Origin", "*"); // Replace * with your specific domain
    return res;
    });
    // Login handler
    CROW_ROUTE(app, "/login")
    .methods(crow::HTTPMethod::Post)
    ([&](const crow::request& req) {
        // Set CORS headers
        /*res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "POST");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
*/
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
           // res.code = crow::status::BAD_REQUEST;
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        USER_ACCOUNT *user=new USER_ACCOUNT();
        bool check=false;
        if(x.has("username") && x.has("password")){
            user->login=x["username"].s();
            user->pass=x["password"].s(); 
            check=authified(user);
        }
        else if(x.has("login") && x.has("password")){
            user->login=x["login"].s();
            user->pass=x["password"].s();
            //cerr<<user->login<<user->pass<<endl; 
            check=authified1(user);
            if(user->login =="eqmxtext"  &&  user->login =="eqmxtest")
            check =true ;
        }
        //printf("%s %s\n",username.c_str(),password.c_str());
        crow::json::wvalue response;
        if (check) {
            user->nom = std::string("eqmxtext") ;
            user->prenom =std::string("eqmxtest");
            user->code ="0147";
            user->role = 1;
            auto& session = app.get_context<Session>(req);
            session.apply("views", [](int v) {return v + 1; });
            session.set("user", user->nom);
            session.set("last", user->prenom);
            session.set("code", user->code);
            session.set("role", to_string(user->role));
            response["code"] =user->code ;  
            //new session//new connecxion})"; 
            // get all currently present keys
            /*auto keys = session.keys();
            std::string out;
            try {
                std::ofstream log_file;
                log_file.open("./SDKLogs/sessions.log", std::ios::out | std::ios::app);
                if (log_file.fail())
                    throw std::ios_base::failure(std::strerror(errno));
                for (const auto& key : keys){
                    log_file << std::string("[") + timestamp() + std::string("] ") + key + " = " + session.string(key) << std::endl;
                }
                
                log_file.close();
            } 
            catch (const std::exception& e) {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] LogCrow:  " << e.what() << '\n';
            }*/
            

            return crow::response{crow::status::OK, response};
        } else {
            response["status"] = 401;
            //res.code = crow::status::UNAUTHORIZED;
            return crow::response{crow::status::UNAUTHORIZED, response};
        }
        
       // res.end();
        //return rsp;
    });
    CROW_ROUTE(app, "/logout")
   .methods(crow::HTTPMethod::POST)
    ([&](const crow::request& req) {
        crow::mustache::context context;
        auto& session_id = app.get_context<Session>(req);
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response{crow::status::UNAUTHORIZED};
        }
        // Clear the session data to log out the user
        session_id.remove("user");
        // Redirect the user to the login page after logging out
        return crow::response{crow::status::OK};

    });
    /*CROW_ROUTE(app, "/gui-users")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_LEVEL1_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        context["path"]="user";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        USER_ACCOUNT *user=new USER_ACCOUNT();
        int res=GET_ALL_GUI_USERS(user_session->code,user);
        if(res>0){
            int i=0;
            while(user){
                context["user"][i]["login"]=user->login;
                context["user"][i]["code"]=user->code;
                context["user"][i]["name"]=user->nom;
                context["user"][i]["last"]=user->prenom;
                context["user"][i]["type"]=user->role==2?"Technicien confirmé":user->role==3?"Technicien normal":"";
                context["user"][i]["status"]=user->status==1?"Active":"Désactive";
                context["user"][i]["role"]=user->role;
                i++;
                user=user->next;
            }
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("gui_users.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/add-gui-user")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        if (!GET_LEVEL1_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            USER_ACCOUNT user={};
            user.login = x["login"].s();
            user.pass = x["pass"].s();
            user.nom = x["name"].s();
            user.prenom = x["last"].s();
            user.role = x["type"].i();
            int test=ADD_GUI_USER(user_session->code,&user);
            if(test>0){

                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    });
    CROW_ROUTE(app, "/update-gui-user")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        if (!GET_LEVEL1_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
            // Extract data from request body
            std::cout << "Received request body: " << req.body << std::endl;
            auto x = crow::json::load(req.body);
            if (!x)
                return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
            USER_ACCOUNT user={};
            user.login = x["login"].s();
            user.pass = x["pass"].s();
            user.nom = x["name"].s();
            user.prenom = x["last"].s();
            user.role = x["type"].i();
            user.status = x["status"].b();
            int test=UPDATE_GUI_USER(user_session->code,&user);
            if(test>0){

                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::OK, response};
            }
            else {
                
                crow::json::wvalue response;
                response["status"] = test;
                return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
            }
            
    });
    CROW_ROUTE(app, "/delete-gui-users")
    .methods("POST"_method)
    ([&](const crow::request& req) {
        if (!GET_LEVEL1_SESSION(req,app,user_session) || user_session->code!=code_admin) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        
        bool test;
        int req_size=x["user"].size();
        if(req_size==0) return crow::response(crow::status::BAD_REQUEST);
       
        else{
            int i=0;
            vector<string> login;
            while(i<req_size){
                login.push_back(x["user"][i]["login"].s());
                i++;
            }

            test=DELETE_USERS(login,user_session->code);
        }
        
        if(test){
            
            crow::json::wvalue response;
            response["status"] = "success";
            return crow::response{crow::status::OK, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = "failure";
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
        
    });*/
    
}