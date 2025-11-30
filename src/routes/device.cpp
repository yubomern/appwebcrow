#include "../include/routes/device.h"
#include "../include/models/system.h"
#include "../include/models/partition.h"
#include "../include/models/zone.h"
using namespace std;
std::mutex mu1;
extern Device *head;
int GET_DASHBOARD_INFO(Device_DASHBOARD *dash){
    std::unique_ptr<sql::Connection> con;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    
    string sqlQuery = "SELECT ID_code_Appareil,ID_Client,reg_status FROM `EQUIPEMENT` WHERE Type_Appareil='AX PRO'";
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    int rowCount = res->rowsCount();
    while (res->next()) {
        Device *dev=searchDevice(head,res->getString(1).c_str());
        if(dev)
            dash->connected[res->getString(1)]=res->getString(2);
        else
            dash->disconnected[res->getString(1)]=res->getString(2);
        //En Stock
        if(res->getInt(3)==0)
            dash->stock.push_back(res->getString(1));
        else
        dash->linked[res->getString(1)]=res->getString(2);
        
    }
    con->close();
    return rowCount;   
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        return -1;
    }
}
bool GET_LOGIN(string serial,const user_session *login,Device *device){
    bool test=false;
    std::unique_ptr<sql::Connection> con;
    std::unique_ptr<sql::Connection> con1;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con1 = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    con1->setSchema(DB1);
    int result;
    string sqlQuery;
    string code=login->code;
    sqlQuery = "SELECT ID_Client FROM `EQUIPEMENT` WHERE ID_code_Appareil='"+serial+"'";
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    if(res->next()){
        if(code==code_admin)
            test=true;
        else if(login->role==3){
            //client mobile
            if(string(res->getString(1))==login->code)
                test=true;
        }
        else{
            //techicien//
            sqlQuery = "SELECT installateurCode FROM `customer` WHERE code='"+string(res->getString(1))+"'";
            std::unique_ptr<sql::Statement> stmt1(con1->createStatement());
            std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery));
            if(res1->next()){
                if(string(res1->getString(1))==code)
                    test=true;
            }
        }
    }
    con->close();
    con1->close();
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
     if (con1) con1->close();
        return false;
    }
    if(test){
        Device *result=searchDevice(head,serial.c_str());
        if(result){
            strcpy(device->ID_DB_EQUIPEMENT,result->ID_DB_EQUIPEMENT);
            device->LoginID=result->LoginID;

        }
    }
    return test;
}
int GET_ALL_DEVICE(ALL_DEVICE *all_device,const string code){
    std::unique_ptr<sql::Connection> con;
    std::unique_ptr<sql::Connection> con1;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con1 = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    con1->setSchema(DB1);
    int result;
    string sqlQuery;
    if(code==code_admin)
    sqlQuery = "SELECT ID_Appareil,PASS_DEVICE,`Nam_Live-Guarding`,Protocol,ID_code_Appareil,IP_WAN,Equipement_status,ID_DB,ID_Client,reg_status,Login_FTP,SIP_Login FROM `EQUIPEMENT` WHERE Type_Appareil='AX PRO'";
    else{
        sqlQuery="SELECT code FROM `customer` WHERE installateurCode='"+code+"'";
        std::unique_ptr<sql::Statement> stmt(con1->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
        vector<string> codes;
        while (res->next()) {
            codes.push_back(res->getString(1));
        }
        int size=codes.size();
        if(size==0) return 0;
        sqlQuery = "SELECT ID_Appareil,PASS_DEVICE,`Nam_Live-Guarding`,Protocol,ID_code_Appareil,IP_WAN,Equipement_status,ID_DB,ID_Client,reg_status,Login_FTP,SIP_Login FROM `EQUIPEMENT` WHERE Type_Appareil='AX PRO'\
        AND ID_Client IN (";
        int i=0;
        while(i<size-1){
            sqlQuery+="'"+codes[i]+"',";
            i++;
        }
        sqlQuery+="'"+codes[i]+"')";

    }
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    ALL_DEVICE *ptr,*prev;
    ptr=all_device;
    prev=all_device;
    string ID_DB;
    int rowCount = res->rowsCount();
   // cerr<<"count "<<rowCount<<"code"<<code<<endl;

    while (res->next()) {
        if(!ptr){
            ptr=new ALL_DEVICE();
            prev->next=ptr;
            prev=prev->next;
        } 

        ptr->id= res->getString(1);
        ptr->pass=res->getString(2);
        ptr->name=res->getString(3);
        ptr->ver=res->getString(4);
        ptr->serial=res->getString(5);
        ptr->ip=res->getString(6);
        Device *dev=searchDevice(head,ptr->serial.c_str());
        
        if(dev){
            string arming="";
            ptr->status="online";
            arming="Disarmed";
            if(DB_INSERT_ARM_STATUS(dev,arming))
                ptr->arming=arming;
            ptr->zone_count=DB_INSERT_ZONE_COUNT(dev);//
            //printf("ccc %d\n",ptr->zone_count);
        }
        else ptr->status="offline";
        ID_DB=res->getString(8);
        ptr->add=ID_DB;
        string sqlQuery = "SELECT Date_update_Adresse_Client,Date_Down_Adresse_Client FROM `CONNEXION_UP_DOWN` WHERE ID_EQUIPEMENT='"+ID_DB+"'";
        std::unique_ptr<sql::Statement> stmt(con->createStatement());
        std::unique_ptr<sql::ResultSet> res1(stmt->executeQuery(sqlQuery));
        while (res1->next()) {
            ptr->up=res1->getString(1);
            ptr->down=res1->getString(2);
            break;
        }
        ptr->id_client=res->getString(9);
        ptr->reg=res->getInt(10)?"En Service":"En Stock";
        ptr->ftp=res->getString(11);
        ptr->sip=res->getString(12);
        ptr=ptr->next;
    }
        con->close();
        con1->close();
        return rowCount;
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
     if (con1) con1->close();
        return -1;
    }
    
}
//
/*int ADD_DEVICE(ALL_DEVICE *device,const string code){
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    std::unique_ptr<Device> dev(new Device());
    if(GET_LOGIN(device->serial,code,dev.get())) return 1;
    if(device->id_client!="")
        if(!customerIsExist(device->id_client)) return 3;
    string sqlQuery = "INSERT INTO `EQUIPEMENT` (ID_Appareil, Type_Appareil, PASS_DEVICE, ID_code_Appareil,ID_Client,Login_FTP,reg_status,PSW_FTP) VALUES (?,?,?,?,?,?,?,?)";
    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
    pstmt->setString(1, device->id);
    pstmt->setString(2, "AX PRO");
    pstmt->setString(3, device->pass);
    pstmt->setString(4, device->serial);
    pstmt->setString(5, device->id_client);
    pstmt->setString(6,device->ftp);
    if(device->id_client=="") pstmt->setString(7,"En Stock");
    else pstmt->setString(7,"En Service");
    pstmt->setString(8,"A"+device->ftp);
    pstmt->execute();
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        return 0;
    }
    return 2;
}
bool DELETE_DEVICE(string serial,const string code){
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    //Reset isup connexion for online device
    std::unique_ptr<Device> dev(new Device());
    if(GET_LOGIN(serial,login,dev.get()) && dev->LoginID!=-1){
        //mu1.lock();
        //Device *dev_off=getDevice(head,dev.get()->LoginID);
        //mu1.unlock();
        //if(!NET_ECMS_ForceLogout(dev_off->LoginID)) printf("Logout error: %d\n",NET_ECMS_GetLastError());
        //mu1.lock();
        //deleteConnectedDevice(&head,dev_off->LoginID);
        //mu1.unlock();
        if (UPDATE_DEV_OFF(dev->LoginID)) printf("Device %d is offline \n",dev.get()->LoginID);
        else printf("Device error is offline\n");
          
        
    }
    string sqlQuery = "DELETE FROM `EQUIPEMENT` WHERE ID_code_Appareil='"+string(serial)+"'";
    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
    pstmt->executeUpdate();
    
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        return false;
    }
    return true;
}
bool DELETE_DEVICES(vector<string> serial,const string code){
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    string serials="";
    int i=0;
    for(i=0; i <serial.size()-1; i++) {
    serials+=serial.at(i)+","; 
    }
    serials+=serial.at(i);
    //Reset isup connexion for online device
    std::unique_ptr<Device> dev(new Device());
    for(i=0; i <serial.size(); i++){
        if(GET_LOGIN(serial.at(i),code,dev.get()) && dev->LoginID!=-1){
            //mu1.lock();
            //Device *dev_off=getDevice(head,dev.get()->LoginID);
            //mu1.unlock();
            //if(!NET_ECMS_ForceLogout(dev_off->LoginID)) printf("Logout error: %d\n",NET_ECMS_GetLastError());
           // mu1.lock();
            //deleteConnectedDevice(&head,dev_off->LoginID);
            //mu1.unlock(); 
            if (UPDATE_DEV_OFF(dev->LoginID)) printf("Device %d is offline \n",dev.get()->LoginID);
            else printf("Device error is offline\n");          
        }
    }
    string sqlQuery = "DELETE FROM `EQUIPEMENT` WHERE ID_code_Appareil in ("+serials+")";
    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
    pstmt->executeUpdate();
    
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        return false;
    }
    return true;
}*/
int UPDATE_DEVICE(ALL_DEVICE *device,const user_session *login){
    std::unique_ptr<sql::Connection> con;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    int result;
    string sqlQuery;
    if(device->id_client!="")
        if(!customerIsExist(device->id_client)) return 3;
    sqlQuery = "SELECT ID_Appareil, PASS_DEVICE FROM `EQUIPEMENT` WHERE ID_code_Appareil='"+string(device->serial)+"'";
    bool shouldReset=true;
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    while (res->next()) {   
       if(res->getString(1)==device->id && res->getString(2)==device->pass)
        shouldReset=false;
    }
    sqlQuery = "UPDATE `EQUIPEMENT` SET ID_Appareil=?, PASS_DEVICE=?,ID_Client=?,Login_FTP=?,reg_status=?,PSW_FTP=? WHERE ID_code_Appareil='"+string(device->serial)+"'";
    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
    pstmt->setString(1, device->id);
    pstmt->setString(2, device->pass);
    pstmt->setString(3, device->id_client);
    pstmt->setString(4,device->ftp);
    if(device->id_client=="") pstmt->setInt(5,0);
    else pstmt->setInt(5,1);
    pstmt->setString(6,"A"+device->ftp);
    pstmt->executeUpdate();
    
    //Reset isup connexion for online device
    std::unique_ptr<Device> dev(new Device());
    if(shouldReset && GET_LOGIN(device->serial,login,dev.get()) && dev->LoginID!=-1){
        /*mu1.lock();
        Device *dev_off=getDevice(head,dev.get()->LoginID);
        mu1.unlock();
        //printf("Device is off-line now, DevID %s lLoginID: %d lLogin ID1 %d\n",dev_off->ID_DB_EQUIPEMENT,dev_off->LoginID,lUserID);
        
        // update device status in DB to 0 offline
        if(UPDATE_DEV_OFF(dev_off)) printf("Device is off DB\n");
        else printf("Device error is off DB\n");
        if(!NET_ECMS_ForceLogout(dev_off->LoginID)) printf("Logout error: %d\n",NET_ECMS_GetLastError());
        mu1.lock();
        deleteConnectedDevice(&head,dev_off->LoginID);
        mu1.unlock();*/
        if (UPDATE_DEV_OFF(dev->LoginID)) printf("Device %d is offline \n",dev.get()->LoginID);
        else printf("Device error is offline\n");
          
        
    }
    con->close();
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        return 0;
    }
    return 1;
}
int UPDATE_DEVICE_NAME(ALL_DEVICE *device,const user_session *login,char *resp){
    std::unique_ptr<Device> dev(new Device());

    //not exist
    if(!GET_LOGIN(device->serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_DEV_NAME(dev.get(),device->name.c_str(),resp)) return 2;
    //error
    return -1;
}
/******************/
/*bool GET_BASIC_INFO(DEV_ADD_REG_INFO *info,const user_session *login){
    if(!head) return false;
    DEV_ADD_REG_INFO *ptr,*prev;
    Device *dev=head;
    ptr=info;
    prev=info;
    if(login->code==code_admin){
        while(dev){
        if(!ptr){
            ptr=new DEV_ADD_REG_INFO();
            prev->next=ptr;
            prev=prev->next;
        }
        INSERT_REG_ADD_INFO(dev,ptr);
        ptr=ptr->next;
        dev=dev->next;
        }
    }
    else{
        bool test=false;
       while(dev){
        if(getClient(dev->SerialNum)==login->code){
        if(!ptr){
            ptr=new DEV_ADD_REG_INFO();
            prev->next=ptr;
            prev=prev->next;
        }
        
            INSERT_REG_ADD_INFO(dev,ptr);
            ptr=ptr->next;
            test=true;
        }
        dev=dev->next;
        }
        return test;
    }
    
    return true;
}*/
bool GET_BASIC_INFO(DEV_ADD_REG_INFO *info,const user_session *login){
    if(!head) return false;
    DEV_ADD_REG_INFO *ptr,*prev;
    Device *dev=head;
    ptr=info;
    prev=info;
    if(login->code==code_admin){
        while(dev){
        if(!ptr){
            ptr=new DEV_ADD_REG_INFO();
            prev->next=ptr;
            prev=prev->next;
        }
        INSERT_REG_ADD_INFO(dev,ptr);
        ptr=ptr->next;
        dev=dev->next;
        }
    }
    else{
        std::unique_ptr<sql::Connection> con;
        std::unique_ptr<sql::Connection> con1;
        try{
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con1 = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        con1->setSchema(DB1);
        int result;
        string sqlQuery;
        sqlQuery="SELECT code FROM `customer` WHERE installateurCode='"+login->code+"'";
        std::unique_ptr<sql::Statement> stmt(con1->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
        vector<string> codes;
        while (res->next()) {
            codes.push_back(res->getString(1));
        }
        int size=codes.size();
        if(size==0) return 0;
        sqlQuery = "SELECT ID_code_Appareil FROM `EQUIPEMENT` WHERE Type_Appareil='AX PRO'\
        AND ID_Client IN (";
        int i=0;
        while(i<size-1){
            sqlQuery+="'"+codes[i]+"',";
            i++;
        }
        sqlQuery+="'"+codes[i]+"')";
        
        std::unique_ptr<sql::Statement> stmt1(con->createStatement());
        std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery));
        while (res1->next()) {
            Device *dev=searchDevice(head,res1->getString(1).c_str());
            if(dev){
                if(!ptr){
                ptr=new DEV_ADD_REG_INFO();
                prev->next=ptr;
                prev=prev->next;
                }    
                INSERT_REG_ADD_INFO(dev,ptr);
                ptr=ptr->next;
            
            }
        }
        if(string(info->SerialNum)=="") return false;
        
        /*bool test=false;
       while(dev){
        if(getClient(dev->SerialNum)==login->code){
        if(!ptr){
            ptr=new DEV_ADD_REG_INFO();
            prev->next=ptr;
            prev=prev->next;
        }
        
            INSERT_REG_ADD_INFO(dev,ptr);
            ptr=ptr->next;
            test=true;
        }
        dev=dev->next;
        }
        return test;*/
        con->close();
        con1->close();
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
     if (con1) con1->close();
            return false;
        }
    }
    
    return true;
}
/******Addons***********/
int customerIsExist(const string code_client){
    std::unique_ptr<sql::Connection> con, con1;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB1);
    con1 = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME1, USER, PASSWD));
    con1->setSchema(DB1);
    string sqlQuery = "SELECT 1 FROM `customer` WHERE code='"+code_client+"'";
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::Statement> stmt1(con1->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery));
    string ID_DB;
    if(res->next() || res1->next())
        return 1;
    con->close();
    con1->close();
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
     if (con1) con1->close();

    }
    return 0;
}
string getClient(const string serial){
    std::unique_ptr<sql::Connection> con;
    try{
    sql::Driver * driver =get_driver_instance();
    con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
    con->setSchema(DB);
    string sqlQuery = "SELECT ID_Client FROM `EQUIPEMENT` WHERE ID_code_Appareil='"+string(serial)+"'";
    std::unique_ptr<sql::Statement> stmt(con->createStatement());
    std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
    string ID_DB;
    while (res->next()) {
        con->close();
        return res->getString(1);
    }
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();

    }
    return "";

}