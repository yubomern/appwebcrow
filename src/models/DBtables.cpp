#include"../include/models/cms.h"
/// vector of connected devices id's
extern Device *head;
int DB_UPDATE_ALL_TABLES(){
    Device *ptr=head;
    while(ptr){
        initProcessDevice(ptr);
        ptr=ptr->next;
    }
    return 1;
}
int DB_UPDATE_ALL_TABLES(string serial){
    std::unique_ptr<sql::Connection> con;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    string sqlQuery;
    sqlQuery = "SELECT 1 FROM `EQUIPEMENT` WHERE ID_code_Appareil='"+serial+"'";
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    if(!res->next()){
        con->close();
        return 0;
    }
    con->close();

    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
        if (con) con->close();
        return -1;
    }
    Device *result=searchDevice(head,serial.c_str());
    if(result){
        initProcessDevice(result);
        return 2;
    }
    else return 1;
    
}