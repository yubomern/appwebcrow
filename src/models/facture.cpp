#include "../include/models/facture.h"
int getDetectorsFacture(const LONG lLoginID,DETECTOR_FACTURE *detector){
    string url="GET /ISAPI/SecurityCP/status/zones?format=json";
    char *msg=nullptr;
    char *msg1=nullptr;
    int max_zone=getMaxOf(lLoginID,"wirelessZoneNum");
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_ZonesCap.txt",2*max_zone,&msg);
    if(msg){
        Json::Reader parser,parser1;
        Json::Value root,root1;
        bool bIsParsed1;
        bool bIsParsed=parser.parse(msg,root);
        if(bIsParsed && root.isMember("ZoneList")){
            const Json::Value values=root["ZoneList"];
            int size=values.size();
            if(size==0) return 1;
            int i=0;
            DETECTOR_FACTURE *current,*prev;
            current=detector;
            prev=detector;
            while(i<size){
                if(!current){
                    current=new DETECTOR_FACTURE();
                    prev->next=current;
                    prev=current;
                }
                if(values[i].isMember("Zone")){
                    if(values[i]["Zone"].isMember("status"))
                        current->status=values[i]["Zone"]["status"].asCString();
                    url="GET /ISAPI/SecurityCP/Configuration/zones/"+to_string(values[i]["Zone"]["id"].asInt())+"?format=json";
                    if(msg1){delete[] msg1; msg1=nullptr;}
                    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_ZonesCap.txt",max_zone,&msg1);
                    if(msg1) bIsParsed1=parser1.parse(msg1,root1);
                    if(bIsParsed1 && root1.isMember("Zone")){
                        if(root1["Zone"].isMember("detectorType"))
                        current->type=root1["Zone"]["detectorType"].asCString();
                        if(root1["Zone"].isMember("detectorSeq"))
                        current->serial=root1["Zone"]["detectorSeq"].asCString();
                    }

                }
                i++;
                current=current->next;
            }
            return 1;
        }
    }
    return 0;
}
bool DB_INSERT_DETECTORS_FACTURE(Device *device,DETECTOR_FACTURE *detector){
    if(getDetectorsFacture(device->LoginID,detector)){
        std::unique_ptr<sql::Connection> con;
        try{
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            int result;
            string sqlQuery;
            string axpro_serial="";
            string id_client="";
            bool change;
            while(detector){
                // check if detectector exist 
                sqlQuery = "SELECT axpro_serial,ID_Client FROM `fiche_technique` WHERE device_serial ='"+detector->serial+"'";
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                if (res->next()) {
                    test=true;
                    axpro_serial=res->getString(1);
                    id_client=res->getString(2);
                   
       
                }
                
                if(!test){
                    /// insert new detector info in DB
                    sqlQuery= "INSERT INTO `fiche_technique` (ID_Client,device_type,detector_type,device_serial,\
                    axpro_serial,status,date_install,last_update)\
                    VALUES (?,?,?,?,?,?,CURRENT_TIMESTAMP,CURRENT_TIMESTAMP)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,device->id_client);
                    pstmt->setString(2,"Détecteur");
                    pstmt->setString(3,detector->type);
                    pstmt->setString(4,detector->serial);
                    pstmt->setString(5,device->SerialNum);
                    pstmt->setString(6,detector->status);
                    pstmt->execute();
                }
                else{
                    //update
                    change=false;
                    if(string(device->SerialNum)!=axpro_serial || device->id_client!=id_client) change=true;
                    sqlQuery= "UPDATE `fiche_technique` SET ID_Client=?,\
                    axpro_serial=?,status=?";
                    sqlQuery+=change?" ,date_install=CURRENT_TIMESTAMP":"";
                    sqlQuery+=" ,last_update=CURRENT_TIMESTAMP WHERE device_serial =? ";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,device->id_client);
                    pstmt->setString(2,device->SerialNum);
                    pstmt->setString(3,detector->status);
                    pstmt->setString(4,detector->serial);
                    pstmt->execute();
                }
                sqlQuery = "SELECT date_install,last_update FROM `fiche_technique` WHERE device_serial ='"+detector->serial+"'";
                std::unique_ptr<sql::Statement> stmt1(con->createStatement());
                std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery));
                if (res1->next()) {
                    detector->install_date=res1->getString(1);
                    detector->update=res1->getString(2);

                }
                detector=detector->next;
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