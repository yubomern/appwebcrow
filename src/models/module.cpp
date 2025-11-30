
#include "../include/models/module.h"

/************************************/
//Get siren configuration capability
bool getSirenConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/wirelessSiren/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ZonesCap.txt")) return true;  
    return false;
}
int getAllSirenParam(const LONG LloginID,DEV_SIREN *siren_list){
    if(getSirenConfigCap(LloginID)){
    int maxSiren=getMaxOf(LloginID,"sirenNum");
    char url[]="GET /ISAPI/SecurityCP/Configuration/wirelessSiren?format=json";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/JSON_List_SubSys.txt",maxSiren,&msg);
    //printf("message\n%s\n",msg);
    Json::Reader parser;
    Json::Value root;
    bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
    if(bIsParsed){
        if(root.isMember("List")){
            const Json::Value values=root["List"];
            int size=values.size();
            siren_list->models=getDeviceModels(LloginID,"sirenModel");
            if(size==0) return 1;
            //*siren_list=new DEV_SIREN();
            int i=0;
            DEV_SIREN *current,*previous;
            current=siren_list;
            previous=siren_list;
            //printf("size %d\n",values.size());
            while(i<values.size()){
                if(!current){
                    DEV_SIREN *newSiren = new DEV_SIREN();
                    current=newSiren;
                    previous->next=current;
                    previous=current;
                }
                if(values[i].isMember("Siren")){
                    const Json::Value values1=values[i]["Siren"];
                    current->id=values1["id"].asInt();
                    if(values1.isMember("name"))
                        strcpy(current->name,values1["name"].asCString());
                    current->volume=values1["volume"].asInt();
                    current->related=values1["related"].asInt();
                    if(values1.isMember("seq"))
                        strcpy(current->seq,values1["seq"].asCString());
                    int j=0;
                    int size1=values1["subSystem"].size();
                    if(size1){
                        //current->subSystem=new int[size+1];
                        while(j<size1){
                            //current->subSystem[j]=values1["subSystem"][j].asInt();  
                            current->subSystem.push_back(values1["subSystem"][j].asInt());                       
                            j++;
                        }
                        //current->subSystem[size1]=-1;
                    }
                    
                    if(values1.isMember("location"))
                        strcpy(current->location,values1["location"].asCString());
                    current->LEDEnabled=values1["ArmAndDisarmIndicatorCfg"]["LEDEnabled"].asInt();
                    current->buzzerEnabled=values1["ArmAndDisarmIndicatorCfg"]["buzzerEnabled"].asInt();
                    current->heartBeatInterval=values1["heartBeatInterval"].asInt();
                    if(values1.isMember("sirenColor"))
                        strcpy(current->sirenColor,values1["sirenColor"].asCString());
                    current->buzzEnabled=values1["buzzEnabled"].asInt();
                    current->disarmTamperEnabled=values1["disarmTamperEnabled"].asInt();
                    current->alarmStrobeFlashEnabled=values1["alarmStrobeFlashEnabled"].asInt();
                    current->sounderAlarmDuration=values1["sounderAlarmDuration"].asInt();
                    current->buzzerIndicationEnabled=values1["buzzerIndicationEnabled"].asInt();
                    current->chimeIndicationEnabled=values1["chimeIndicationEnabled"].asInt();
                    current->intercomEnabled=values1["intercomEnabled"].asInt();
                    current->intercomDuration=values1["intercomDuration"].asInt();
                    j=0;
                    size1=values1["supportLinkageSubSystemList"].size();
                    if(size1){
                       // current->supportLinkageSubSystemList=new int[size+1];
                        while(j<size1){ 
                            //current->supportLinkageSubSystemList[j]=values1["supportLinkageSubSystemList"][j].asInt();
                            current->supportLinkageSubSystemList.push_back(values1["supportLinkageSubSystemList"][j].asInt());
                            j++;
                        }
                        //current->supportLinkageSubSystemList[size]=-1;
                    }

                }
                i++;    
                current=current->next;
            }
            return 1;
        }
    }



    }
    return 0;
}
int getSirenParam(const LONG LloginID,DEV_SIREN *siren){
    if(getSirenConfigCap(LloginID)){
    int maxSiren=getMaxOf(LloginID,"sirenNum");
    char url[]="GET /ISAPI/SecurityCP/Configuration/wirelessSiren?format=json";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/JSON_List_SubSys.txt",maxSiren,&msg);
    //printf("message\n%s\n",msg);
    Json::Reader parser;
    Json::Value root;
    bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
    if(bIsParsed){
        if(root.isMember("List")){
            const Json::Value values=root["List"];
            int size=values.size();
            if(size==0) return 1;
            //*siren_list=new DEV_SIREN();
            int i=0;
            //printf("size %d\n",values.size());
            while(i<values.size()){
                if(values[i].isMember("Siren")){
                    const Json::Value values1=values[i]["Siren"];
                    if(values1["id"].asInt()==siren->id){
                        if(values1.isMember("name"))
                        strcpy(siren->name,values1["name"].asCString());
                        siren->volume=values1["volume"].asInt();
                        siren->related=values1["related"].asInt();
                        if(values1.isMember("seq"))
                            strcpy(siren->seq,values1["seq"].asCString());
                        int j=0;
                        int size1=values1["subSystem"].size();
                        if(size1){
                            //siren->subSystem=new int[size+1];
                            while(j<size1){
                                //siren->subSystem[j]=values1["subSystem"][j].asInt();  
                                siren->subSystem.push_back(values1["subSystem"][j].asInt());                       
                                j++;
                            }
                            //siren->subSystem[size1]=-1;
                        }
                        
                        if(values1.isMember("location"))
                            strcpy(siren->location,values1["location"].asCString());
                        siren->LEDEnabled=values1["ArmAndDisarmIndicatorCfg"]["LEDEnabled"].asInt();
                        siren->buzzerEnabled=values1["ArmAndDisarmIndicatorCfg"]["buzzerEnabled"].asInt();
                        siren->heartBeatInterval=values1["heartBeatInterval"].asInt();
                        if(values1.isMember("sirenColor"))
                            strcpy(siren->sirenColor,values1["sirenColor"].asCString());
                        siren->buzzEnabled=values1["buzzEnabled"].asInt();
                        siren->disarmTamperEnabled=values1["disarmTamperEnabled"].asInt();
                        siren->alarmStrobeFlashEnabled=values1["alarmStrobeFlashEnabled"].asInt();
                        siren->sounderAlarmDuration=values1["sounderAlarmDuration"].asInt();
                        siren->buzzerIndicationEnabled=values1["buzzerIndicationEnabled"].asInt();
                        siren->chimeIndicationEnabled=values1["chimeIndicationEnabled"].asInt();
                        siren->intercomEnabled=values1["intercomEnabled"].asInt();
                        siren->intercomDuration=values1["intercomDuration"].asInt();
                        j=0;
                        size1=values1["supportLinkageSubSystemList"].size();
                        if(size1){
                        // siren->supportLinkageSubSystemList=new int[size+1];
                            while(j<size1){ 
                                //siren->supportLinkageSubSystemList[j]=values1["supportLinkageSubSystemList"][j].asInt();
                                siren->supportLinkageSubSystemList.push_back(values1["supportLinkageSubSystemList"][j].asInt());
                                j++;
                            }
                            //current->supportLinkageSubSystemList[size]=-1;
                        }
                        return 1;
                    }
                }
                i++;    
            }
        }
    }
    }
    return 0;
}
int getAllSirenStatus(const LONG LloginID,DEV_SIREN_STATUS *status){
    int maxSiren=getMaxOf(LloginID,"sirenNum");
    char url[]="GET /ISAPI/SecurityCP/status/sirenStatus?format=json";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/JSON_List_SubSys.txt",maxSiren,&msg);
    //printf("message\n%s\n",msg);
    Json::Reader parser;
    Json::Value root;
    bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
    if(bIsParsed){
        if(root.isMember("SirenList")){
            const Json::Value values=root["SirenList"];
            int size=values.size();
            if(size==0) return 1;
            //*siren_list=new DEV_SIREN();
            int i=0;
            DEV_SIREN_STATUS *current,*previous;
            current=status;
            previous=status;
            //printf("size %d\n",values.size());
            while(i<values.size()){
                if(!current){
                    DEV_SIREN_STATUS *newSiren = new DEV_SIREN_STATUS();
                    current=newSiren;
                    previous->next=current;
                    previous=current;
                }
                if(values[i].isMember("Siren")){
                    const Json::Value values1=values[i]["Siren"];
                    current->id=values1["id"].asInt();
                    if(values1.isMember("name"))
                        strcpy(current->name,values1["name"].asCString());
                    if(values1.isMember("seq"))
                        strcpy(current->seq,values1["seq"].asCString());
                    if(values1.isMember("status"))
                        strcpy(current->status,values1["status"].asCString());
                    if(values1.isMember("model"))
                        strcpy(current->model,values1["model"].asCString());
                    if(values1.isMember("version"))
                        strcpy(current->version,values1["version"].asCString());
                    current->tamperEvident=values1["tamperEvident"].asInt();
                    current->chargeValue=values1["chargeValue"].asInt();
                    current->signal=values1["signal"].asInt();
                    current->mainPowerSupply=values1["mainPowerSupply"].asInt();
                    current->temperature=values1["temperature"].asInt();
                    current->intercomServiceEnabled=values1["intercomServiceEnabled"].asInt();
                    current->isViaRepeater=values1["isViaRepeater"].asInt();
                    current->deviceNo=values1["deviceNo"].asInt();
                    current->abnormalOrNot=values1["abnormalOrNot"].asInt();
                }
                i++;    
                current=current->next;
            }
            return 1;
        }
    }
    return 0;
}
//set a siren param
int setSirenParam(const LONG lLoginID,DEV_SIREN *siren,char* resp){
    if(getSirenConfigCap(lLoginID)){
        Json::Value root;
        //Json::Value values=root["Manage"];
        root["Siren"]["id"]=siren->id;
        root["Siren"]["name"]=string(siren->name);
        root["Siren"]["volume"]=siren->volume;
        root["Siren"]["location"]=siren->location;
        int size =siren->subSystem.size() ;
        if (size == 0) {
        root["Siren"]["subSystem"] = Json::Value(Json::arrayValue);
        } else {
        int j=0;
        while(j<size){
            root["Siren"]["subSystem"][j]=siren->subSystem[j];
            j++;
        }
        }
        root["Siren"]["ArmAndDisarmIndicatorCfg"]["LEDEnabled"]=intToBool(siren->LEDEnabled);
        root["Siren"]["ArmAndDisarmIndicatorCfg"]["buzzerEnabled"]=intToBool(siren->buzzerEnabled);
        root["Siren"]["heartBeatInterval"]=siren->heartBeatInterval;
        root["Siren"]["buzzEnabled"]=intToBool(siren->buzzEnabled);
        root["Siren"]["disarmTamperEnabled"]=intToBool(siren->disarmTamperEnabled);
        root["Siren"]["alarmStrobeFlashEnabled"]=intToBool(siren->alarmStrobeFlashEnabled);
        root["Siren"]["sounderAlarmDuration"]=siren->sounderAlarmDuration;
        root["Siren"]["buzzerIndicationEnabled"]=intToBool(siren->buzzerIndicationEnabled);
        root["Siren"]["chimeIndicationEnabled"]=intToBool(siren->chimeIndicationEnabled);
        root["Siren"]["intercomEnabled"]=intToBool(siren->intercomEnabled);
        root["Siren"]["intercomDuration"]=siren->intercomDuration;
        
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/wirelessSiren/"+to_string(siren->id)+"?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        return getJsonResponse(msg,resp);
    }
    return 0;

}
int setSirenTest(const LONG lLoginID,const int id,char* resp){
    string url="PUT /ISAPI/SecurityCP/Configuration/wirelessSiren/"+to_string(id)+"/ctrl?format=json";
    Json::Value root;
    root["SirenCtrl"]["operation"]="start";   
    string input=root.toStyledString();
    //printf("ssstring %s\n",input.c_str());
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    return getJsonResponse(msg,resp);
}
int addSiren(const LONG lLoginID,DEV_SIREN *siren,char* resp){
    strcpy(resp,"");
    string url="PUT /ISAPI/SecurityCP/Configuration/wirelessSiren/mode?format=json";
    Json::Value root;
    root["SirenMode"]["mode"]="enter";  
    root["SirenMode"]["sequence"]=siren->seq;
    root["SirenMode"]["deviceType"]=siren->model; 
    string input=root.toStyledString();
    //printf("ssstring %s\n",input.c_str());
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    if(getJsonResponse(msg,resp)){
        url="GET /ISAPI/SecurityCP/Configuration/wirelessSiren/currentAddAsyn?format=json";
        int maxSiren=getMaxOf(lLoginID,"sirenNum");
        char url1[]="GET /ISAPI/SecurityCP/Configuration/wirelessSiren/currentAddAsyn?format=json";
        int test=false;
        Json::Reader parser;
        Json::Value root1;
        bool bIsParsed;
        string status;
        Json::Value values;
        while(!test){
            if(msg) delete[] msg;
            if(!NET_CMS_ISAPI_GET_BUFF(lLoginID,url1,"./json/JSON_List_SubSys.txt",maxSiren,&msg)) return 0;
            bIsParsed=parser.parse(msg,root1);
           // printf("msgggggggg \n%s\n",msg);
            if(!bIsParsed) return 0;
            if(!root1.isMember("Siren")) return 0;
            values=root1["Siren"];
            status=values["status"].asCString();
            if(status!="processing") test=true;
            
  
        }
        strcpy(resp,status.c_str());
        if(status=="success"){
            siren->id=values["id"].asInt();
            return true;
        } 
        else return 0;
    }
    return 0;
}
int deleteSiren(const LONG lLoginID,const int id,char *resp){
    string url2="DELETE /ISAPI/SecurityCP/Configuration/wirelessSiren/"+to_string(id)+"?format=json";
    char *msg2=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url2.c_str(),"","./json/JSON_ResponseStatus.txt",&msg2);
    return getJsonResponse(msg2,resp);
}
bool DB_INSERT_ALL_SIREN(const Device *device,DEV_SIREN *siren){

    if(getAllSirenParam(device->LoginID,siren)){
        if(siren->id==-1) return true;
        
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            
            string name,seq,location,sirenColor;
            string  subSystem;
            string supportSub;
            while (siren){
                subSystem="";
                supportSub="";
                name=siren->name;
                seq=siren->seq;
                location=siren->location;
                sirenColor=siren->sirenColor;

                if(siren->subSystem.size()) vectorToString(siren->subSystem,&subSystem);
                if(siren->supportLinkageSubSystemList.size()) vectorToString(siren->supportLinkageSubSystemList,&supportSub);
                int ID_DB;
                string sqlQuery = "SELECT ID_DB FROM `siren_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(siren->id);
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB=res->getInt(1);
                    break;
                }
            
                if(!test){
                    /// insert new siren info in DB
                    sqlQuery = "INSERT INTO `siren_axpro` (ID_EQUIPEMENT, name, seq, subSystem,location,sirenColor,\
                    supportLinkageSubSystemList,id,volume,related,LEDEnabled,buzzerEnabled,buzzEnabled,\
                    disarmTamperEnabled,alarmStrobeFlashEnabled,sounderAlarmDuration,heartBeatInterval,buzzerIndicationEnabled,\
                    chimeIndicationEnabled,intercomEnabled,intercomDuration) VALUES\
                    (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,device->ID_DB_EQUIPEMENT);
                    pstmt->setString(2,name );
                    pstmt->setString(3,seq );
                    pstmt->setString(4,subSystem );
                    pstmt->setString(5,location );
                    pstmt->setString(6, sirenColor);
                    pstmt->setString(7, supportSub);
                    pstmt->setInt(8,siren->id );
                    pstmt->setInt(9,siren->volume );
                    pstmt->setInt(10,siren->related );
                    pstmt->setInt(11,siren->LEDEnabled );
                    pstmt->setInt(12, siren->buzzerEnabled);
                    pstmt->setInt(13, siren->buzzEnabled);
                    pstmt->setInt(14, siren->disarmTamperEnabled);
                    pstmt->setInt(15, siren->alarmStrobeFlashEnabled);
                    pstmt->setInt(16, siren->sounderAlarmDuration);
                    pstmt->setInt(17, siren->heartBeatInterval);
                    pstmt->setInt(18, siren->buzzerIndicationEnabled);
                    pstmt->setInt(19, siren->chimeIndicationEnabled);
                    pstmt->setInt(20, siren->intercomEnabled);
                    pstmt->setInt(21, siren->intercomEnabled);
                    pstmt->execute();
                }
                else{
                    //update siren
                    
                    sqlQuery = "UPDATE `siren_axpro` SET name=?, seq=?, subSystem=?,location=?,sirenColor=?,\
                    supportLinkageSubSystemList=?,volume=?,related=?,LEDEnabled=?,buzzerEnabled=?,buzzEnabled=?,\
                    disarmTamperEnabled=?,alarmStrobeFlashEnabled=?,sounderAlarmDuration=?,heartBeatInterval=?,buzzerIndicationEnabled=?,\
                    chimeIndicationEnabled=?,intercomEnabled=?,intercomDuration=? \
                    WHERE ID_DB ="+to_string(ID_DB);
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,name );
                    pstmt->setString(2,seq );
                    pstmt->setString(3,subSystem );
                    pstmt->setString(4,location );
                    pstmt->setString(5, sirenColor);
                    pstmt->setString(6, supportSub);
                    pstmt->setInt(7,siren->volume );
                    pstmt->setInt(8,siren->related );
                    pstmt->setInt(9,siren->LEDEnabled );
                    pstmt->setInt(10, siren->buzzerEnabled);
                    pstmt->setInt(11, siren->buzzEnabled);
                    pstmt->setInt(12, siren->disarmTamperEnabled);
                    pstmt->setInt(13, siren->alarmStrobeFlashEnabled);
                    pstmt->setInt(14, siren->sounderAlarmDuration);
                    pstmt->setInt(15, siren->heartBeatInterval);
                    pstmt->setInt(16, siren->buzzerIndicationEnabled);
                    pstmt->setInt(17, siren->chimeIndicationEnabled);
                    pstmt->setInt(18, siren->intercomEnabled);
                    pstmt->setInt(19, siren->intercomEnabled);
                    pstmt->executeUpdate();
                }
                siren=siren->next;    
            }
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
            if (con) con->close();
            return false;
        }
    }
    return false;
}
bool DB_INSERT_ALL_SIREN_STATUS(const Device *device,DEV_SIREN_STATUS *siren){

    if(getAllSirenStatus(device->LoginID,siren)){
        if(siren->id==-1) return true;
    
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            
            string sqlQuery;
            string name,seq,status,model,version;
            while (siren){
                name=siren->name;
                seq=siren->seq;
                model=siren->model;
                status=siren->status;
                version=siren->version;
                int ID_DB;
                sqlQuery = "SELECT ID_DB FROM `siren_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(siren->id);
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB=res->getInt(1);
                    break;
                }
            
                if(!test){
        
                    /// insert new siren info in DB
                    sqlQuery = "INSERT INTO `siren_axpro` (ID_EQUIPEMENT, name, seq,\
                    version,status,model,id,tamperEvident,chargeValue,signal,mainPowerSupply,intercomServiceEnabled,\
                    temperature,isViaRepeater,deviceNo,abnormalOrNot) VALUES\
                    (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,device->ID_DB_EQUIPEMENT);
                    pstmt->setString(2,name );
                    pstmt->setString(3,seq );
                    pstmt->setString(4,version );
                    pstmt->setString(5,status );
                    pstmt->setString(6,model );
                    pstmt->setInt(7,siren->id );
                    pstmt->setInt(8,siren->tamperEvident );
                    pstmt->setInt(9,siren->chargeValue );
                    pstmt->setInt(10,siren->signal );
                    pstmt->setInt(11,siren->mainPowerSupply );
                    pstmt->setInt(12,siren->intercomServiceEnabled );
                    pstmt->setInt(13,siren->temperature );
                    pstmt->setInt(14,siren->isViaRepeater );
                    pstmt->setInt(15,siren->deviceNo );
                    pstmt->setInt(16,siren->abnormalOrNot );
        
                    pstmt->execute();
                }
                else{
                    //update siren

                    sqlQuery = "UPDATE `siren_axpro` SET name=?, seq=?,version=?,status=?,model=?,tamperEvident=?\
                    ,chargeValue=?,siren_signal=?,mainPowerSupply=?,intercomServiceEnabled=?,\
                    temperature=?,isViaRepeater=?,deviceNo=?,abnormalOrNot=? \
                    WHERE ID_DB ="+to_string(ID_DB);
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,name );
                    pstmt->setString(2,seq );
                    pstmt->setString(3,version );
                    pstmt->setString(4,status );
                    pstmt->setString(5,model );
                    pstmt->setInt(6,siren->tamperEvident );
                    pstmt->setInt(7,siren->chargeValue );
                    pstmt->setInt(8,siren->signal );
                    pstmt->setInt(9,siren->mainPowerSupply );
                    pstmt->setInt(10,siren->intercomServiceEnabled );
                    pstmt->setInt(11,siren->temperature );
                    pstmt->setInt(12,siren->isViaRepeater );
                    pstmt->setInt(13,siren->deviceNo );
                    pstmt->setInt(14,siren->abnormalOrNot );
                    
                    pstmt->executeUpdate();
                }
                siren=siren->next;    
            }
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_INSERT_SIREN(const Device *device,DEV_SIREN *siren){
    if(getSirenParam(device->LoginID,siren)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);

            string sqlQuery;
            string name,seq,location,sirenColor;
            string  subSystem="";
            string supportSub="";
            
            name=siren->name;
            seq=siren->seq;
            location=siren->location;
            sirenColor=siren->sirenColor;

            if(siren->subSystem.size()) vectorToString(siren->subSystem,&subSystem);
            if(siren->supportLinkageSubSystemList.size()) vectorToString(siren->supportLinkageSubSystemList,&supportSub);
            int ID_DB;
            sqlQuery = "SELECT ID_DB FROM `siren_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(siren->id);
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB=res->getInt(1);
                break;
            }
        
            if(!test){
                /// insert new siren info in DB
                sqlQuery = "INSERT INTO `siren_axpro` (ID_EQUIPEMENT, name, seq, subSystem,location,sirenColor,\
                supportLinkageSubSystemList,id,volume,related,LEDEnabled,buzzerEnabled,buzzEnabled,\
                disarmTamperEnabled,alarmStrobeFlashEnabled,sounderAlarmDuration,heartBeatInterval,buzzerIndicationEnabled,\
                chimeIndicationEnabled,intercomEnabled,intercomDuration) VALUES\
                (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,device->ID_DB_EQUIPEMENT);
                pstmt->setString(2,name );
                pstmt->setString(3,seq );
                pstmt->setString(4,subSystem );
                pstmt->setString(5,location );
                pstmt->setString(6, sirenColor);
                pstmt->setString(7, supportSub);
                pstmt->setInt(8,siren->id );
                pstmt->setInt(9,siren->volume );
                pstmt->setInt(10,siren->related );
                pstmt->setInt(11,siren->LEDEnabled );
                pstmt->setInt(12, siren->buzzerEnabled);
                pstmt->setInt(13, siren->buzzEnabled);
                pstmt->setInt(14, siren->disarmTamperEnabled);
                pstmt->setInt(15, siren->alarmStrobeFlashEnabled);
                pstmt->setInt(16, siren->sounderAlarmDuration);
                pstmt->setInt(17, siren->heartBeatInterval);
                pstmt->setInt(18, siren->buzzerIndicationEnabled);
                pstmt->setInt(19, siren->chimeIndicationEnabled);
                pstmt->setInt(20, siren->intercomEnabled);
                pstmt->setInt(21, siren->intercomEnabled);
                pstmt->execute();
            }
            else{
                //update siren
                
                sqlQuery = "UPDATE `siren_axpro` SET name=?, seq=?, subSystem=?,location=?,sirenColor=?,\
                supportLinkageSubSystemList=?,volume=?,related=?,LEDEnabled=?,buzzerEnabled=?,buzzEnabled=?,\
                disarmTamperEnabled=?,alarmStrobeFlashEnabled=?,sounderAlarmDuration=?,heartBeatInterval=?,buzzerIndicationEnabled=?,\
                chimeIndicationEnabled=?,intercomEnabled=?,intercomDuration=? \
                WHERE ID_DB ="+to_string(ID_DB);
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,name );
                pstmt->setString(2,seq );
                pstmt->setString(3,subSystem );
                pstmt->setString(4,location );
                pstmt->setString(5, sirenColor);
                pstmt->setString(6, supportSub);
                pstmt->setInt(7,siren->volume );
                pstmt->setInt(8,siren->related );
                pstmt->setInt(9,siren->LEDEnabled );
                pstmt->setInt(10, siren->buzzerEnabled);
                pstmt->setInt(11, siren->buzzEnabled);
                pstmt->setInt(12, siren->disarmTamperEnabled);
                pstmt->setInt(13, siren->alarmStrobeFlashEnabled);
                pstmt->setInt(14, siren->sounderAlarmDuration);
                pstmt->setInt(15, siren->heartBeatInterval);
                pstmt->setInt(16, siren->buzzerIndicationEnabled);
                pstmt->setInt(17, siren->chimeIndicationEnabled);
                pstmt->setInt(18, siren->intercomEnabled);
                pstmt->setInt(19, siren->intercomEnabled);
                pstmt->executeUpdate();
            }
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
//update siren param
bool DB_UPDATE_SIREN(const Device *device,DEV_SIREN *siren,char *resp){
    if(setSirenParam(device->LoginID,siren,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
           sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);

            string sqlQuery;
            string name,seq,location,sirenColor;
            string  subSystem="";
            string supportSub="";
            
            name=siren->name;
            seq=siren->seq;
            location=siren->location;
            sirenColor=siren->sirenColor;

            if(siren->subSystem.size()) vectorToString(siren->subSystem,&subSystem);
            if(siren->supportLinkageSubSystemList.size()) vectorToString(siren->supportLinkageSubSystemList,&supportSub);
            int ID_DB;
            sqlQuery = "SELECT ID_DB FROM `siren_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(siren->id);
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB=res->getInt(1);
                break;
            }
        
            if(!test){
                /// insert new siren info in DB
                sqlQuery = "INSERT INTO `siren_axpro` (ID_EQUIPEMENT, name subSystem,location,\
                id,volume,LEDEnabled,buzzerEnabled,buzzEnabled,\
                disarmTamperEnabled,alarmStrobeFlashEnabled,sounderAlarmDuration,heartBeatInterval,buzzerIndicationEnabled,\
                chimeIndicationEnabled,intercomEnabled,intercomDuration) VALUES\
                (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,device->ID_DB_EQUIPEMENT);
                pstmt->setString(2,name );
                pstmt->setString(3,subSystem );
                pstmt->setString(4,location );
                pstmt->setInt(5,siren->id );
                pstmt->setInt(6,siren->volume );
                pstmt->setInt(7,siren->LEDEnabled );
                pstmt->setInt(8, siren->buzzerEnabled);
                pstmt->setInt(9, siren->buzzEnabled);
                pstmt->setInt(10, siren->disarmTamperEnabled);
                pstmt->setInt(11, siren->alarmStrobeFlashEnabled);
                pstmt->setInt(12, siren->sounderAlarmDuration);
                pstmt->setInt(13, siren->heartBeatInterval);
                pstmt->setInt(14, siren->buzzerIndicationEnabled);
                pstmt->setInt(15, siren->chimeIndicationEnabled);
                pstmt->setInt(16, siren->intercomEnabled);
                pstmt->setInt(17, siren->intercomEnabled);
                pstmt->execute();
            }
            else{
                //update siren
                
                sqlQuery = "UPDATE `siren_axpro` SET name=?, subSystem=?,location=?,\
                volume=?,LEDEnabled=?,buzzerEnabled=?,buzzEnabled=?,\
                disarmTamperEnabled=?,alarmStrobeFlashEnabled=?,sounderAlarmDuration=?,heartBeatInterval=?,buzzerIndicationEnabled=?,\
                chimeIndicationEnabled=?,intercomEnabled=?,intercomDuration=? \
                WHERE ID_DB ="+to_string(ID_DB);
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,name );
                pstmt->setString(2,subSystem );
                pstmt->setString(3,location );
                pstmt->setInt(4,siren->volume );
                pstmt->setInt(5,siren->LEDEnabled );
                pstmt->setInt(6, siren->buzzerEnabled);
                pstmt->setInt(7, siren->buzzEnabled);
                pstmt->setInt(8, siren->disarmTamperEnabled);
                pstmt->setInt(9, siren->alarmStrobeFlashEnabled);
                pstmt->setInt(10, siren->sounderAlarmDuration);
                pstmt->setInt(11, siren->heartBeatInterval);
                pstmt->setInt(12, siren->buzzerIndicationEnabled);
                pstmt->setInt(13, siren->chimeIndicationEnabled);
                pstmt->setInt(14, siren->intercomEnabled);
                pstmt->setInt(15, siren->intercomEnabled);
                pstmt->executeUpdate();
            }
            con->close(); 
            return true;   
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
            if (con) con->close(); 
        }
    }
    return false;
}
bool DB_DELETE_SIREN(const Device *device,const int id,char* resp){
    if(deleteSiren(device->LoginID,id,resp)){
        return true;
    }
    return false; 
}
/************************************/
//Get  repeater configuration capability
bool getRepeaterConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/repeaters/capabilities?format=json";
    //char* msg=NET_CMS_ISAPI_GET_CAP_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt");

    return true;
}
//Get  output module configuration capability
bool getOutputModuleConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/outputModules/capabilities?format=json";
    //char* msg=NET_CMS_ISAPI_GET_CAP_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt");
   
    
    return true;
}
//Get  RemoteCtrl configuration capability
bool getRemoteCtrlConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/remoteCtrl/capabilities?format=json";
    //char* msg=NET_CMS_ISAPI_GET_CAP_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt");
   
    
    return true;
}

