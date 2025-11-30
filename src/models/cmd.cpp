/****/
//partition methods
/***/
#include "../include/routes/system.h"
#include "../include/routes/partition.h"
#include "../include/routes/zone.h"
#include "../include/routes/device.h"
#include "../include/models/cmd.h"

extern Device *head;


/****/
void client(){
    /*string path1="/tmp/server";
    string path;
    int pipe_fd,num_read;
    // Create the named pipe if it doesn't exist
    mkfifo(path.c_str(), 0600);
    // Open the named pipe for reading*/
    std::unique_ptr<sql::Connection> con;
    try {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        string sqlQuery = "SELECT ID_DB FROM `cmd_update_axpro` WHERE cmd_status=0";
        string sqlQuery1="UPDATE `cmd_update_axpro` SET cmd_status=? WHERE ID_DB=?";
        std::unique_ptr<sql::Statement> stmt(con->createStatement());
        std::unique_ptr<sql::ResultSet> res;
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery1));
        while(1){
            res.reset(stmt->executeQuery(sqlQuery));
            int ID_DB;
            while(res->next()) {
                ID_DB=res->getInt(1);
                pstmt->setInt(1,1);
                pstmt->setInt(2,ID_DB);
                
                pstmt->executeUpdate();
                auto fut=std::async(std::launch::async, process_client,ID_DB);
            }

            sleep(5);
        }
        
    }
    catch (const sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< " [ERR] client(): " << e.what()<<endl;
       if (con) con->close();
       if(system("killall -9 AXpromain")==0)
       cerr <<std::string("[") + timestamp() + std::string("]")<< " Command executed successfully "<<endl;
       else
       cerr <<std::string("[") + timestamp() + std::string("]")<< " Command execution failed "<<endl;

    }
    catch (const std::exception& e) {
        std::cerr << "[" + timestamp() + "]" << "[ERR] client(): Unexpected error: " << e.what() << std::endl;
        if (con) con->close();
        // Handle other types of exceptions here
    }
    
}
void process_client(int cmd_id){
    //printf("HI New client %d\n",client_id);
    std::unique_ptr<sql::Connection> con;
    try {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        DEV_CMD *cmd=new DEV_CMD();
        cmd->resp=new char[128];
        cmd->login=new user_session();
        string sqlQuery = "SELECT ID_Client,cmd_arg,cmd_code,ID_code_Appareil,date FROM `cmd_update_axpro` WHERE ID_DB="+to_string(cmd_id);
        std::unique_ptr<sql::Statement> stmt(con->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
        string code_link,arg,code;
        if (res->next()) {
        //cmd->login=res->getString(1);
        cmd->login->code=res->getString(1);
        cmd->login->role=3;
        arg=res->getString(2);
        cmd->arg=split(arg,',');
        
        //
        cmd->cmd_code=res->getInt(3);
        cmd->serial=res->getString(4);
        //cerr<<std::string("[") + timestamp() + std::string("]")<<"APK: Client="<<cmd->login->code<<"; At="<<res->getString(5)<<"; CMD code="<<cmd->cmd_code<<endl;
        }
        /*sqlQuery="SELECT Login_SDK FROM `EQUIPEMENT` WHERE ID_Client='"+code_link+"'";
        stmt=con->createStatement();
        res=stmt->executeQuery(sqlQuery);
        LONG lLoginID;
        if(res->next())lLoginID=res->getInt(1);
        cmd->dev=getDevice(head,lLoginID);
        if(!cmd->dev){
        sqlQuery="UPDATE `cmd_update_axpro` SET cmd_status=?,WHERE ID_DB=?";
        pstmt = con->prepareStatement(sqlQuery);
        pstmt->setInt(1,2);
        pstmt->setInt(2,client_id);
        pstmt->executeUpdate();
        return;
        } */
        //printf("client cmd %s serial %s\n",cmd->login,cmd->serial);
        /****************/
        METHODE(cmd);
        /************/
        //printf("out out %s\n",cmd->resp);
        sqlQuery="UPDATE `cmd_update_axpro` SET cmd_status=?, cmd_response=? WHERE ID_DB=?";
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
        pstmt->setInt(1,2);
        pstmt->setString(2,cmd->resp);
        pstmt->setInt(3,cmd_id);
        pstmt->executeUpdate();
        con->close();
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
        if (con) con->close();
    }
}
void METHODE(DEV_CMD *cmd){
    //cerr<<"Client ur cmd is"<< cmd->cmd_code <<std::endl;
    int digits = (int)log10(cmd->cmd_code);
    int code=(int)(cmd->cmd_code / pow(10, digits));
    switch (code)
    {
    case 1:{
        PARTITION_METHODE(cmd);
        break;
    }
    case 2:{
        DEVICE_METHODE(cmd);
        break;
    }
    case 3:{
        ZONE_METHODE(cmd);
        break;
    }
    default:
        strcpy(cmd->resp,"invalidCmd"); 
    }
}
void PARTITION_METHODE(DEV_CMD *cmd){
    int test=-1;
    std::unique_ptr<DEV_PARTITION_STATUS> status(new DEV_PARTITION_STATUS());
    std::unique_ptr<DEV_PARTITION> partition(new DEV_PARTITION());
    switch (cmd->cmd_code)
    {
    case 1000:{
        test=GET_PARTITIONS_PARAM(cmd->serial,cmd->login,partition.get());
        break;
    }
    case 1010:{
        test=GET_PARTITIONS_STATUS(cmd->serial,cmd->login,status.get());
        break;
    }
    case 1011:{
        status->id=stringToInt(string(cmd->arg[0]));
        if(status->id==-1 || cmd->arg.size()!=1){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=GET_PARTITION_STATUS(cmd->serial,cmd->login,status.get());
        break;
    }
    case 1100:{
        partition->id=stringToInt(string(cmd->arg[0]));
        if(partition->id==-1 || cmd->arg.size()!=1){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=GET_PARTITION_PARAM(cmd->serial,cmd->login,partition.get());
        break;
    }
    case 1200:{
        if(cmd->arg.size()!=2){
            strcpy(cmd->resp,InvalidArg);
            return;
        }
        partition->id=stringToInt(cmd->arg[0]);
        if(partition->id==-1 || cmd->arg[1]==""){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=GET_PARTITION_PARAM(cmd->serial,cmd->login,partition.get());
        if(test==2){
            strcpy(partition->name,cmd->arg[1].c_str());
            test=UPDATE_PARTITION_PARAM(cmd->serial,cmd->login,partition.get(),cmd->resp);
        }
        break;
    }
    case 1210:{
        partition->id=stringToInt(string(cmd->arg[0]));
        if(partition->id==-1 || cmd->arg.size()!=1){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=GET_PARTITION_PARAM(cmd->serial,cmd->login,partition.get());
        if(test==2){
            partition->enabled=1;
            test=UPDATE_PARTITION_PARAM(cmd->serial,cmd->login,partition.get(),cmd->resp);
        }
        break;
    }
    case 1211:{
        partition->id=stringToInt(string(cmd->arg[0]));
        if(partition->id==-1 || cmd->arg.size()!=1){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=GET_PARTITION_PARAM(cmd->serial,cmd->login,partition.get());
        if(test==2){
            partition->enabled=0;
            test=UPDATE_PARTITION_PARAM(cmd->serial,cmd->login,partition.get(),cmd->resp);
        }
        break;
    }
    case 1300:{
        strcpy(status->arming,"stay");
        status->id=stringToInt(string(cmd->arg[0]));
        if(status->id==-1 || cmd->arg.size()!=1){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=CMD_PARTITION1(cmd->serial,cmd->login,status.get(),cmd->resp);
        
        break;
    }
    case 1301:{
        strcpy(status->arming,"away");
        status->id=stringToInt(string(cmd->arg[0]));
        if(status->id==-1 || cmd->arg.size()!=1){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=CMD_PARTITION1(cmd->serial,cmd->login,status.get(),cmd->resp);
        
        break;
    }
    case 1310:{
        strcpy(status->arming,"disarm");
        status->id=stringToInt(string(cmd->arg[0]));
        if(status->id==-1 || cmd->arg.size()!=1){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=CMD_PARTITION(cmd->serial,cmd->login,status.get(),cmd->resp);
        break;
    }
    case 1312:{
        strcpy(status->arming,"disarmAll");
        test=CMD_PARTITION(cmd->serial,cmd->login,status.get(),cmd->resp);
        break;
    }
    case 1311:{
        strcpy(status->arming,"clear");
        status->id=stringToInt(string(cmd->arg[0]));
        if(status->id==-1 || cmd->arg.size()!=1){
            strcpy(cmd->resp,InvalidArg);return;
        }
        test=CMD_PARTITION(cmd->serial,cmd->login,status.get(),cmd->resp);
        break;
    }
    default:
        strcpy(cmd->resp,"invalidCmd"); return;
    }
    if(test==0) strcpy(cmd->resp,"notExist");
    else if(test==1) strcpy(cmd->resp,"deviceOffline");
    else if(test==2) strcpy(cmd->resp,succ);
    else strcpy(cmd->resp,failed);
    //else if(test==-1) strcpy(cmd->resp,"error");
}
void DEVICE_METHODE(DEV_CMD *cmd){
    
    int test=-1;
    switch (cmd->cmd_code)
    {
    case 2000:{
        std::unique_ptr<ALL_DEVICE> device(new ALL_DEVICE());
        if(cmd->arg.size()!=1){
            strcpy(cmd->resp,failed);
            return;
        }
        device->serial=cmd->serial;
        device->name=cmd->arg[0];
        test=UPDATE_DEVICE_NAME(device.get(),cmd->login, cmd->resp);
        break;
    }
    case 2100:{
        test=REMOTE_CTRL_CMD(cmd->serial,cmd->login,1,cmd->resp);
        break;
    }
    case 2200:{
        test=REMOTE_CTRL_CMD(cmd->serial,cmd->login,2,cmd->resp);
        break;
    }
    case 2400:{
        DEV_STATUS *status=new DEV_STATUS();
        test=GET_DEV_STATUS(cmd->serial,cmd->login,status);
        if(test==2) strcpy(cmd->resp,succ);
        else if(test==-1) strcpy(cmd->resp,failed);
        break;
    }    
    case 2401:{
        std::unique_ptr<Device> dev(new Device());
        //not exist
        if(!GET_LOGIN(cmd->serial,cmd->login,dev.get())) strcpy(cmd->resp,"-1");
        //offline
        else if(dev->LoginID==-1) strcpy(cmd->resp,"0");
        //ok
        else strcpy(cmd->resp,"1");
        //error
        return;
    } 
    
    default:
        strcpy(cmd->resp,"invalidCmd"); return;
    }
    if(test==0) strcpy(cmd->resp,"notExist");
    else if(test==1) strcpy(cmd->resp,"deviceOffline");
    //else strcpy(cmd->resp,failed);
}
void ZONE_METHODE(DEV_CMD *cmd){
    int test=-1;
    std::unique_ptr<DEV_ZONE> zone(new DEV_ZONE());
    std::unique_ptr<DEV_ZONE_STATUS> status(new DEV_ZONE_STATUS);
    switch (cmd->cmd_code)
    {
    case 3000:{
        test=GET_ZONES_PARAM(cmd->serial,cmd->login,zone.get());
        if(test==2) strcpy(cmd->resp,succ);
        else if(test==-1) strcpy(cmd->resp,failed);
        break;
    }
    case 3010:{
        if(cmd->arg.size()!=1){
            strcpy(cmd->resp,failed);
            return;
        }
        zone->zoneID=stringToInt(string(cmd->arg[0]));
        test=GET_ZONE_PARAM(cmd->serial,cmd->login,zone.get());
        if(test==2) strcpy(cmd->resp,succ);
        else if(test==-1) strcpy(cmd->resp,failed);
        break;
    }
    case 3100:{
        test=GET_ZONES_STATUS(cmd->serial,cmd->login,status.get());
        if(test==2) strcpy(cmd->resp,succ);
        else if(test==-1) strcpy(cmd->resp,failed);
        break;
    }
    case 3110:{
        if(cmd->arg.size()!=1){
            strcpy(cmd->resp,failed);
            return;
        }
        status->zoneID=stringToInt(string(cmd->arg[0]));
        test=GET_ZONE_STATUS(cmd->serial,cmd->login,status.get());
        if(test==2) strcpy(cmd->resp,succ);
        else if(test==-1) strcpy(cmd->resp,failed);
        break;
    }
    case 3200:{
        //DB_INSERT_DETECTOR_PARAM(cmd->dev,atoi(cmd->arg[0].c_str()),cmd->resp);
        break;
    }    
    
    default:
        strcpy(cmd->resp,"invalidCmd"); return;
    }
    if(test==0) strcpy(cmd->resp,"notExist");
    else if(test==1) strcpy(cmd->resp,"deviceOffline");
}
string CIDtoSIA(string cid){
    try {
        fstream fin;
        fin.open("AX PRO_CID table_v1.2.9_20230531.xlsx - AX PRO 1.2.9.csv", ios::in); 
    }
    catch (const std::exception& e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] CID to SIA:  " << e.what() << '\n';
    }
}