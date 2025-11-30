#include "../include/routes/partition.h"
#include "../include/routes/device.h"
/*****Partition****/
int GET_PARTITIONS_STATUS(const string serial,const user_session *login,DEV_PARTITION_STATUS *status){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_PARTITION_STATUS(dev.get(),status)) return 2;
    //error
    return -1;
}
int GET_PARTITION_STATUS(const string serial,const user_session *login,DEV_PARTITION_STATUS *status){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_PARTITION_STATUS(dev.get(),status)) return 2;
    //error
    return -1;
}
int GET_PARTITIONS_PARAM(const string serial,const user_session *login,DEV_PARTITION *partition){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_PARTITIONS(dev.get(),partition)) return 2;
    //error
    return -1;
}
int GET_PARTITION_PARAM(const string serial,const user_session *login,DEV_PARTITION *partition){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_PARTITION(dev.get(),partition)) return 2;
    //error
    return -1;
}
int UPDATE_PARTITION_PARAM(const string serial,const user_session *login,DEV_PARTITION *partition,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_PARTITON_PARAM(dev.get(),partition,resp)) return 2;
    //error
    return -1;
}
int CMD_PARTITION(const string serial,const user_session *login,DEV_PARTITION_STATUS *partition,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    //disarm a partition
    int test=-1;
    if(string(partition->arming)=="disarm" && !partition->next){
        if(disarmPartition(dev->LoginID,partition->id,resp))test=2;
    }
    //arm stay a partition
    else if(string(partition->arming)=="stay" && !partition->next){
        if(armPartition(dev->LoginID,partition->id,0,resp)  && getPartitionStatus(dev->LoginID,partition)) test=2;
    }
    //arm away a partition
    else if(string(partition->arming)=="away" && !partition->next){
        if(armPartition(dev->LoginID,partition->id,1,resp) && getPartitionStatus(dev->LoginID,partition)) test=2;
    }
    //clear alarm of  partition
    else if(string(partition->arming)=="clear" && !partition->next){
        if(clearPartitionAlarms(dev->LoginID,partition->id,resp) && getPartitionStatus(dev->LoginID,partition)) test=2;
    }
    //disarm all partitions
    else if(string(partition->arming)=="disarmAll" && !partition->next){
        if(disarmAllPartition(dev->LoginID,resp)){
            std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string ID_Device_str=dev->ID_DB_EQUIPEMENT;
            //printf("size %d\n",arr.size());
            string sqlQuery = "UPDATE `partition_axpro` SET STATUS=? WHERE ID_EQUIPEMENT=?";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1, "disarm");
            pstmt->setString(2, dev->ID_DB_EQUIPEMENT);
            pstmt->executeUpdate();
            con->close();
            return 2;
            }
            catch (sql::SQLException &e) {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
                return -1; 
            }
        }
    }
    //arm disarm batch
    else if(partition->next){
        if(disarmArmPartitionsBatch(dev->LoginID,partition,resp) && getPartitionStatus(dev->LoginID,partition)) test=2;
    }
    if(test==2){
        std::unique_ptr<sql::Connection> con;
    try {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        string ID_Device_str=dev->ID_DB_EQUIPEMENT;
        //printf("size %d\n",arr.size());
        string sqlQuery = "UPDATE `partition_axpro` SET STATUS=?, alarm=? WHERE ID_EQUIPEMENT=? AND ID_partition=?";
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
        while(partition){
            pstmt->setString(1, partition->arming);
            pstmt->setInt(2, partition->alarm);
            pstmt->setString(3, dev->ID_DB_EQUIPEMENT);
            pstmt->setInt(4, partition->id);
            pstmt->executeUpdate();
            partition=partition->next;
        }
        con->close();
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
            return -1; 
        }
    }
    //error
    return test;
}
int CMD_PARTITION1(const string serial,const user_session *login,DEV_PARTITION_STATUS *partition,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    //disarm a partition
    int test=-1;
    if(string(partition->arming)=="disarm" && !partition->next){
        if(disarmPartition(dev->LoginID,partition->id,resp))test=2;
    }
    //arm stay a partition
    else if(string(partition->arming)=="stay" && !partition->next){
        if(armPartition(dev->LoginID,partition->id,0,resp)){
            int maxPartition=getMaxOf(dev->LoginID,"partitionNum");
            char *msg=nullptr;
            string status="arming";
            Json::Reader parser;
            Json::Value root;
            bool test1=true;
            string str="GET /ISAPI/SecurityCP/status/subSystems?format=json";
            while(test1){
                if(msg) delete[] msg;
                NET_CMS_ISAPI_GET_BUFF(dev->LoginID,(char*)str.c_str(),"./json/JSON_List_SubSys.txt",maxPartition,&msg);
                if(msg && parser.parse(msg,root)){
                    //cerr<<"response: "<<msg<<endl;
                    if(root.isMember("SubSysList")){
                        const Json::Value values=root["SubSysList"];
                        int i=0;
                        int part_no=values.size();
                        while(i<part_no){
                            if(values[i].isMember("SubSys") && values[i]["SubSys"]["id"].asInt()==partition->id){
                                if(values[i]["SubSys"].isMember("arming"))
                                    status=values[i]["SubSys"]["arming"].asCString();
                                break;
                            }
                            i++;
                        }
                        
                    }
                }
                if(status!="arming") test1=false;
                else sleep(5);
            }
            if(status=="stay"){
                //strcpy(resp,succ);
                test=2;
            }
            else strcpy(resp,"Arming Failed");
        }
    }
    //arm away a partition
    else if(string(partition->arming)=="away" && !partition->next){
        if(armPartition(dev->LoginID,partition->id,1,resp)){
            int maxPartition=getMaxOf(dev->LoginID,"partitionNum");
            char *msg=nullptr;
            string status="arming";
            Json::Reader parser;
            Json::Value root;
            bool test1=true;
            string str="GET /ISAPI/SecurityCP/status/subSystems?format=json";
            while(test1){
                if(msg) delete[] msg;
                NET_CMS_ISAPI_GET_BUFF(dev->LoginID,(char*)str.c_str(),"./json/JSON_List_SubSys.txt",maxPartition,&msg);
                if(msg && parser.parse(msg,root)){
                    if(root.isMember("SubSysList")){
                        const Json::Value values=root["SubSysList"];
                        int i=0;
                        int part_no=values.size();
                        while(i<part_no){
                            if(values[i].isMember("SubSys") && values[i]["SubSys"]["id"].asInt()==partition->id){
                                if(values[i]["SubSys"].isMember("arming"))
                                    status=values[i]["SubSys"]["arming"].asCString();
                                break;
                            }
                            i++;
                        }
                        
                    }
                }
                if(status!="arming") test1=false;
                else sleep(5);
            }
            if(status=="away"){
                //strcpy(resp,succ);
                test=2;
            }
            else strcpy(resp,"Arming Failed");
        }
    }
    //disarm all partitions
    else if(string(partition->arming)=="disarmAll" && !partition->next){
        if(disarmAllPartition(dev->LoginID,resp)){
            std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string ID_Device_str=dev->ID_DB_EQUIPEMENT;
            //printf("size %d\n",arr.size());
            string sqlQuery = "UPDATE `partition_axpro` SET STATUS=? WHERE ID_EQUIPEMENT=?";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1, "disarm");
            pstmt->setString(2, dev->ID_DB_EQUIPEMENT);
            pstmt->executeUpdate();
            con->close();
            return 2;
            }
            catch (sql::SQLException &e) {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
                return -1; 
            }
        }
    }
    //arm disarm batch
    else if(partition->next){
        if(disarmArmPartitionsBatch(dev->LoginID,partition,resp) && getPartitionStatus(dev->LoginID,partition)) test=2;
    }
    if(test==2){
        std::unique_ptr<sql::Connection> con;
    try {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        string ID_Device_str=dev->ID_DB_EQUIPEMENT;
        //printf("size %d\n",arr.size());
        string sqlQuery = "UPDATE `partition_axpro` SET STATUS=? WHERE ID_EQUIPEMENT=? AND ID_partition=?";
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
        while(partition){
            pstmt->setString(1, partition->arming);
            pstmt->setString(2, dev->ID_DB_EQUIPEMENT);
            pstmt->setInt(3, partition->id);
            pstmt->executeUpdate();
            partition=partition->next;
        }
        con->close();
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
            return -1; 
        }
    }
    //error
    return test;
}
int CLEAR_PARTITIONS_ALARMS(const string serial,const user_session *login,DEV_PARTITION_STATUS *partition,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    int test=-1;
    if(partition->next){
        test=clearPartitionsBatchAlarms(dev->LoginID,partition,resp);
    }
    else{
        if(clearPartitionAlarms(dev->LoginID,partition->id,resp)) test=2;
    }

    //error
    return test;
}
string &HOST_STATUS(const string serial,const user_session *login,string &str){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return str;
    //offline
    if(dev->LoginID==-1) return str;
    //ok
    return hostStatus(dev->LoginID,str);
}
string &PARTITION_SEARCH(const string serial,const user_session *login,string &str){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return str;
    //offline
    if(dev->LoginID==-1) return str;
    //ok
    return partitionSearch(dev->LoginID,str);
}