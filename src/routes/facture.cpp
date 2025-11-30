#include "../include/routes/facture.h"
#include "../include/models/facture.h"
using namespace std;
extern Device *head;
int GET_FACTURES(AXPRO_FACTURE *axpro){
    AXPRO_FACTURE *current,*prev;
    current=axpro;
    prev=axpro;
    std::unique_ptr<sql::Connection> con;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    string sqlQuery;
    sqlQuery = "SELECT ID_code_Appareil,ID_Client FROM `EQUIPEMENT` WHERE Type_Appareil='AX PRO'";
   
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    int rowCount = res->rowsCount();
    string axpro_serial="";
    string id_client="";
    bool change;
    while (res->next()) {
        if(!current){
            current=new AXPRO_FACTURE();
            prev->next=current;
            prev=prev->next;
        } 
        current->serial = res->getString(1);
        current->id_client= res->getString(2);
        Device *dev=searchDevice(head,current->serial.c_str());
        if(dev){
            current->status="online";
            current->detectors=new DETECTOR_FACTURE();
            if(!DB_INSERT_DETECTORS_FACTURE(dev,current->detectors)) return -1;
        }
        else  current->status="offline";
        // check if detectector exist 
        sqlQuery = "SELECT ID_Client FROM `fiche_technique` WHERE device_serial ='"+current->serial+"'";
        bool test=false;
        std::unique_ptr<sql::Statement> stmt(con->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
        if (res->next()) {
            test=true;
            id_client=res->getString(1);

        }
        
        if(!test){
            /// insert new detector info in DB
            sqlQuery= "INSERT INTO `fiche_technique` (ID_Client,device_type,device_serial,\
            status,date_install,last_update)\
            VALUES (?,?,?,?,CURRENT_TIMESTAMP,CURRENT_TIMESTAMP)";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,current->id_client);
            pstmt->setString(2,"AXPRO");
            pstmt->setString(3,current->serial);
            pstmt->setString(4,current->status);
            pstmt->execute();
        }
        else{
            //update
            change=false;
            if(current->id_client!=id_client) change=true;
            sqlQuery= "UPDATE `fiche_technique` SET ID_Client=?,\
            status=?";
            sqlQuery+=change?" ,date_install=CURRENT_TIMESTAMP":"";
            sqlQuery+=" ,last_update=CURRENT_TIMESTAMP WHERE device_serial =? ";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,current->id_client);
   
            pstmt->setString(2,current->status);
          
            pstmt->setString(3,current->serial);
            pstmt->execute();
        }
        //get update data install
        sqlQuery = "SELECT date_install,last_update FROM `fiche_technique` WHERE device_serial ='"+current->serial+"'";
        std::unique_ptr<sql::Statement> stmt1(con->createStatement());
        std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery));
        if (res1->next()) {
            current->install_date=res1->getString(1);
            current->update=res1->getString(2);
        }
        current=current->next;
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
int GET_CLIENT_FACTURE(AXPRO_FACTURE *axpro){
    AXPRO_FACTURE *current,*prev;
    current=axpro;
    prev=axpro;
    std::unique_ptr<sql::Connection> con;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    string sqlQuery;
    sqlQuery = "SELECT ID_code_Appareil FROM `EQUIPEMENT` WHERE Type_Appareil='AX PRO' AND ID_Client='"+axpro->id_client+"'";
   
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    int rowCount = res->rowsCount();
    string axpro_serial="";
    string id_client="";
    bool change;
    while (res->next()) {
        if(!current){
            current=new AXPRO_FACTURE();
            prev->next=current;
            prev=prev->next;
        } 
        current->serial = res->getString(1);
        //current->id_client= res->getString(2);
        current->id_client= axpro->id_client;
        Device *dev=searchDevice(head,current->serial.c_str());
        if(dev){
            current->status="online";
            current->detectors=new DETECTOR_FACTURE();
            if(!DB_INSERT_DETECTORS_FACTURE(dev,current->detectors)) return -1;
        }
        else  current->status="offline";
        // check if axpro exist 
        sqlQuery = "SELECT ID_Client FROM `fiche_technique` WHERE device_serial ='"+current->serial+"'";
        bool test=false;
        std::unique_ptr<sql::Statement> stmt(con->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
        if (res->next()) {
            test=true;
            id_client=res->getString(1);

        }
        
        if(!test){
            /// insert new detector info in DB
            sqlQuery= "INSERT INTO `fiche_technique` (ID_Client,device_type,device_serial,\
            status,date_install,last_update)\
            VALUES (?,?,?,?,CURRENT_TIMESTAMP,CURRENT_TIMESTAMP)";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,current->id_client);
            pstmt->setString(2,"AXPRO");
            pstmt->setString(3,current->serial);
            pstmt->setString(4,current->status);
            pstmt->execute();
        }
        else{
            //update
            change=false;
            if(current->id_client!=id_client) change=true;
            sqlQuery= "UPDATE `fiche_technique` SET ID_Client=?,\
            status=?";
            sqlQuery+=change?" ,date_install=CURRENT_TIMESTAMP":"";
            sqlQuery+=" ,last_update=CURRENT_TIMESTAMP WHERE device_serial =? ";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,current->id_client);
   
            pstmt->setString(2,current->status);
          
            pstmt->setString(3,current->serial);
            pstmt->execute();
        }
        //get update data install
        sqlQuery = "SELECT date_install,last_update FROM `fiche_technique` WHERE device_serial ='"+current->serial+"'";
        std::unique_ptr<sql::Statement> stmt1(con->createStatement());
        std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery));
        if (res1->next()) {
            current->install_date=res1->getString(1);
            current->update=res1->getString(2);
        }
        current=current->next;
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