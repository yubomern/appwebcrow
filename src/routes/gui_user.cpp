#include "../include/routes/gui_user.h"
bool  authified(USER_ACCOUNT *user){
    std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            // /check if hik info exist exist 
            
            sqlQuery = "SELECT ID_Client,role,nom,prenom FROM `user_gui_axpro` WHERE login ='"+user->login+"' AND password='"+user->pass+"' AND status=1";
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            if(res->rowsCount()==0) return false;

            while (res->next()) {
                user->code=res->getString(1);
                user->role=res->getInt(2);
                user->nom=res->getString(3);
                user->prenom=res->getString(4);
                con->close();
                return true;
            }
            /*sqlQuery = "SELECT firstName,lastName FROM `customer` WHERE code ='"+user->code+"'";
            stmt.reset(con->createStatement());
            res.reset(stmt->executeQuery(sqlQuery));
            printf("test %d\n",res->rowsCount());
            if(res->rowsCount()==0) return false;

            while (res->next()) {
                user->nom=res->getString(1);
                user->prenom=res->getString(2);
                
                return true;
            }*/
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          
        }
    return false;
}
bool  authified1(USER_ACCOUNT *user){
    std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB1);
            string sqlQuery;
            
            // /check if hik info exist exist 
            
            sqlQuery = "SELECT type,lastname,firstname,codetech FROM `users` WHERE login ='"+user->login+"' AND password='"+user->pass+"'";
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            if(res->rowsCount()==0) return false;

            while (res->next()) {
               
                user->role=res->getInt(1);
                user->nom=res->getString(2);
                user->prenom=res->getString(3);
                if(user->role==0)
                user->code=code_admin;
                else
                user->code=res->getString(4);
                con->close();
                return true;
            }
            /*sqlQuery = "SELECT firstName,lastName FROM `customer` WHERE code ='"+user->code+"'";
            stmt.reset(con->createStatement());
            res.reset(stmt->executeQuery(sqlQuery));
            printf("test %d\n",res->rowsCount());
            if(res->rowsCount()==0) return false;

            while (res->next()) {
                user->nom=res->getString(1);
                user->prenom=res->getString(2);
                
                return true;
            }*/
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          
        }
    return false;
}
int GET_ALL_GUI_USERS(const string code,USER_ACCOUNT *user){
    if(code!=code_admin) return -1;
    std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            // check if hik info exist exist 
            sqlQuery = "SELECT nom,prenom,ID_Client,login,status,role FROM `user_gui_axpro` WHERE role=2 OR role=3";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            int rowCount = res->rowsCount();
            USER_ACCOUNT *ptr=user;
            USER_ACCOUNT *prev=user;
            while (res->next()) {
                if(!ptr){
                    ptr=new USER_ACCOUNT();
                    prev->next=ptr;
                    prev=prev->next;
                }
                ptr->nom=res->getString(1);
                ptr->prenom=res->getString(2);
                ptr->code=res->getString(3);
                ptr->login=res->getString(4);
                ptr->status=res->getInt(5);
                ptr->role=res->getInt(6);
                ptr=ptr->next;
            }
            con->close();
            return rowCount;
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        
    }
    return -1;
}


int ADD_GUI_USER(const string code,USER_ACCOUNT *user){
    if(code!=code_admin) return -1;
    std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            // /check if client code exist in customer table
            /*sqlQuery = "SELECT 1 FROM `customer` WHERE code='"+user->code+"'";
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            if(res->rowsCount()==0) return 3;*/
            
            //check ,if client code is taken
            sqlQuery = "SELECT 1 FROM `user_gui_axpro` WHERE login='"+user->login+"'";
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            if(res->rowsCount()!=0) return 1;
            sqlQuery = "INSERT INTO `user_gui_axpro` (ID_Client,login,password,role,nom,prenom,status) VALUES (?,?,?,?,?,?,?)";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1, code_admin);
            pstmt->setString(2,user->login);
            pstmt->setString(3,user->pass);
            pstmt->setInt(4,user->role);
            pstmt->setString(5,user->nom);
            pstmt->setString(6,user->prenom);
            pstmt->setInt(7,1);
            pstmt->execute();
            con->close();
            return 2;
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        
    }
    return -1;

}
int UPDATE_GUI_USER(const string code,USER_ACCOUNT *user){
    if(code!=code_admin) return -1;
    std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            sqlQuery = "UPDATE `user_gui_axpro` SET password=?,role=?,nom=?,prenom=?,status=? WHERE login='"+user->login+"'";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,user->pass);
            pstmt->setInt(2,user->role);
            pstmt->setString(3,user->nom);
            pstmt->setString(4,user->prenom);
            pstmt->setInt(5,user->status);
            pstmt->executeUpdate();
            con->close();
            return 1;
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        return -1;
    }
}
bool DELETE_USERS(vector<string> login,const string code){
    std::unique_ptr<sql::Connection> con;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    string sqlQuery;
    string logins="";
    int i=0;
    for(i=0; i <login.size()-1; i++) {
    logins+="?,"; 
    }
    logins+="?";
    sqlQuery = "DELETE FROM `user_gui_axpro` WHERE login in ("+logins+")";
    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
    for (int j = 0; j < login.size(); j++) {
    pstmt->setString(j + 1, login.at(j));
    }
    pstmt->executeUpdate();
    con->close();
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        return false;
    }
    return true;
}