/*****************/
//Get  card configuration capability
bool getCardConfigCap(const LONG lLoginID){
    //char url[]="GET /ISAPI/SecurityCP/Configuration/card/capabilities?format=json";
    char url[]="GET /ISAPI/SecurityCP/Configuration/card/mode/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ZonesCap.txt")) return true;  
    return false;
}
int getAllCardParam(const LONG lLoginID,DEV_CARD *card){
    if(getCardConfigCap(lLoginID)){
    int maxCard=getMaxOf(lLoginID,"cardNum");
    string url="GET /ISAPI/SecurityCP/Configuration/card?format=json";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_List_Card.txt",maxCard,&msg);
   // //printf("message\n%s\n",msg);
    Json::Reader parser;
    Json::Value root;
    bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
    if(bIsParsed){
        if(root.isMember("List")){
            const Json::Value values=root["List"];
            int size=values.size();
            if(size==0) return 1;
            DEV_CARD *current,*previous;
            current=card;
            previous=card;
            int i=0;
            while(i<size){
                if(!current){
                current=new DEV_CARD();
                previous->next=current;
                previous=current;
                }
                if(values[i].isMember("Card")){
                    const Json::Value values1=values[i]["Card"];
                    current->id=values1["id"].asInt();
                    current->enabled=values1["enabled"].asInt();
                    if(values1.isMember("name"))
                        strcpy(current->name,values1["name"].asCString());
                    if(values1.isMember("seq"))
                        strcpy(current->seq,values1["seq"].asCString());
                    if(values1.isMember("cardType"))
                        strcpy(current->type,values1["cardType"].asCString());
                    if(values1.isMember("relatedNetUserName"))
                        strcpy(current->username,values1["relatedNetUserName"].asCString());
                }
                i++;
                current=current->next;
            }
            if(msg) delete[]msg;
            msg=nullptr;
            int maxUser=getMaxOf(lLoginID,"userNum");
            url="GET /ISAPI/Security/users";
            NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_UserList.xml",maxUser,&msg);
            //printf("message\n%s\n",msg);
            if(msg!=nullptr){
                
                try{
                    xml_node<> *root_node,*card_node,*keyfob_node;
                    xml_document<> doc;
                    doc.parse<0>(&msg[0]);
                    root_node=doc.first_node("UserList");
                    if(root_node){
                        for(xml_node<> *user_node=root_node->first_node("User");user_node;user_node=user_node->next_sibling()){
                            if(user_node->first_node("userName"))
                            card->names[atoi(user_node->first_node("id")->value())]=user_node->first_node("userName")->value();
                        }
                    }
                }
                catch (const rapidxml::parse_error& e){
                    cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;  
                }
            }
            return 1;
            
        }
    }
    
    }
    return 0;
}
int getCardParam(const LONG lLoginID,DEV_CARD *card){
    if(getCardConfigCap(lLoginID)){

    }
    return 0;
}
int setCardParam(const LONG lLoginID,DEV_CARD *card,char *resp){
    if(getCardConfigCap(lLoginID)){
        Json::Value root;
        //Json::Value values=root["Manage"];
        root["Card"]["id"]=card->id;
        root["Card"]["name"]=string(card->name);
        root["Card"]["enabled"]=intToBool(card->enabled);
        root["Card"]["relatedNetUserName"]=string(card->username);
        root["Card"]["cardType"]=string(card->type);
        root["Card"]["seq"]=string(card->seq);
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/card/"+to_string(card->id)+"?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        return getJsonResponse(msg,resp);
    }
    return 0;
}
bool getAddCardCap(const LONG lLoginID){
    //char url[]="GET /ISAPI/SecurityCP/Configuration/card/capabilities?format=json";
    char url[]="GET /ISAPI/SecurityCP/Configuration/card/mode/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ZonesCap.txt")) return true;  
    return false;
}
int addCard(const LONG lLoginID,DEV_CARD *card,char *resp){
    string url="PUT /ISAPI/SecurityCP/Configuration/card/mode?format=json";
    Json::Value root;
    root["CardMode"]["mode"]="enter";  
    root["CardMode"]["userID"]=card->userID;
    string input=root.toStyledString();
 //   printf("ssstring %s\n",input.c_str());
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    if(getJsonResponse(msg,resp)){
        url="GET /ISAPI/SecurityCP/Configuration/card/currentAddAsyn?format=json";
        int maxCard=getMaxOf(lLoginID,"cardNum");
        int test=false;
        Json::Reader parser;
        Json::Value root1;
        bool bIsParsed;
        string status;
       Json::Value values;
        while(!test){
            if(msg) delete[] msg;
            if(!NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_List_SubSys.txt",maxCard,&msg)) return 0;
            bIsParsed=parser.parse(msg,root1);
           //printf("msgggggggg \n%s\n",msg);
            if(!bIsParsed) return 0;
            if(!root1.isMember("Card")) return 0;
            values=root1["Card"];
            status=values["status"].asCString();
            if(status!="processing") test=true;
            
  
        }
        strcpy(resp,status.c_str());
        if(status=="success"){
            card->id=values["id"].asInt();
            card->enabled=values["enabled"].asInt();
            if(values.isMember("name"))
                strcpy(card->name,values["name"].asCString());
            if(values.isMember("seq"))
                strcpy(card->seq,values["seq"].asCString());
            if(values.isMember("cardType"))
                strcpy(card->type,values["cardType"].asCString());
            if(values.isMember("relatedNetUserName"))
                strcpy(card->username,values["relatedNetUserName"].asCString());
            return 1;
        } 
        else return 0;
    }
    return 0;
}
bool DB_INSERT_ALL_CARD(const Device *device,DEV_CARD *card){
    if(getAllCardParam(device->LoginID,card)){
        if(card->id==-1) return true;
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            while (card){
                int ID_DB;
                string sqlQuery = "SELECT ID_DB FROM `card_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(card->id);
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB=res->getInt(1);
                    break;
                }
            
                if(!test){
                    /// insert new siren info in DB
                    sqlQuery = "INSERT INTO `card_axpro` (ID_EQUIPEMENT, name, seq,id,\
                    relatedNetUserName,cardType,enabled) VALUES\
                    (?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,device->ID_DB_EQUIPEMENT);
                    pstmt->setString(2,card->name );
                    pstmt->setString(3,card->seq );
                    pstmt->setInt(4,card->id );
                    pstmt->setString(5,card->username);
                    pstmt->setString(6,card->type);
                    pstmt->setInt(7,card->enabled);
                    pstmt->execute();
                }
                else{
                    //update siren
                    
                    sqlQuery = "UPDATE `card_axpro` SET name=?, seq=?,relatedNetUserName=?,cardType=?,enabled=?\
                    WHERE ID_DB ="+to_string(ID_DB);
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,card->name );
                    pstmt->setString(2,card->seq );
                    pstmt->setString(3,card->username);
                    pstmt->setString(4,card->type);
                    pstmt->setInt(5,card->enabled);
                    pstmt->executeUpdate();
                }
                card=card->next;  
            }
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
            if (con) con->close();
            return false;
        }
    }
    return false;
}
bool DB_INSERT_CARD(const Device *device,DEV_CARD *card){

}
bool DB_UPDATE_CARD(const Device *device,DEV_CARD *card,char *resp){
    if(setCardParam(device->LoginID,card,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            int ID_DB;
            string sqlQuery = "SELECT ID_DB FROM `siren_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(card->id);
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB=res->getInt(1);
                break;
            }

            if(test){
                //update siren
                
                sqlQuery = "UPDATE `card_axpro` SET name=?, seq=?,relatedNetUserName=?,cardType=?,enabled=?\
                WHERE ID_DB ="+to_string(ID_DB);
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,card->name );
                pstmt->setString(2,card->seq );
                pstmt->setString(3,card->username);
                pstmt->setString(4,card->type);
                pstmt->setInt(5,card->enabled);
                pstmt->executeUpdate();
            }

            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_ADD_CARD(const Device *device,DEV_CARD *card,char *resp){
    if(addCard(device->LoginID,card,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            int ID_DB;
            string sqlQuery = "SELECT ID_DB FROM `siren_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(card->id);
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB=res->getInt(1);
                break;
            }
        
            if(!test){
                /// insert new siren info in DB
                sqlQuery = "INSERT INTO `card_axpro` (ID_EQUIPEMENT, name, seq,id,\
                relatedNetUserName,cardType) VALUES\
                (?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,device->ID_DB_EQUIPEMENT);
                pstmt->setString(2,card->name );
                pstmt->setString(3,card->seq );
                pstmt->setInt(4,card->id );
                pstmt->setString(5,card->username);
                pstmt->setString(6,card->type);

                pstmt->execute();
            }
            else{
                //update siren
                
                sqlQuery = "UPDATE `card_axpro` SET name=?, seq=?,relatedNetUserName=?,cardType=?\
                WHERE ID_DB ="+to_string(ID_DB);
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,card->name );
                pstmt->setString(2,card->seq );
                pstmt->setString(3,card->username);
                pstmt->setString(4,card->type);
                
                pstmt->executeUpdate();
            }
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
/************************/
/*Keypad Configuration*/
//Get  keypad configuration capability
bool getKeypadConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/keypad/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_KeypadCap.txt")) return true;  
    return false;

}
//Get parameters of all keypads
int getAllKeypadParam(const LONG loginId, DEV_KEYPAD *keypadList){
    if(getKeypadConfigCap(loginId)){
        int maxKeypad=getMaxOf(loginId,"keypadNum");
        string url="GET /ISAPI/SecurityCP/Configuration/keypad?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(loginId,(char*)url.c_str(),"./json/JSON_List_Keypad.txt",maxKeypad,&msg);
       // //printf("message\n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
            if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("List")){
                const Json::Value values=root["List"];
                int size=values.size();
                keypadList->models=getDeviceModels(loginId,"keypadModel");
                if(size==0) return 1;
                int i=0;
                DEV_KEYPAD *current,*previous;
                current=keypadList;
                previous=keypadList;
                //printf("size %d\n",values.size());
                while(i<values.size()){
                    if(!current){
                        current=new DEV_KEYPAD();
                        previous->next=current;
                        previous=current;
                    }
                    if(values[i].isMember("Keypad")){
                        const Json::Value values1=values[i]["Keypad"];
                        current->id=values1["id"].asInt();
                        if(values1.isMember("name"))
                            strcpy(current->name,values1["name"].asCString());
                        current->related=values1["related"].asInt();
                        if(values1.isMember("seq"))
                            strcpy(current->seq,values1["seq"].asCString());
                        int j=0;
                        int size1=values1["subSystem"].size();
                        if(size1){
                            while(j<size1){
                                 current->subSystem.push_back(values1["subSystem"][j].asInt());                       
                                j++;
                            }
                        }
                        j=0;
                        size1=values1["supportLinkageSubSystemList"].size();
                        if(size1){
                            while(j<size1){ 
                                current->supportLinkageSubSystemList.push_back(values1["supportLinkageSubSystemList"][j].asInt());
                                j++;
                            }
                        }
                        current->alarmVoicePromptEnabled=values1["alarmVoicePromptEnabled"].asInt();
                        current->muteMedicalAlarmEnabled=values1["muteMedicalAlarmEnabled"].asInt();
                        current->armByKeyEnabled=values1["armByKeyEnabled"].asInt();
                        current->armWithoutKeyPasswordEnabled=values1["armWithoutKeyPasswordEnabled"].asInt();
                        current->heartBeatInterval=values1["heartBeatInterval"].asInt();
                        current->exCommPacketLoss=values1["exCommPacketLoss"].asInt();
                        current->activeDelayEnabled=values1["activeDelayEnabled"].asInt();
                        current->alarmBuzzerEnabled=values1["alarmBuzzerEnabled"].asInt();
                        current->buttonBuzzerEnabled=values1["buttonBuzzerEnabled"].asInt();
                        current->backlightBrightness=values1["backlightBrightness"].asInt();
                        current->wakeUpTime=values1["wakeUpTime"].asInt();
                        if(values1.isMember("keypadAttrib"))
                            strcpy(current->keypadAttrib,values1["keypadAttrib"].asCString());
                        if(values1.isMember("attribute"))
                            strcpy(current->attribute,values1["attribute"].asCString());
                        if(values1.isMember("armAndDisarmAuthorityCfg"))
                            strcpy(current->armAndDisarmAuthorityCfg,values1["armAndDisarmAuthorityCfg"].asCString());
                        if(values1.isMember("company"))
                            strcpy(current->company,values1["company"].asCString());
                        if(values1.isMember("phoneNo"))
                            strcpy(current->phoneNo,values1["phoneNo"].asCString());
                        if(values1.isMember("operationMode"))
                            strcpy(current->operationMode,values1["operationMode"].asCString());
                        if(values1.isMember("SetLEDCFG")){
                            if (values1["SetLEDCFG"].isMember("TimeCFGList")){
                                j=0;
                                const Json::Value values2=values1["SetLEDCFG"]["TimeCFGList"];
                                while(j<values1["SetLEDCFG"]["TimeCFGList"].size()){
                                    current->timeSeg->id=values2[j]["TimeSegment"]["id"].asInt();
                                    current->timeSeg->enabled=values2[j]["TimeSegment"]["enabled"].asInt();
                                    if(values2[j]["TimeSegment"].isMember("beginTime"))
                                    strcpy(current->timeSeg->beginTime,values2[j]["TimeSegment"]["beginTime"].asCString());
                                    if(values2[j]["TimeSegment"].isMember("endTime"))
                                    strcpy(current->timeSeg->endTime,values2[j]["TimeSegment"]["endTime"].asCString());
                                    j++;
                                }
                            }
                        }
                        

                    }
                    i++;    
                    current=current->next;
                }
                return 1;
            }
        }
    }
    return 0;
}
//get keypad status
int getAllKeypadStatus(const LONG lLoginID,DEV_KEYPAD_STATUS *keypad){
    if(getKeypadConfigCap(lLoginID)){
    int maxKeypad=getMaxOf(lLoginID,"keypadNum");
    string url="GET /ISAPI/SecurityCP/status/keypadStatus?format=json";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_List_Keypad.txt",maxKeypad,&msg);
    //printf("message\n%s\n",msg);
    Json::Reader parser;
    Json::Value root;
    bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
    if(bIsParsed){
        if(root.isMember("KeypadList")){
            const Json::Value values=root["KeypadList"];
            int size=values.size();
            if(size==0) return 1;
            //*siren_list=new DEV_SIREN();
            int i=0;
            DEV_KEYPAD_STATUS *current,*previous;
            current=keypad;
            previous=keypad;
            //printf("size %d\n",values.size());
            while(i<values.size()){
                if(!current){
                    current=new DEV_KEYPAD_STATUS();
                    previous->next=current;
                    previous=current;
                }
                if(values[i].isMember("Keypad")){
                    const Json::Value values1=values[i]["Keypad"];
                    current->id=values1["id"].asInt();
                    if(values1.isMember("name"))
                        strcpy(current->name,values1["name"].asCString());
                    if(values1.isMember("status"))
                        strcpy(current->status,values1["status"].asCString());
                    if(values1.isMember("model"))
                        strcpy(current->model,values1["model"].asCString());
                    if(values1.isMember("version"))
                        strcpy(current->version,values1["version"].asCString());
                    if(values1.isMember("charge"))
                        strcpy(current->charge,values1["charge"].asCString());
                    if(values1.isMember("seq"))
                        strcpy(current->seq,values1["seq"].asCString());
                    current->tamperEvident=values1["tamperEvident"].asInt();
                    current->chargeValue=values1["chargeValue"].asInt();
                    current->signal=values1["signal"].asInt();
                    current->temperature=values1["temperature"].asInt();
                    current->isViaRepeater=values1["isViaRepeater"].asInt();
                    current->deviceNo=values1["deviceNo"].asInt();
                    current->abnormalOrNot=values1["abnormalOrNot"].asInt();
                }
                i++;    
                current=current->next;
            }
            return 1;
        }
    }
    }
    return 0;
}
//Set parameters of a keypad
int setKeypadParam(const LONG loginId, DEV_KEYPAD *keypad,char *resp){
    if(getKeypadConfigCap(loginId)){
        Json::Value root;
        //Json::Value values=root["Manage"];
        root["Keypad"]["id"]=keypad->id;
        root["Keypad"]["name"]=string(keypad->name);
        int size=keypad->subSystem.size();
        if (size == 0) {
        root["Keypad"]["subSystem"] = Json::Value(Json::arrayValue);
        } else {
        int j=0;
        while(j<size){
            root["Keypad"]["subSystem"][j]=keypad->subSystem[j];
            j++;
        }
        }
        root["Keypad"]["alarmVoicePromptEnabled"]=intToBool(keypad->alarmVoicePromptEnabled);
        root["Keypad"]["muteMedicalAlarmEnabled"]=intToBool(keypad->muteMedicalAlarmEnabled);
        root["Keypad"]["armByKeyEnabled"]=intToBool(keypad->armByKeyEnabled);
        root["Keypad"]["armWithoutKeyPasswordEnabled"]=intToBool(keypad->armWithoutKeyPasswordEnabled);
        root["Keypad"]["activeDelayEnabled"]=intToBool(keypad->activeDelayEnabled);
        root["Keypad"]["alarmBuzzerEnabled"]=intToBool(keypad->alarmBuzzerEnabled);
        root["Keypad"]["buttonBuzzerEnabled"]=intToBool(keypad->buttonBuzzerEnabled);
        root["Keypad"]["wakeUpTime"]=keypad->wakeUpTime;
        root["Keypad"]["backlightBrightness"]=keypad->backlightBrightness;
        root["Keypad"]["heartBeatInterval"]=keypad->heartBeatInterval;
        root["Keypad"]["exCommPacketLoss"]=keypad->exCommPacketLoss;
        root["Keypad"]["armAndDisarmAuthorityCfg"]=string(keypad->armAndDisarmAuthorityCfg);
        root["Keypad"]["company"]=string(keypad->company);
        root["Keypad"]["phoneNo"]=string(keypad->phoneNo);
        root["Keypad"]["operationMode"]=string(keypad->operationMode);
        root["Keypad"]["SetLEDCFG"]["TimeCFGList"][0]["TimeSegment"]["id"]=keypad->timeSeg->id;
        root["Keypad"]["SetLEDCFG"]["TimeCFGList"][0]["TimeSegment"]["enabled"]=intToBool(keypad->timeSeg->enabled);
        root["Keypad"]["SetLEDCFG"]["TimeCFGList"][0]["TimeSegment"]["beginTime"]=string(keypad->timeSeg->beginTime);
        root["Keypad"]["SetLEDCFG"]["TimeCFGList"][0]["TimeSegment"]["endTime"]=string(keypad->timeSeg->endTime);
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/keypad/"+to_string(keypad->id)+"?format=json";
        NET_CMS_ISAPI_PUT(loginId,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        return getJsonResponse(msg,resp);
    }   
    return 0;
}
bool getAddKeypadCap(const LONG lLoginID){
    //char url[]="GET /ISAPI/SecurityCP/Configuration/card/capabilities?format=json";
    char url[]="GET /ISAPI/SecurityCP/Configuration/keypad/mode/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ZonesCap.txt")) return true;  
    return false;
    //PUT /ISAPI/SecurityCP/Configuration/keypad/mode?format=json
    /*{"KeypadMode":{"mode":"enter","sequence":"Q12345678","deviceType":"0x92000"}}*/
    ///ISAPI/SecurityCP/Configuration/keypad/currentAddAsyn?format=json
}
int addKeypad(const LONG loginId, DEV_KEYPAD *keypad,char *resp){
    string url="PUT /ISAPI/SecurityCP/Configuration/keypad/mode?format=json";
    Json::Value root;
    root["KeypadMode"]["mode"]="enter";  
    root["KeypadMode"]["sequence"]=keypad->seq;
    root["KeypadMode"]["deviceType"]=keypad->model;
    string input=root.toStyledString();
 //   printf("ssstring %s\n",input.c_str());
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(loginId,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    if(getJsonResponse(msg,resp)){
        url="GET /ISAPI/SecurityCP/Configuration/keypad/currentAddAsyn?format=json";
        int maxCard=getMaxOf(loginId,"keypadNum");
        int test=false;
        Json::Reader parser;
        Json::Value root1;
        bool bIsParsed;
        string status;
       Json::Value values;
        while(!test){
            if(msg) delete[] msg;
            if(!NET_CMS_ISAPI_GET_BUFF(loginId,(char*)url.c_str(),"./json/JSON_List_SubSys.txt",maxCard,&msg)) return 0;
            bIsParsed=parser.parse(msg,root1);
           //printf("msgggggggg \n%s\n",msg);
            if(!bIsParsed) return 0;
            if(!root1.isMember("Keypad")) return 0;
            values=root1["Keypad"];
            status=values["asynStatus"].asCString();
            if(status!="processing") test=true;
            
  
        }
        strcpy(resp,status.c_str());
        if(status=="success"){
            keypad->id=values["id"].asInt();
            /*card->enabled=values["enabled"].asInt();
            if(values.isMember("name"))
                strcpy(card->name,values["name"].asCString());
            if(values.isMember("seq"))
                strcpy(card->seq,values["seq"].asCString());
            if(values.isMember("cardType"))
                strcpy(card->type,values["cardType"].asCString());
            if(values.isMember("relatedNetUserName"))
                strcpy(card->username,values["relatedNetUserName"].asCString());
            
            */
           return 1;
        } 
        else return 0;
    }
    return 0;
}
bool DB_INSERT_ALL_KEYPAD(const Device *device,DEV_KEYPAD *keypad){
    if(getAllKeypadParam(device->LoginID,keypad)){
        if(keypad->id==-1) return true;
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string  subSystem;
            string supportSub;
            while(keypad){
                subSystem="";
                supportSub="";
                int ID_DB;
                string sqlQuery = "SELECT ID_DB FROM `keypad_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(keypad->id);
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB=res->getInt(1);
                    break;
                }
                if(keypad->subSystem.size()) vectorToString(keypad->subSystem,&subSystem);
                if(keypad->supportLinkageSubSystemList.size()) vectorToString(keypad->supportLinkageSubSystemList,&supportSub);
                if(!test){
                    /// insert keypad  info in DB
                    sqlQuery = "INSERT INTO `keypad_axpro` (ID_EQUIPEMENT, name, seq, subSystem,\
                    id,related,muteMedicalAlarmEnabled,armByKeyEnabled,armWithoutKeyPasswordEnabled,\
                    keypadAttrib,idTimeSegment,enabled,beginTime,endTime,\
                    heartBeatInterval,supportLinkageSubSystemList,activeDelayEnabled,attribute,\
                    company,phoneNo,armAndDisarmAuthorityCfg,alarmBuzzerEnabled,buttonBuzzerEnabled,\
                    backlightBrightness,wakeUpTime,operationMode) VALUES\
                    (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,device->ID_DB_EQUIPEMENT);
                    pstmt->setString(2,keypad->name );
                    pstmt->setString(3,keypad->seq );
                    pstmt->setString(4,subSystem );
                    pstmt->setInt(5,keypad->id);
                    pstmt->setInt(6,keypad->related);
                    pstmt->setInt(7,keypad->muteMedicalAlarmEnabled);
                    pstmt->setInt(8,keypad->armByKeyEnabled);
                    pstmt->setInt(9,keypad->armWithoutKeyPasswordEnabled);
                    pstmt->setString(10,keypad->keypadAttrib);
                    pstmt->setInt(11,keypad->timeSeg->id);
                    pstmt->setInt(12,keypad->timeSeg->enabled);
                    pstmt->setString(13,keypad->timeSeg->beginTime);
                    pstmt->setString(14,keypad->timeSeg->endTime);
                    pstmt->setInt(15,keypad->heartBeatInterval);
                    pstmt->setString(16,supportSub);
                    pstmt->setInt(17,keypad->activeDelayEnabled);
                    pstmt->setString(18,keypad->attribute);
                    pstmt->setString(19,keypad->company);
                    pstmt->setString(20,keypad->phoneNo);
                    pstmt->setString(21,keypad->armAndDisarmAuthorityCfg);
                    pstmt->setInt(22,keypad->alarmBuzzerEnabled);
                    pstmt->setInt(23,keypad->buttonBuzzerEnabled);
                    pstmt->setInt(24,keypad->backlightBrightness);
                    pstmt->setInt(25,keypad->wakeUpTime);
                    pstmt->setString(26,keypad->operationMode);
                    pstmt->execute();
                }
                else{
                    sqlQuery = "UPDATE `keypad_axpro` SET name=?, seq=?, subSystem=?,\
                    related=?,muteMedicalAlarmEnabled=?,armByKeyEnabled=?,armWithoutKeyPasswordEnabled=?,\
                    keypadAttrib=?,idTimeSegment=?,enabled=?,beginTime=?,endTime=?,\
                    heartBeatInterval=?,supportLinkageSubSystemList=?,activeDelayEnabled=?,attribute=?,\
                    company=?,phoneNo=?,armAndDisarmAuthorityCfg=?,alarmBuzzerEnabled=?,buttonBuzzerEnabled=?,\
                    backlightBrightness=?,wakeUpTime=?,operationMode=?\
                    WHERE ID_DB ="+to_string(ID_DB);
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,keypad->name );
                    pstmt->setString(2,keypad->seq );
                    pstmt->setString(3,subSystem );
                    pstmt->setInt(4,keypad->related);
                    pstmt->setInt(5,keypad->muteMedicalAlarmEnabled);
                    pstmt->setInt(6,keypad->armByKeyEnabled);
                    pstmt->setInt(7,keypad->armWithoutKeyPasswordEnabled);
                    pstmt->setString(8,keypad->keypadAttrib);
                    pstmt->setInt(9,keypad->timeSeg->id);
                    pstmt->setInt(10,keypad->timeSeg->enabled);
                    pstmt->setString(11,keypad->timeSeg->beginTime);
                    pstmt->setString(12,keypad->timeSeg->endTime);
                    pstmt->setInt(13,keypad->heartBeatInterval);
                    pstmt->setString(14,supportSub);
                    pstmt->setInt(15,keypad->activeDelayEnabled);
                    pstmt->setString(16,keypad->attribute);
                    pstmt->setString(17,keypad->company);
                    pstmt->setString(18,keypad->phoneNo);
                    pstmt->setString(19,keypad->armAndDisarmAuthorityCfg);
                    pstmt->setInt(20,keypad->alarmBuzzerEnabled);
                    pstmt->setInt(21,keypad->buttonBuzzerEnabled);
                    pstmt->setInt(22,keypad->backlightBrightness);
                    pstmt->setInt(23,keypad->wakeUpTime);
                    pstmt->setString(24,keypad->operationMode);
                    pstmt->executeUpdate();
                }
                keypad=keypad->next;
            }
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_INSERT_ALL_KEYPAD_STATUS(const Device *device,DEV_KEYPAD_STATUS *keypad){
    if(getAllKeypadStatus(device->LoginID,keypad)){
        if(keypad->id==-1) return true;
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            while(keypad){
                int ID_DB;
                string sqlQuery = "SELECT ID_DB FROM `keypad_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(keypad->id);
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB=res->getInt(1);
                    break;
                }
                if(!test){
                    /// insert keypad  info in DB
                    sqlQuery = "INSERT INTO `keypad_axpro` (name, status,tamperEvident,\
                    charge,chargeValue,signal,temperature,isViaRepeater,version,\
                    abnormalOrNot,deviceNo,model,id,ID_EQUIPEMENT) VALUES\
                    (?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    
                    pstmt->setString(1,keypad->name );
                    pstmt->setString(2,keypad->status );
                    pstmt->setString(3,keypad->charge );
                    pstmt->setInt(4,keypad->chargeValue );
                    pstmt->setInt(5,keypad-> signal);
                    pstmt->setInt(6,keypad->temperature );
                    pstmt->setInt(7,keypad->isViaRepeater );
                    pstmt->setString(8,keypad->version );
                    pstmt->setInt(9,keypad->abnormalOrNot );
                    pstmt->setInt(10,keypad->deviceNo );
                    pstmt->setString(11,keypad->model );
                    pstmt->setInt(12,keypad->id );
                    pstmt->setString(13,device->ID_DB_EQUIPEMENT);
                    pstmt->execute();
                }
                else{
                    sqlQuery = "UPDATE `keypad_axpro` SET name=?, status=?,\
                    charge=?,chargeValue=?,keypad_signal=?,temperature=?,isViaRepeater=?,version=?,\
                    abnormalOrNot=?,deviceNo=?,model=?,tamperEvident=?\
                    WHERE ID_DB ="+to_string(ID_DB);
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,keypad->name );
                    pstmt->setString(2,keypad->status );
                    pstmt->setString(3,keypad->charge );
                    pstmt->setInt(4,keypad->chargeValue );
                    pstmt->setInt(5,keypad-> signal);
                    pstmt->setInt(6,keypad->temperature );
                    pstmt->setInt(7,keypad->isViaRepeater );
                    pstmt->setString(8,keypad->version );
                    pstmt->setInt(9,keypad->abnormalOrNot );
                    pstmt->setInt(10,keypad->deviceNo );
                    pstmt->setString(11,keypad->model );
                    pstmt->setInt(12,keypad->tamperEvident );
                    pstmt->executeUpdate();
                }
                keypad=keypad->next;
            }
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_UPDATE_KEYPAD(const Device *device,DEV_KEYPAD *keypad,char *resp){
    if(setKeypadParam(device->LoginID,keypad,resp)){
        return true;
    }
    return false;
}
bool DB_ADD_KEYPAD(const Device *device,DEV_KEYPAD *keypad,char *resp){
    if(addKeypad(device->LoginID,keypad,resp)){
        return true;
    }
    return false;
}
/************KEYFOB****************/
//Get keyfob configuration capability
bool getKeyfobConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/remoteCtrl/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ZonesCap.txt")) return true; 
    return false;
}
//Get parameters of all key
int getAllKeyfobParam(const LONG loginId, DEV_KEYFOB *keyfobList){
    if(getKeyfobConfigCap(loginId)){
        int maxKeyfob=getMaxOf(loginId,"remoteCtrlNum");
        string url="GET /ISAPI/SecurityCP/Configuration/remoteCtrl?format=json";
        //string url="GET /ISAPI/SecurityCP/status/remoteStatus?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(loginId,(char*)url.c_str(),"./json/JSON_List_RemoteCtrl.txt",maxKeyfob,&msg);
        //status
        char *msg1=nullptr;
        url="GET /ISAPI/SecurityCP/status/remoteStatus?format=json";
        NET_CMS_ISAPI_GET_BUFF(loginId,(char*)url.c_str(),"./json/JSON_List_RemoteCtrl.txt",maxKeyfob,&msg1);
        //cerr<<"keyfob "<<msg<<endl;
        Json::Reader parser,parser1;
        Json::Value root,root1;
        if(parser.parse(msg,root) && parser1.parse(msg1,root1) && root.isMember("List") && root1.isMember("RemoteList")){
            const Json::Value values=root["List"];
            int size=values.size();
            if(size==0) return 1;
            DEV_KEYFOB *current,*previous;
            current=keyfobList;
            previous=keyfobList;
            int i=0;
            const Json::Value values2=root1["RemoteList"];
            while(i<size){
                if(!current){
                current=new DEV_KEYFOB();
                previous->next=current;
                previous=current;
                }
                if(values[i].isMember("RemoteCtrl")){
                    const Json::Value values1=values[i]["RemoteCtrl"];
                    current->id=values1["id"].asInt();
                    current->enabled=values1["enabled"].asInt();
                    if(values1.isMember("name"))
                        strcpy(current->name,values1["name"].asCString());
                    if(values1.isMember("seq"))
                        strcpy(current->seq,values1["seq"].asCString());
                    if(values1.isMember("relatedNetUserName"))
                        strcpy(current->relatedNetUserName,values1["relatedNetUserName"].asCString());
                    int j=0;
                    int size1=values1["subSystem"].size();
                    while(j<size1){
                        current->subSystem.push_back(values1["subSystem"][j].asInt());                       
                        j++;
                    }
                    j=0;
                    size1=values1["supportLinkageSubSystemList"].size();
                    while(j<size1){ 
                        current->supportLinkageSubSystemList.push_back(values1["supportLinkageSubSystemList"][j].asInt());
                        j++;
                    }
                    j=0;
                    size1=values1["SelKeyList"].size();
                    while(j<size1){ 
                        if(values1["SelKeyList"][j].isMember("SelKey") && values1["SelKeyList"][j]["SelKey"].isMember("func"))
                        current->SelKeyList[values1["SelKeyList"][j]["SelKey"]["key"].asString()]=values1["SelKeyList"][j]["SelKey"]["func"].asString();
                        j++;
                    }
                    j=0;
                    size1=values1["CombKeyList"].size();
                    while(j<size1){ 
                        if(values1["CombKeyList"][j].isMember("CombKey") && values1["CombKeyList"][j]["CombKey"].isMember("func"))
                        current->CombKeyList[values1["CombKeyList"][j]["CombKey"]["keys"].asString()]=values1["CombKeyList"][j]["CombKey"]["func"].asString();
                        j++;
                    }
                    
                }
                if(values2[i].isMember("Remote") && values[i]["RemoteCtrl"]["id"]==values2[i]["Remote"]["id"]){
                    const Json::Value values1=values2[i]["Remote"];
                    if(values1.isMember("charge"))
                        strcpy(current->charge,values1["charge"].asCString());
                    if(values1.isMember("model"))
                        strcpy(current->model,values1["model"].asCString());
                    if(values1.isMember("version"))
                        strcpy(current->version,values1["version"].asCString());
                    current->abnormalOrNot=values1["abnormalOrNot"].asInt();
                }
                i++;
                current=current->next;
            }
            if(msg) delete[]msg;
            msg=nullptr;
            int maxUser=getMaxOf(loginId,"userNum");
            url="GET /ISAPI/Security/users";
            NET_CMS_ISAPI_GET_BUFF(loginId,(char*)url.c_str(),"./xml/XML_UserList.xml",maxUser,&msg);
            //printf("message\n%s\n",msg);
            if(msg!=nullptr){
                
                try{
                    xml_node<> *root_node,*card_node,*keyfob_node;
                    xml_document<> doc;
                    doc.parse<0>(&msg[0]);
                    root_node=doc.first_node("UserList");
                    if(root_node){
                        for(xml_node<> *user_node=root_node->first_node("User");user_node;user_node=user_node->next_sibling()){
                            if(user_node->first_node("userName"))
                            keyfobList->names[atoi(user_node->first_node("id")->value())]=user_node->first_node("userName")->value();
                        }
                    }
                }
                catch (const rapidxml::parse_error& e){
                    cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;  
                }
            }
            return 1;
         
        }
    }
    return 0;
}
int setKeyfobParam(const LONG lLoginID, DEV_KEYFOB *keyfob,char *resp){
    if(getKeyfobConfigCap(lLoginID)){
        Json::Value root;
        //Json::Value values=root["Manage"];
        root["RemoteCtrl"]["id"]=keyfob->id;
        root["RemoteCtrl"]["name"]=string(keyfob->name);
        root["RemoteCtrl"]["enabled"]=intToBool(keyfob->enabled);
        root["RemoteCtrl"]["relatedNetUserName"]=string(keyfob->relatedNetUserName);
        root["RemoteCtrl"]["seq"]=string(keyfob->seq);
        int size=keyfob->subSystem.size();
        if (size == 0) {
        root["RemoteCtrl"]["subSystem"] = Json::Value(Json::arrayValue);
        } else {
        int j=0;
        while(j<size){
            root["RemoteCtrl"]["subSystem"][j]=keyfob->subSystem[j];
            j++;
        }
        }
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/remoteCtrl/"+to_string(keyfob->id)+"?format=json";
        //NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        //return getJsonResponse(msg,resp);
    }
    return 0;
}
//dDB
bool DB_INSERT_ALL_KEYFOB(const Device *device,DEV_KEYFOB *keyfob){
    if(getAllKeyfobParam(device->LoginID,keyfob)){
        if(keyfob->id==-1) return true;
         std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string  subSystem;
            string supportSub;
            while (keyfob){
                subSystem="";
                supportSub="";
                int ID_DB;
                string sqlQuery = "SELECT ID_DB FROM `RemoteCtrl_axpro` WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(keyfob->id);
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB=res->getInt(1);
                    break;
                }
                if(keyfob->subSystem.size()) vectorToString(keyfob->subSystem,&subSystem);
                if(keyfob->supportLinkageSubSystemList.size()) vectorToString(keyfob->supportLinkageSubSystemList,&supportSub);
                if(!test){
                    /// insert new keyfob info in DB
                    sqlQuery = "INSERT INTO `RemoteCtrl_axpro` (ID_EQUIPEMENT, name, seq,id,\
                    relatedNetUserName,subSystem,enabled,supportLinkageSubSystemList,model,charge,version,abnormalOrNot) VALUES\
                    (?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,device->ID_DB_EQUIPEMENT);
                    pstmt->setString(2,keyfob->name );
                    pstmt->setString(3,keyfob->seq );
                    pstmt->setInt(4,keyfob->id );
                    pstmt->setString(5,keyfob->relatedNetUserName);
                    pstmt->setString(6,subSystem);
                    pstmt->setInt(7,keyfob->enabled);
                    pstmt->setString(8,supportSub);
                    pstmt->setString(9,keyfob->model);
                    pstmt->setString(10,keyfob->charge);
                    pstmt->setString(11,keyfob->version);
                    pstmt->setInt(12,keyfob->abnormalOrNot);
                    pstmt->execute();
                }
                else{
                    //update
                    sqlQuery = "UPDATE `RemoteCtrl_axpro` SET name=?, seq=?,relatedNetUserName=?,subSystem=?,enabled=?,supportLinkageSubSystemList=?\
                    ,model=?,charge=?,version=?,abnormalOrNot=?\
                    WHERE ID_DB ="+to_string(ID_DB);
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,keyfob->name );
                    pstmt->setString(2,keyfob->seq );
                    pstmt->setString(3,keyfob->relatedNetUserName);
                    pstmt->setString(4,subSystem);
                    pstmt->setInt(5,keyfob->enabled);
                    pstmt->setString(6,supportSub);
                    pstmt->setString(7,keyfob->model);
                    pstmt->setString(8,keyfob->charge);
                    pstmt->setString(9,keyfob->version);
                    pstmt->setInt(10,keyfob->abnormalOrNot);
                    pstmt->executeUpdate();
                }
                keyfob=keyfob->next;
            }
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
//update keyfob
bool DB_UPDATE_KEYFOB(const Device *device,DEV_KEYFOB *keyfob,char *resp){
    if(setKeyfobParam(device->LoginID,keyfob,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string  subSystem;
            if(keyfob->subSystem.size()) vectorToString(keyfob->subSystem,&subSystem);
            string sqlQuery = "UPDATE `RemoteCtrl_axpro` SET name=?, seq=?,relatedNetUserName=?,subSystem=?,enabled=?\
            WHERE ID_EQUIPEMENT ='"+string(device->ID_DB_EQUIPEMENT)+"' AND id="+to_string(keyfob->id);
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,keyfob->name );
            pstmt->setString(2,keyfob->seq );
            pstmt->setString(3,keyfob->relatedNetUserName);
            pstmt->setString(4,subSystem);
            pstmt->setInt(5,keyfob->enabled);
            pstmt->executeUpdate();
            con->close();
            return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
/***********************/
//Get  card reader configuration capability
bool getCardReaderConfigCap(const LONG lLoginID){
    //char url[]="GET /ISAPI/SecurityCP/Configuration/cardReader/capabilities?format=json";
    char url[]="GET /ISAPI/SecurityCP/Configuration/cardReader/mode/capabilities?format=json";
    char* msg=NET_CMS_ISAPI_GET_CAP_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt");
    //printf("card reader %s\n",msg);
    
    return true;
}
//Get  transmitter configuration capability
bool getTransmitterConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/transmitter/paramCfg/capabilities?format=json";
    //char* msg=NET_CMS_ISAPI_GET_CAP_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt");
   
    //if(!msg) return false;
    ////////////////
    char url1[]="GET /ISAPI/SecurityCP/Configuration/transmitter/mode/capabilities?format=json";
    //char* msg1=NET_CMS_ISAPI_GET_CAP_BUFF(lLoginID,url1,"./json/JSON_ZonesCap.txt");
  

    return true;
}
/************************************************/
//Get  IPC configuration capability
bool getIPCConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Zone/IPC/channels/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ZonesCap.txt")) return true;
    return false;
}
vector<int> getChannels(const LONG LloginID){
    vector<int> chan;
    char *msg =nullptr;
    char *url=nullptr;
    DEV_IPC *current;
    DEV_IPC *prev; 
    int size;
    //get max number of channel
    size=strlen("GET /ISAPI/SecurityCP/Zone/IPC/channels/capabilities?format=json");
    url=new char[size+1];
    strcpy(url,"GET /ISAPI/SecurityCP/Zone/IPC/channels/capabilities?format=json");
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/JSON_ZonesCap.txt",1,&msg);
    Json::Reader parser;
    Json::Value root;
    int maxChan=0;
    //printf("msg cap %s\n",msg);
    bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);        
    if(bIsParsed){
        if(root.isMember("channelID")){
            const Json::Value values=root["channelID"];
            maxChan=values["@max"].asInt();
        }
    }
    //printf("size %d\n",maxChan);
    if(url) delete[] url; url=nullptr;
    if(msg) delete[]msg; msg=nullptr; 
    ////////
 
    size=strlen("GET /ISAPI/SecurityCP/Zone/IPC/channels?format=json");
    url=new char[size+1];
    strcpy(url,"GET /ISAPI/SecurityCP/Zone/IPC/channels?format=json");
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/IPC.txt",maxChan*maxChan,&msg);
    //printf("message0\n%s\n",msg);
    if(msg){
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root); 
                
        if(bIsParsed){
            if(root.isMember("List")){
                const Json::Value values=root["List"];
                int size1=values.size();
                int i=0;
                while(i<size1){
                    chan.push_back(values[i]["channelID"].asInt());
                    i++;
                }
            }
        }
    }
    return chan;
}
int getAllIPCsParam(const LONG LloginID,DEV_IPC *ipc_list){
    //
    char *msg =nullptr;
    char *url=nullptr;
    DEV_IPC *current;
    DEV_IPC *prev; 
    int size;
    //get max number of channel
    size=strlen("GET /ISAPI/SecurityCP/Zone/IPC/channels/capabilities?format=json");
    url=new char[size+1];
    strcpy(url,"GET /ISAPI/SecurityCP/Zone/IPC/channels/capabilities?format=json");
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/JSON_ZonesCap.txt",1,&msg);
    Json::Reader parser;
    Json::Value root;
    int maxChan=0;
    //printf("msg cap %s\n",msg);
    bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);        
    if(bIsParsed){
        if(root.isMember("channelID")){
            const Json::Value values=root["channelID"];
            maxChan=values["@max"].asInt();
        }
    }
    //printf("size %d\n",maxChan);
    if(url) delete[] url; url=nullptr;
    if(msg) delete[]msg; msg=nullptr; 
    ////////
 
    size=strlen("GET /ISAPI/SecurityCP/Zone/IPC/channels?format=json");
    url=new char[size+1];
    strcpy(url,"GET /ISAPI/SecurityCP/Zone/IPC/channels?format=json");
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/IPC.txt",maxChan*maxChan,&msg);
    printf("message0\n%s\n",msg);
    if(msg){
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root); 
                
        if(bIsParsed){
            if(root.isMember("List")){
                const Json::Value values=root["List"];
                int size1=values.size();
                if(size1==0) return 1;           
                current=ipc_list;
                prev =ipc_list;
                int i=0;
                while(i<size1){
                    if(current==nullptr){
                        DEV_IPC *newIpc = new DEV_IPC();
                        current=newIpc;
                        prev->next=current;
                        prev=current;
                    }
                    if(values[i].isMember("name"))
                        strcpy(current->name,values[i]["name"].asCString());
                    if(values[i].isMember("armMode"))
                        strcpy(current->armMode,values[i]["armMode"].asCString());
                    if(values[i].isMember("zoneType"))
                        strcpy(current->zoneType,values[i]["zoneType"].asCString());
                    if(values[i].isMember("timeoutType"))
                        strcpy(current->timeoutType,values[i]["timeoutType"].asCString());
                    current->channelID=values[i]["channelID"].asInt();
                    current->enterDelay=values[i]["enterDelay"].asInt();
                    current->exitDelay=values[i]["exitDelay"].asInt();
                    current->stayArmDelayTime=values[i]["stayArmDelayTime"].asInt();
                    current->reportSendDelayTime=values[i]["reportSendDelayTime"].asInt();
                    current->reportSendDelayTimeEnabled=values[i]["reportSendDelayTimeEnabled"].asInt();
                    current->timeout=values[i]["timeout"].asInt();
                    current->stayAwayEnabled=values[i]["stayAwayEnabled"].asInt();
                    current->silentEnabled=values[i]["silentEnabled"].asInt();
                    int size2=values[i]["supportLinkageSubSystemList"].size();
                    if(size2>0){
                     
                        int j=0;
                        while(j<size2){
                            current->supportLinkageSubSystemList.push_back(values[i]["supportLinkageSubSystemList"][j].asInt());
                            j++;
                        }

                    }
                    size2=values[i]["linkageSubSystemList"].size();
                    if(size2>0){
                   
                        int j=0;
                        while(j<size2){
                            current->linkageSubSystemList.push_back(values[i]["linkageSubSystemList"][j].asInt());
                            j++;
                        }

                    }
                    if(values[i].isMember("CrossZoneCfg")){
                        current->isLinkageZone=values[i]["CrossZoneCfg"]["isLinkageZone"].asInt();
                        current->linkageTime=values[i]["CrossZoneCfg"]["linkageTime"].asInt();
                        size2=values[i]["CrossZoneCfg"]["supportLinkageZoneList"].size();
                        if(size2>0){

                        int j=0;
                        while(j<size2){
                            current->supportLinkageZoneList.push_back(values[i]["CrossZoneCfg"]["supportLinkageZoneList"][j].asInt());
                            j++;
                        }
                        }
                        size2=values[i]["CrossZoneCfg"]["alreadyLinkageZoneList"].size();
                        if(size2>0){

                        int j=0;
                        while(j<size2){
                            current->alreadyLinkageZoneList.push_back(values[i]["CrossZoneCfg"]["alreadyLinkageZoneList"][j].asInt());
                            j++;
                        }
 
                        }
                        size2=values[i]["CrossZoneCfg"]["linkageZoneList"].size();
                        if(size2>0){

                        int j=0;
                        while(j<size2){
                            current->linkageZoneList.push_back(values[i]["CrossZoneCfg"]["linkageZoneList"][j].asInt());
                            j++;
                        }
 
                        }
                    }
                    
                    i++;
                    current=current->next;

                }
            }
        }
        if(msg) delete[] msg; msg=nullptr;
    }
    if(url) delete[] url; url=nullptr;
    /////////////////
    /*size=strlen("GET /ISAPI/ContentMgmt/InputProxy/channels/capabilities");
    url=new char[size+1];
    strcpy(url,"GET /ISAPI/ContentMgmt/InputProxy/channels/capabilities");
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/IPC.txt",maxChan*maxChan,&msg);
    printf("message1\n%s\n",msg);*/
    if(msg) delete[] msg; msg=nullptr;
 
    if(url) delete[] url; url=nullptr;
    current=ipc_list;
    prev =ipc_list;
    //if(current!=nullptr) printf("something wrong %d\n",current->channelID);
    size=strlen("GET /ISAPI/ContentMgmt/InputProxy/channels");
    url=new char[size+1];
    strcpy(url,"GET /ISAPI/ContentMgmt/InputProxy/channels");
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/IPC.txt",maxChan*maxChan,&msg);
    //printf("message1\n%s\n",msg);
    if(msg){
        xml_node<> *root_node;
        xml_document<> doc;
        try{
            doc.parse<0>(&msg[0]);
            root_node=doc.first_node("InputProxyChannelList");
            if(root_node){
                for(xml_node<> *ipc_node=root_node->first_node("InputProxyChannel");ipc_node;ipc_node=ipc_node->next_sibling()){
                    if(current==nullptr){
                
                        current=new DEV_IPC();
                        prev->next=current;
                        prev=current;
                    }

                    if(ipc_node->first_node("sourceInputPortDescriptor") && current->channelID==atoi(ipc_node->first_node("id")->value())){
                        xml_node<> *ipc1_node=ipc_node->first_node("sourceInputPortDescriptor");
                        if(ipc1_node->first_node("managePortNo")) 
                            current->managePortNo=atoi(ipc1_node->first_node("managePortNo")->value());
                        if(ipc1_node->first_node("srcInputPort")) 
                            current->srcInputPort=atoi(ipc1_node->first_node("srcInputPort")->value());
                        if(ipc1_node->first_node("adminProtocol"))
                            strcpy(current->adminProtocol,ipc1_node->first_node("adminProtocol")->value());
                        if(ipc1_node->first_node("addressingFormatType"))
                            strcpy(current->addressingFormatType,ipc1_node->first_node("addressingFormatType")->value());
                        if(ipc1_node->first_node("ipAddress"))
                            strcpy(current->ipAddress,ipc1_node->first_node("ipAddress")->value());
                        if(ipc1_node->first_node("hostName"))
                            strcpy(current->hostname,ipc1_node->first_node("hostName")->value());
                        if(ipc1_node->first_node("userName"))
                            strcpy(current->userName,ipc1_node->first_node("userName")->value());
                    } 
                    //Status
                    char *msg1;
                    string url_str="GET /ISAPI/ContentMgmt/InputProxy/channels/"+to_string(current->channelID)+"/status";
                    NET_CMS_ISAPI_GET_BUFF(LloginID,(char*)url_str.c_str(),"./json/IPC.txt",maxChan*maxChan,&msg1);
                    //printf("message2\n%s\n",msg1);
                    if(msg1){
                        xml_node<> *ipc_node;
                        xml_document<> doc1;
                        doc1.parse<0>(&msg1[0]);
                        ipc_node=doc1.first_node("InputProxyChannelStatus");
                        if(ipc_node->first_node("online")){
                        if(strcmp(ipc_node->first_node("online")->value(),"true")) current->online=0;
                        else current->online=1;
                        }
                        if(ipc_node->first_node("chanDetectResult"))
                                strcpy(current->chanDetectResult,ipc_node->first_node("chanDetectResult")->value());
                        if(ipc_node->first_node("streamingProxyChannelIdList")){
                            xml_node<> *ipc1_node=ipc_node->first_node("streamingProxyChannelIdList");
                            if(ipc1_node->first_node("streamingProxyChannelId")) 
                                current->streamingProxyChannelId=atoi(ipc1_node->first_node("streamingProxyChannelId")->value());
                        } 
                    }
                    current=current->next;
                }
                                    
            }
        }
        catch (const rapidxml::parse_error& e){
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;
            
        }
    }
    
    /*if(url) delete[] url; url=nullptr;
    if(msg) delete[]msg; msg=nullptr; 
    /////////////////
    current=ipc_list;
    prev =ipc_list;
    size=strlen("GET /ISAPI/ContentMgmt/InputProxy/channels/status");
    url=new char[size+1];
    strcpy(url,"GET /ISAPI/ContentMgmt/InputProxy/channels/status");
    NET_CMS_ISAPI_GET_BUFF(LloginID,url,"./json/IPC.txt",maxChan*maxChan,&msg);
    printf("message2\n%s\n",msg);
    if(msg){
        xml_node<> *root_node;
        xml_document<> doc;
        try{
            doc.parse<0>(&msg[0]);
            root_node=doc.first_node("InputProxyChannelStatusList");
            if(root_node){
                for(xml_node<> *ipc_node=root_node->first_node("InputProxyChannelStatus");ipc_node;ipc_node=ipc_node->next_sibling()){
                    if(current==nullptr){
                        current=new DEV_IPC;
                        prev->next=current;
                        prev=current;
                    }
                    if(ipc_node->first_node("id")) 
                            current->channelID=atoi(ipc_node->first_node("id")->value());
                    if(ipc_node->first_node("online")){
                        if(strcmp(ipc_node->first_node("online")->value(),"true")) current->online=0;
                        else current->online=1;
                    }
                    if(ipc_node->first_node("chanDetectResult"))
                            strcpy(current->chanDetectResult,ipc_node->first_node("chanDetectResult")->value());
                    if(ipc_node->first_node("streamingProxyChannelIdList")){
                        xml_node<> *ipc1_node=ipc_node->first_node("streamingProxyChannelIdList");
                        if(ipc1_node->first_node("streamingProxyChannelId")) 
                            current->streamingProxyChannelId=atoi(ipc1_node->first_node("streamingProxyChannelId")->value());
                    } 
                            
                
                
                    current=current->next;
                }
            }                       
        }
        catch (const rapidxml::parse_error& e){
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            //return 0;
            
        }
    }*/
    
    
    return 1;

}
int getIPCStream(const LONG lLoginID,DEV_IPC_STREAM *stream){
    char *msg;
    string url1="GET /ISAPI/Streaming/channels/"+to_string(stream->id)+"/capabilities";
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url1.c_str(),"./xml/XML_StreamingChannelList.xml",4,&msg);
    //printf("message capp\n%s\n",msg);
    if(msg){
        xml_node<> *ipc_node;
        xml_document<> doc;
        try{
            doc.parse<0>(&msg[0]);
            ipc_node=doc.first_node("StreamingChannel");
            if(ipc_node->first_node("Video")){
                    xml_node<> *ipc1_node=ipc_node->first_node("Video");
                    if(ipc1_node->first_node("videoResolutionWidth")){
                        xml_attribute<> *opt_attribute = ipc1_node->first_node("videoResolutionWidth")->first_attribute("opt");
                        if (opt_attribute) 
                            stream->width= opt_attribute->value();
                    }
                    if(ipc1_node->first_node("videoResolutionHeight")) {
                        xml_attribute<> *opt_attribute = ipc1_node->first_node("videoResolutionHeight")->first_attribute("opt");
                        if (opt_attribute) 
                            stream->heigh= opt_attribute->value();
                    }
            }
        }
        catch (const rapidxml::parse_error& e){
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;
        }
    }
    if(msg) delete[] msg;    
    msg=nullptr;
    string url="GET /ISAPI/Streaming/channels/"+to_string(stream->id);
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_StreamingChannelList.xml",4,&msg);
   // printf("message3\n%s\n",msg);
    if(msg){
        xml_node<> *ipc_node;
        xml_document<> doc;
        try{
            doc.parse<0>(&msg[0]);
            ipc_node=doc.first_node("StreamingChannel");
            if(ipc_node){
                if(ipc_node->first_node("enabled")){
                    if(strcmp(ipc_node->first_node("enabled")->value(),"true")) stream->stream_enabled=0;
                    else stream->stream_enabled=1;
                }
                if(ipc_node->first_node("channelName"))
                        strcpy(stream->channelName,ipc_node->first_node("channelName")->value());
                if(ipc_node->first_node("Video")){
                    xml_node<> *ipc1_node=ipc_node->first_node("Video");
                    if(ipc1_node->first_node("enabled")){
                        if(strcmp(ipc1_node->first_node("enabled")->value(),"true")) stream->video_enabled=0;
                        else stream->video_enabled=1;
                    }
                    if(ipc1_node->first_node("videoInputChannelID")) 
                        stream->videoInputChannelID=atoi(ipc1_node->first_node("videoInputChannelID")->value());
                    if(ipc1_node->first_node("videoResolutionWidth")) 
                        stream->videoResolutionWidth=atoi(ipc1_node->first_node("videoResolutionWidth")->value());
                    if(ipc1_node->first_node("videoResolutionHeight")) 
                        stream->videoResolutionHeight=atoi(ipc1_node->first_node("videoResolutionHeight")->value());
                    if(ipc1_node->first_node("constantBitRate")) 
                        stream->constantBitRate=atoi(ipc1_node->first_node("constantBitRate")->value());
                    if(ipc1_node->first_node("fixedQuality")) 
                        stream->fixedQuality=atoi(ipc1_node->first_node("fixedQuality")->value());
                    if(ipc1_node->first_node("maxFrameRate")) 
                        stream->maxFrameRate=atoi(ipc1_node->first_node("maxFrameRate")->value());
                    if(ipc1_node->first_node("vbrUpperCap")) 
                        stream->vbrUpperCap=atoi(ipc1_node->first_node("vbrUpperCap")->value());
                    if(ipc1_node->first_node("vbrLowerCap")) 
                        stream->vbrLowerCap=atoi(ipc1_node->first_node("vbrLowerCap")->value());
                    if(ipc1_node->first_node("videoCodecType"))
                        strcpy(stream->videoCodecType,ipc1_node->first_node("videoCodecType")->value());
                    if(ipc1_node->first_node("videoQualityControlType"))
                        strcpy(stream->videoQualityControlType,ipc1_node->first_node("videoQualityControlType")->value());
                    if(ipc1_node->first_node("snapShotImageType"))
                        strcpy(stream->snapShotImageType,ipc1_node->first_node("snapShotImageType")->value());
                }
                if(ipc_node->first_node("Audio")){
                    xml_node<> *ipc1_node=ipc_node->first_node("Audio");
                    if(ipc1_node->first_node("enabled")){
                        if(strcmp(ipc1_node->first_node("enabled")->value(),"true")) stream->audio_enabled=0;
                        else stream->audio_enabled=1;
                    }
                    if(ipc1_node->first_node("audioInputChannelID")) 
                        stream->audioInputChannelID=atoi(ipc1_node->first_node("audioInputChannelID")->value());
                    if(ipc1_node->first_node("audioCompressionType"))
                        strcpy(stream->audioCompressionType,ipc1_node->first_node("audioCompressionType")->value());
                }      
            }                       
        }
        catch (const rapidxml::parse_error& e){
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;
            
        }
    } 
    if(msg) delete[] msg;
    msg=nullptr;
    //event recorder
    Json::Reader parser,parser1;
    Json::Value root,root1;
    url="GET /ISAPI/SecurityCP/Configuration/eventRecord/channels/"+to_string(stream->id)+"/capabilities?format=json";
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_EventRecord.txt",4,&msg);
   // printf("cap\n%s\n",msg);
    if(msg){
        bool bIsParsed=parser1.parse(msg,root1); 
        if(bIsParsed){
            if(root1.isMember("EventRecordCap")){
                const Json::Value values=root1["EventRecordCap"];
                stream->after.push_back(values["afterRecordTime"]["@max"].asInt());
                stream->after.push_back(values["afterRecordTime"]["@min"].asInt());
                stream->front.push_back(values["frontRecordTime"]["@max"].asInt());
                stream->front.push_back(values["frontRecordTime"]["@min"].asInt());
            }
        }
    }
    if(msg) delete[] msg;
    msg=nullptr;
    url="GET /ISAPI/SecurityCP/Configuration/eventRecord/channels/"+to_string(stream->id)+"?format=json";
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_EventRecord.txt",4,&msg);
    //printf("message4\n%s\n",msg);
    if(msg){
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root); 
        if(bIsParsed){
            if(root.isMember("EventRecord")){
                const Json::Value values=root["EventRecord"];
                stream->frontRecordTime=values["frontRecordTime"].asInt();
                stream->afterRecordTime=values["afterRecordTime"].asInt();
            }
        }
        //delete[] msg1;msg1=nullptr;
    }
    return 1;
}
int setIPCParam(const LONG lLoginID,DEV_IPC *ipc,char *resp){
        Json::Value root;
        //Json::Value values=root["Manage"];
        root["channelID"]=ipc->channelID;
        root["name"]=ipc->name;
        /*if (ipc->supportLinkageSubSystemList.size() == 0) {
        root["supportLinkageSubSystemList"] = Json::Value(Json::arrayValue);
        } else {
        int j=0;
        while(j<ipc->supportLinkageSubSystemList.size()){
            root["supportLinkageSubSystemList"][j]=ipc->supportLinkageSubSystemList[j];
            j++;
        }
        }*/
        if (ipc->linkageSubSystemList.size() == 0) {
        root["linkageSubSystemList"] = Json::Value(Json::arrayValue);
        } else {
        
        int j=0;
        while(j<ipc->linkageSubSystemList.size()){
            root["linkageSubSystemList"][j]=ipc->linkageSubSystemList[j];
            j++;
        }
        }
        root["armMode"]=ipc->armMode;
        root["zoneType"]=ipc->zoneType;
        root["enterDelay"]=ipc->enterDelay;
        root["exitDelay"]=ipc->exitDelay;
        root["stayArmDelayTime"]=ipc->stayArmDelayTime;
        //reprt is giving UKCert error 
        root["reportSendDelayTime"]=ipc->reportSendDelayTime;
        root["reportSendDelayTimeEnabled"]=intToBool(ipc->reportSendDelayTimeEnabled);
        root["timeoutType"]=ipc->timeoutType;
        root["timeout"]=ipc->timeout;
        root["stayAwayEnabled"]=intToBool(ipc->stayAwayEnabled);
        root["silentEnabled"]=intToBool(ipc->silentEnabled);
        root["CrossZoneCfg"]["isLinkageZone"]=intToBool(ipc->isLinkageZone);
        
        /*if (ipc->supportLinkageZoneList.size() == 0) {
        root["CrossZoneCfg"]["supportLinkageZoneList"] = Json::Value(Json::arrayValue);
        } else {
        int j=0;
        while(j<ipc->supportLinkageZoneList.size()){
            root["CrossZoneCfg"]["supportLinkageZoneList"][j]=ipc->supportLinkageZoneList[j];
            j++;
        }
        }*/
        if (ipc->linkageZoneList.size() == 0) {
        root["CrossZoneCfg"]["linkageZoneList"] = Json::Value(Json::arrayValue);
        } else {
        root["CrossZoneCfg"]["linkageTime"]=ipc->linkageTime;
        int j=0;
        while(j<ipc->linkageZoneList.size()){
            root["CrossZoneCfg"]["linkageZoneList"][j]=ipc->linkageZoneList[j];
            j++;
        }
        }
        
        string input=root.toStyledString();
        char *msg=nullptr;

        string url="PUT /ISAPI/SecurityCP/Zone/IPC/channels/"+to_string(ipc->channelID)+"?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        ///
        url="PUT /ISAPI/ContentMgmt/InputProxy/channels/"+to_string(ipc->channelID);
        xml_document<> doc;
        xml_node<>* root1 = doc.allocate_node(node_element, "InputProxyChannel");
        doc.append_node(root1);
        xml_node<>* child = doc.allocate_node(node_element, "id",to_string(ipc->channelID).c_str());
        root1->append_node(child);
        xml_node<>* child1 = doc.allocate_node(node_element, "sourceInputPortDescriptor");
        root1->append_node(child1);
        xml_node<>* child2 = doc.allocate_node(node_element, "adminProtocol",ipc->adminProtocol);
        child1->append_node(child2);
        xml_node<>* child3 = doc.allocate_node(node_element, "ipAddress",ipc->ipAddress);
        child1->append_node(child3);
        xml_node<>* child4 = doc.allocate_node(node_element, "srcInputPort",to_string(ipc->srcInputPort).c_str());
        child1->append_node(child4);
        xml_node<>* child5 = doc.allocate_node(node_element, "addressingFormatType",ipc->addressingFormatType);
        child1->append_node(child5);
        xml_node<>* child6 = doc.allocate_node(node_element, "managePortNo",to_string(ipc->managePortNo).c_str());
        child1->append_node(child6);
        xml_node<>* child7 = doc.allocate_node(node_element, "userName",ipc->userName);
        child1->append_node(child7);
        xml_node<>* child8 = doc.allocate_node(node_element, "password",ipc->password);
        child1->append_node(child8);
        std::string xml_as_string;
        rapidxml::print(std::back_inserter(xml_as_string), doc);
        char *msg1=nullptr;
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg1);
        char *resp1=new char[128];
        int test1=getJsonResponse(msg,resp1);
        char *resp2=new char[128];
        int test2=getJsonResponse(msg,resp2);
        if(!test1) strcpy(resp,resp1);
        else strcpy(resp,resp2);
        return test1 && test2;
}
int setIPCStream(const LONG lLoginID,DEV_IPC_STREAM *stream,char *resp){
    Json::Value root;
        //Json::Value values=root["Manage"];
        root["EventRecord"]["id"]=stream->id;
        root["EventRecord"]["frontRecordTime"]=stream->frontRecordTime;
        root["EventRecord"]["afterRecordTime"]=stream->afterRecordTime;
        
        string input=root.toStyledString();
        char *msg=nullptr;

        string url="PUT /ISAPI/SecurityCP/Configuration/eventRecord/channels/"+to_string(stream->id)+"?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        //get old stream
        char *msg2=nullptr;
        url="GET /ISAPI/Streaming/channels/"+to_string(stream->id);
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_StreamingChannelList.xml",4,&msg2);
        // printf("message3\n%s\n",msg);
        if(msg2){
            xml_node<> *ipc_node;
            xml_document<> doc;
            try{
                
                doc.parse<0>(const_cast<char*>(msg2));
                ipc_node=doc.first_node("StreamingChannel");
                if(ipc_node){
                    if(ipc_node->first_node("Video")){
                        xml_node<> *ipc1_node=ipc_node->first_node("Video");
                        
                        if(xml_node<> *n1=ipc1_node->first_node("videoResolutionWidth")){ 
                            char *value=doc.allocate_string(to_string(stream->videoResolutionWidth).c_str());
                            ipc1_node->remove_node(n1);
                            rapidxml::xml_node<>* newNode = doc.allocate_node(rapidxml::node_element, "videoResolutionWidth", value);
                            ipc1_node->append_node(newNode);
                        }
                        if(xml_node<> * n2=ipc1_node->first_node("videoResolutionHeight")){ 
                            char *value=doc.allocate_string(to_string(stream->videoResolutionHeight).c_str());
                            ipc1_node->remove_node(n2);
                            rapidxml::xml_node<>* newNode = doc.allocate_node(rapidxml::node_element, "videoResolutionHeight", value);
                            ipc1_node->append_node(newNode);
                        }   
                        if(xml_node<> * n3=ipc1_node->first_node("constantBitRate")){ 
                            char *value=doc.allocate_string(to_string(stream->constantBitRate).c_str());
                            ipc1_node->remove_node(n3);
                            rapidxml::xml_node<>* newNode = doc.allocate_node(rapidxml::node_element, "constantBitRate", value);
                            ipc1_node->append_node(newNode);
                        }
                        if(xml_node<> * n4=ipc1_node->first_node("videoQualityControlType")){
                            char *value=doc.allocate_string(stream->videoQualityControlType);
                            ipc1_node->remove_node(n4);
                            rapidxml::xml_node<>* newNode = doc.allocate_node(rapidxml::node_element, "videoQualityControlType", value);
                            ipc1_node->append_node(newNode);
                        }   
                        url="PUT /ISAPI/Streaming/channels/"+to_string(stream->id);
                        std::string updatedXml;
                        char *msg1=nullptr;
                        rapidxml::print(std::back_inserter(updatedXml), doc, 0);
                        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),updatedXml,"./xml/XML_ResponseStatus.xml",&msg1);
                        char *resp1=new char[128];
                        int test1=getJsonResponse(msg,resp1);
                        char *resp2=new char[128];
                        int test2=getXmlResponse(msg1,resp2);
                        if(!test1) strcpy(resp,resp1);
                        else strcpy(resp,resp2);
                        return test1 && test2;
                    }
                    
                }
            }
            catch (const rapidxml::parse_error& e){
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;    
            }
        }
        ///
        url="PUT /ISAPI/Streaming/channels/"+to_string(stream->id);
        /*xml_document<> doc;
        xml_node<>* root1 = doc.allocate_node(node_element, "StreamingChannel");
        doc.append_node(root1);
        xml_node<>* child = doc.allocate_node(node_element, "id",to_string(stream->id).c_str());
        root1->append_node(child);
        xml_node<>* child1 = doc.allocate_node(node_element, "Video");
        root1->append_node(child1);
        xml_node<>* child2 = doc.allocate_node(node_element, "videoInputChannelID",to_string(stream->videoInputChannelID).c_str());
        child1->append_node(child2);
        xml_node<>* child3 = doc.allocate_node(node_element, "videoResolutionWidth",to_string(stream->videoResolutionWidth).c_str());
        child1->append_node(child3);
        xml_node<>* child4 = doc.allocate_node(node_element, "videoResolutionHeight",to_string(stream->videoResolutionHeight).c_str());
        child1->append_node(child4);
        xml_node<>* child5 = doc.allocate_node(node_element, "videoQualityControlType",stream->videoQualityControlType);
        child1->append_node(child5);
        xml_node<>* child6 = doc.allocate_node(node_element, "constantBitRate",to_string(stream->constantBitRate).c_str());
        child1->append_node(child6);
*/
        return 0;
}
int addIPC(const LONG lLoginID,DEV_IPC *ipc,char *resp){
        string url="POST /ISAPI/ContentMgmt/InputProxy/channels";
        xml_document<> doc;
        xml_node<>* root1 = doc.allocate_node(node_element, "InputProxyChannel");
        doc.append_node(root1);
        xml_node<>* child = doc.allocate_node(node_element, "id","1");
        root1->append_node(child);
        xml_node<>* child1 = doc.allocate_node(node_element, "sourceInputPortDescriptor");
        root1->append_node(child1);
        xml_node<>* child2 = doc.allocate_node(node_element, "adminProtocol",ipc->adminProtocol);
        child1->append_node(child2);
        xml_node<>* child3 = doc.allocate_node(node_element, "ipAddress",ipc->ipAddress);
        child1->append_node(child3);
        xml_node<>* child4 = doc.allocate_node(node_element, "srcInputPort","1");
        child1->append_node(child4);
        xml_node<>* child5 = doc.allocate_node(node_element, "addressingFormatType","ipaddress");
        child1->append_node(child5);
        xml_node<>* child6 = doc.allocate_node(node_element, "managePortNo",to_string(ipc->managePortNo).c_str());
        child1->append_node(child6);
        xml_node<>* child7 = doc.allocate_node(node_element, "userName",ipc->userName);
        child1->append_node(child7);
        xml_node<>* child8 = doc.allocate_node(node_element, "password",ipc->password);
        child1->append_node(child8);
        std::string xml_as_string;
        rapidxml::print(std::back_inserter(xml_as_string), doc);
        char *msg1=nullptr;
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg1);
        
        return getXmlResponse(msg1,resp);
}
int deleteIPC(const LONG lLoginID,const int id,char *resp){
    string url2="DELETE /ISAPI/ContentMgmt/InputProxy/channels/"+to_string(id);
    char *msg2=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url2.c_str(),"","./xml/XML_ResponseStatus.xml",&msg2);
    return getXmlResponse(msg2,resp);
}
bool DB_INSERT_IPC(const Device *device,DEV_IPC *ipc){
 
    if(getAllIPCsParam(device->LoginID,ipc)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            string supportLinkageSubSystemList;
            string linkageSubSystemList;
            string supportLinkageZoneList;
            string alreadyLinkageZoneList;
            while(ipc){
                supportLinkageSubSystemList="";
                linkageSubSystemList="";
                supportLinkageZoneList="";
                alreadyLinkageZoneList="";
                if(ipc->supportLinkageSubSystemList.size()) vectorToString(ipc->supportLinkageSubSystemList,&supportLinkageSubSystemList);
                if(ipc->linkageSubSystemList.size()) vectorToString(ipc->linkageSubSystemList,&linkageSubSystemList);
                if(ipc->supportLinkageZoneList.size()) vectorToString(ipc->supportLinkageZoneList,&supportLinkageZoneList);
                if(ipc->alreadyLinkageZoneList.size()) vectorToString(ipc->alreadyLinkageZoneList,&alreadyLinkageZoneList);
                //check if chan exist
                int ID_DB_IPC;
                sqlQuery = "SELECT ID_DB FROM `InputChannel_axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"' AND chanID="+to_string(ipc->channelID) ;
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB_IPC=res->getInt(1);
                    break;
                }
                if(!test){
                    /// insert new ipc info in DB
                    sqlQuery = "INSERT INTO `InputChannel_axpro` (armMode,enterDelay,exitDelay,stayArmDelayTime,reportSendDelayTime,timeout,\
                    stayAwayEnabled,silentEnabled,isLinkageZone,linkageTime,streamingProxyChannelId,managePortNo,online,\
                    name,linkageSubSystemList,supportLinkageSubSystemList,zoneType,timeoutType,supportLinkageZoneList,\
                    alreadyLinkageZoneList,hostName,ipAddress,adminProtocol,userName,chanDetectResult,ID_EQUIPEMENT,chanID) \
                    VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,string(ipc->armMode));
                    pstmt->setInt(2,ipc->enterDelay);
                    pstmt->setInt(3,ipc->exitDelay);
                    pstmt->setInt(4,ipc->stayArmDelayTime);
                    pstmt->setInt(5,ipc->reportSendDelayTime);
                    pstmt->setInt(6,ipc->timeout);
                    pstmt->setInt(7,ipc->stayAwayEnabled);
                    pstmt->setInt(8,ipc->silentEnabled);
                    pstmt->setInt(9,ipc->isLinkageZone);
                    pstmt->setInt(10,ipc->linkageTime);
                    pstmt->setInt(11,ipc->streamingProxyChannelId);
                    pstmt->setInt(12,ipc->managePortNo);
                    pstmt->setInt(13,ipc->online);
                    pstmt->setString(14,string(ipc->name));
                    pstmt->setString(15,linkageSubSystemList);
                    pstmt->setString(16,supportLinkageSubSystemList);
                    pstmt->setString(17,string(ipc->zoneType));
                    pstmt->setString(18,string(ipc->timeoutType));
                    pstmt->setString(19,supportLinkageZoneList);
                    pstmt->setString(20,alreadyLinkageZoneList);
                    pstmt->setString(21,string(ipc->hostname));
                    pstmt->setString(22,string(ipc->ipAddress));
                    pstmt->setString(23,string(ipc->adminProtocol));
                    pstmt->setString(24,string(ipc->userName));
                    pstmt->setString(25,string(ipc->chanDetectResult));
                    pstmt->setString(26,device->ID_DB_EQUIPEMENT);
                    pstmt->setInt(27,ipc->channelID);
                
                    pstmt->execute();
                }
                else{
                    sqlQuery = "UPDATE `InputChannel_axpro` SET armMode=?, enterDelay=?,exitDelay=?,stayArmDelayTime=?,reportSendDelayTime=?,timeout=?,\
                    stayAwayEnabled=?,silentEnabled=?,isLinkageZone=?,linkageTime=?,streamingProxyChannelId=?,managePortNo=?,online=?,\
                    name=?,linkageSubSystemList=?,supportLinkageSubSystemList=?,zoneType=?,timeoutType=?,supportLinkageZoneList=?,\
                    alreadyLinkageZoneList=?,hostName=?,ipAddress=?,adminProtocol=?,userName=?,chanDetectResult=?,chanID=? WHERE ID_DB=? \
                    ";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,string(ipc->armMode));
                    pstmt->setInt(2,ipc->enterDelay);
                    pstmt->setInt(3,ipc->exitDelay);
                    pstmt->setInt(4,ipc->stayArmDelayTime);
                    pstmt->setInt(5,ipc->reportSendDelayTime);
                    pstmt->setInt(6,ipc->timeout);
                    pstmt->setInt(7,ipc->stayAwayEnabled);
                    pstmt->setInt(8,ipc->silentEnabled);
                    pstmt->setInt(9,ipc->isLinkageZone);
                    pstmt->setInt(10,ipc->linkageTime);
                    pstmt->setInt(11,ipc->streamingProxyChannelId);
                    pstmt->setInt(12,ipc->managePortNo);
                    pstmt->setInt(13,ipc->online);
                    pstmt->setString(14,string(ipc->name));
                    pstmt->setString(15,linkageSubSystemList);
                    pstmt->setString(16,supportLinkageSubSystemList);
                    pstmt->setString(17,string(ipc->zoneType));
                    pstmt->setString(18,string(ipc->timeoutType));
                    pstmt->setString(19,supportLinkageZoneList);
                    pstmt->setString(20,alreadyLinkageZoneList);
                    pstmt->setString(21,string(ipc->hostname));
                    pstmt->setString(22,string(ipc->ipAddress));
                    pstmt->setString(23,string(ipc->adminProtocol));
                    pstmt->setString(24,string(ipc->userName));
                    pstmt->setString(25,string(ipc->chanDetectResult));
                    pstmt->setInt(26,ipc->channelID);
                    pstmt->setInt(27,ID_DB_IPC);
                    
                    pstmt->execute();
                }
                ipc=ipc->next;
            }
            con->close();
        return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_INSERT_IPC_STREAM(const Device *device,DEV_IPC_STREAM *ipc ){
    if(getIPCStream(device->LoginID,ipc)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            //check if chan exist
            int ID_DB_IPC;
            sqlQuery = "SELECT ID_DB FROM `InputChannel_axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"' AND chanID="+to_string(ipc->channelID) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_IPC=res->getInt(1);
                break;
            }
            if(test){
                sqlQuery = "UPDATE `InputChannel_axpro` SET video_enabled=?,\
                videoInputChannelID=?,videoResolutionWidth=?,videoResolutionHeight=?,constantBitRat=?,fixedQuality=?,vbrUpperCap=?,vbrLowerCap=?,\
                maxFrameRate=?,audio_enabled=?,audioInputChannelID=?,frontRecordTime=?,afterRecordTime=?,\
                videoCodecType=?,videoQualityControlType=?,\
                snapShotImageType=?,audioCompressionType=?,channelName=? WHERE ID_DB=? \
                ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,ipc->video_enabled);
                pstmt->setInt(2,ipc->videoInputChannelID);
                pstmt->setInt(3,ipc->videoResolutionWidth);
                pstmt->setInt(4,ipc->videoResolutionHeight);
                pstmt->setInt(5,ipc->constantBitRate);
                pstmt->setInt(6,ipc->fixedQuality);
                pstmt->setInt(7,ipc->vbrUpperCap);
                pstmt->setInt(8,ipc->vbrLowerCap);
                pstmt->setInt(9,ipc->maxFrameRate);
                pstmt->setInt(10,ipc->audio_enabled);
                pstmt->setInt(11,ipc->audioInputChannelID);
                pstmt->setInt(12,ipc->frontRecordTime);
                pstmt->setInt(13,ipc->afterRecordTime);
                pstmt->setString(14,string(ipc->videoCodecType));
                pstmt->setString(15,string(ipc->videoQualityControlType));
                pstmt->setString(16,string(ipc->snapShotImageType));
                pstmt->setString(17,string(ipc->audioCompressionType));
                pstmt->setString(18,string(ipc->channelName));
                pstmt->setInt(19,ID_DB_IPC);
                
                pstmt->executeUpdate();
            }
        con->close();        
        return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_UPDATE_IPC(const Device *device,DEV_IPC *ipc,char *resp ){

    if(setIPCParam(device->LoginID,ipc,resp)){

        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);
            string sqlQuery;
           
            //printf("connection Succeeded\n");
            while(ipc){
                string supportLinkageSubSystemList="";
                string linkageSubSystemList="";
                string supportLinkageZoneList="";
                string alreadyLinkageZoneList="";
                if(ipc->supportLinkageSubSystemList.size()) vectorToString(ipc->supportLinkageSubSystemList,&supportLinkageSubSystemList);
                if(ipc->linkageSubSystemList.size()) vectorToString(ipc->linkageSubSystemList,&linkageSubSystemList);
                if(ipc->supportLinkageZoneList.size()) vectorToString(ipc->supportLinkageZoneList,&supportLinkageZoneList);
                if(ipc->alreadyLinkageZoneList.size()) vectorToString(ipc->alreadyLinkageZoneList,&alreadyLinkageZoneList);
                //check if chan exist
                int ID_DB_IPC;
                sqlQuery = "SELECT ID_DB FROM `InputChannel_axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"' AND chanID="+to_string(ipc->channelID) ;
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB_IPC=res->getInt(1);
                    break;
                }
                if(!test){
                    /// insert new ipc info in DB
                    sqlQuery = "INSERT INTO `InputChannel_axpro` (armMode,enterDelay,exitDelay,stayArmDelayTime,reportSendDelayTime,timeout,\
                    stayAwayEnabled,silentEnabled,isLinkageZone,linkageTime,streamingProxyChannelId,managePortNo,online,\
                    name,linkageSubSystemList,supportLinkageSubSystemList,zoneType,timeoutType,supportLinkageZoneList,\
                    alreadyLinkageZoneList,hostName,ipAddress,adminProtocol,userName,chanDetectResult,ID_EQUIPEMENT,chanID) \
                    VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,string(ipc->armMode));
                    pstmt->setInt(2,ipc->enterDelay);
                    pstmt->setInt(3,ipc->exitDelay);
                    pstmt->setInt(4,ipc->stayArmDelayTime);
                    pstmt->setInt(5,ipc->reportSendDelayTime);
                    pstmt->setInt(6,ipc->timeout);
                    pstmt->setInt(7,ipc->stayAwayEnabled);
                    pstmt->setInt(8,ipc->silentEnabled);
                    pstmt->setInt(9,ipc->isLinkageZone);
                    pstmt->setInt(10,ipc->linkageTime);
                    pstmt->setInt(11,ipc->streamingProxyChannelId);
                    pstmt->setInt(12,ipc->managePortNo);
                    pstmt->setInt(13,ipc->online);
                    pstmt->setString(14,string(ipc->name));
                    pstmt->setString(15,linkageSubSystemList);
                    pstmt->setString(16,supportLinkageSubSystemList);
                    pstmt->setString(17,string(ipc->zoneType));
                    pstmt->setString(18,string(ipc->timeoutType));
                    pstmt->setString(19,supportLinkageZoneList);
                    pstmt->setString(20,alreadyLinkageZoneList);
                    pstmt->setString(21,string(ipc->hostname));
                    pstmt->setString(22,string(ipc->ipAddress));
                    pstmt->setString(23,string(ipc->adminProtocol));
                    pstmt->setString(24,string(ipc->userName));
                    pstmt->setString(25,string(ipc->chanDetectResult));
                    pstmt->setString(26,device->ID_DB_EQUIPEMENT);
                    pstmt->setInt(27,ipc->channelID);
                
                    pstmt->execute();
                }
                else{
                    sqlQuery = "UPDATE `InputChannel_axpro` SET armMode=?, enterDelay=?,exitDelay=?,stayArmDelayTime=?,reportSendDelayTime=?,timeout=?,\
                    stayAwayEnabled=?,silentEnabled=?,isLinkageZone=?,linkageTime=?,streamingProxyChannelId=?,managePortNo=?,online=?,\
                    name=?,linkageSubSystemList=?,supportLinkageSubSystemList=?,zoneType=?,timeoutType=?,supportLinkageZoneList=?,\
                    alreadyLinkageZoneList=?,hostName=?,ipAddress=?,adminProtocol=?,userName=?,chanDetectResult=?,chanID=? WHERE ID_DB=? \
                    ";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,string(ipc->armMode));
                    pstmt->setInt(2,ipc->enterDelay);
                    pstmt->setInt(3,ipc->exitDelay);
                    pstmt->setInt(4,ipc->stayArmDelayTime);
                    pstmt->setInt(5,ipc->reportSendDelayTime);
                    pstmt->setInt(6,ipc->timeout);
                    pstmt->setInt(7,ipc->stayAwayEnabled);
                    pstmt->setInt(8,ipc->silentEnabled);
                    pstmt->setInt(9,ipc->isLinkageZone);
                    pstmt->setInt(10,ipc->linkageTime);
                    pstmt->setInt(11,ipc->streamingProxyChannelId);
                    pstmt->setInt(12,ipc->managePortNo);
                    pstmt->setInt(13,ipc->online);
                    pstmt->setString(14,string(ipc->name));
                    pstmt->setString(15,linkageSubSystemList);
                    pstmt->setString(16,supportLinkageSubSystemList);
                    pstmt->setString(17,string(ipc->zoneType));
                    pstmt->setString(18,string(ipc->timeoutType));
                    pstmt->setString(19,supportLinkageZoneList);
                    pstmt->setString(20,alreadyLinkageZoneList);
                    pstmt->setString(21,string(ipc->hostname));
                    pstmt->setString(22,string(ipc->ipAddress));
                    pstmt->setString(23,string(ipc->adminProtocol));
                    pstmt->setString(24,string(ipc->userName));
                    pstmt->setString(25,string(ipc->chanDetectResult));
                    pstmt->setInt(26,ipc->channelID);
                    pstmt->setInt(27,ID_DB_IPC);
                    
                    pstmt->execute();
                }
                ipc=ipc->next;
            }
        con->close();
        return true;
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_UPDATE_IPC_STREAM(const Device *device,DEV_IPC_STREAM *ipc,char *resp ){
    if(setIPCStream(device->LoginID,ipc,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            //check if chan exist
            int ID_DB_IPC;
            sqlQuery = "SELECT ID_DB FROM `InputChannel_axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"' AND chanID="+to_string(ipc->channelID) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_IPC=res->getInt(1);
                break;
            }
            if(test){
                sqlQuery = "UPDATE `InputChannel_axpro` SET \
                videoInputChannelID=?,videoResolutionWidth=?,videoResolutionHeight=?,constantBitRat=?,\
                frontRecordTime=?,afterRecordTime=?,\
                videoQualityControlType=?\
                WHERE ID_DB=? \
                ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,ipc->videoInputChannelID);
                pstmt->setInt(2,ipc->videoResolutionWidth);
                pstmt->setInt(3,ipc->videoResolutionHeight);
                pstmt->setInt(4,ipc->constantBitRate);
                pstmt->setInt(5,ipc->frontRecordTime);
                pstmt->setInt(6,ipc->afterRecordTime);
                pstmt->setString(7,string(ipc->videoQualityControlType));
                pstmt->setInt(8,ID_DB_IPC);
                
                pstmt->executeUpdate();
                con->close();
                return true;
            }
                
        
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_DELETE_IPC(const Device *device,const int id,char* resp){
    if(deleteIPC(device->LoginID,id,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            //check if chan exist
            sqlQuery = "DELETE FROM `InputChannel_axpro` WHERE ID_Equipement =? AND chanID=?";
            bool test=false;
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,device->ID_DB_EQUIPEMENT);
            pstmt->setInt(2,id);
            if(pstmt->executeUpdate()>0){
                con->close();
                return true;}
            
                
        
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}