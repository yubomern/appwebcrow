/* //............................................//
            Alarm Management Service (AMS) 
// ..............................................// */    
#include "../include/models/ams.h"

LONG lListenHandle = -1;
extern NET_EHOME_DEV_SESSIONKEY struSessionkey;
bool AMS_LOCAL_CFG(){
     NET_EHOME_LOCAL_ACCESS_SECURITY secure={0};
     secure.dwSize=sizeof(secure);
     secure.byAccessSecurity=2;
     if(!NET_EALARM_SetSDKLocalCfg(ACTIVE_ACCESS_SECURITY,&secure)) printf("error  setting session CMS: %d\n",NET_ECMS_GetLastError());
     NET_EHOME_LOCAL_GENERAL_CFG cfg={};
     cfg.byAlarmPictureSeparate=0;
     if(!NET_EALARM_SetSDKLocalCfg(LOCAL_CFG_TYPE_GENERAL,&cfg)) printf("error  setting session CMS: %d\n",NET_ECMS_GetLastError());
     char com_path[255]="./lib/HCAapSDKCom/";
     if(!NET_EALARM_SetSDKLocalCfg(COM_PATH ,com_path)) printf("error set sdk path%d\n",NET_ECMS_GetLastError());
     return true;
}
//// Alarm Register CALLBACK Function
BOOL CALLBACK AlarmMSGCallBack(LONG lHandle, NET_EHOME_ALARM_MSG *pAlarmMsg, void *pUserData){
     //if(!NET_EALARM_SetDeviceSessionKey(&struSessionkey)) printf("error  setting session AMS: %d\n",NET_EALARM_GetLastError());
     lListenHandle = lHandle;
     DWORD dwType=pAlarmMsg->dwAlarmType;
     char *xml=(char*) pAlarmMsg->pXmlBuf;
     char *url=(char*) pAlarmMsg->pHttpUrl;
    // printf("Callback of alarm listening, device: %s, alam type: %d, xml: %s, url: %s\n",pAlarmMsg->sSerialNumber, dwType,xml,url);
     switch(dwType){
          case EHOME_ALARM_UNKNOWN:  //Unknown Alarm
               printf("Unown alarm!!\n");
               break;
          case EHOME_ALARM: //Ehome Basic Alarm
               NET_EHOME_ALARM_INFO struAlarmInfo;
               memcpy(&struAlarmInfo, pAlarmMsg->pAlarmInfo,sizeof(NET_EHOME_ALARM_INFO));
               printf("Basic Alarm: Device ID: %s, Alarm Time: %s, Alarm type: %d, Action: %d, Video channel: %d\n",
               struAlarmInfo.szDeviceID,struAlarmInfo.szAlarmTime,struAlarmInfo.dwAlarmType,struAlarmInfo.dwAlarmAction,struAlarmInfo.dwVideoChannel);
               break;
          case EHOME_ALARM_FACESNAP_REPORT://Upload captured face picture
               NET_EHOME_FACESNAP_REPORT struFaceSnap;
               memcpy(&struFaceSnap, pAlarmMsg->pAlarmInfo,sizeof(NET_EHOME_FACESNAP_REPORT));
               printf("Face snap: Device ID[%s], AlarmTime[%s], dwFaceScore[%d],dwVideoChannel[%d]!\n", 
               struFaceSnap.byDeviceID,struFaceSnap.byAlarmTime, struFaceSnap.dwFaceScore,struFaceSnap.dwVideoChannel);
               break;
          case EHOME_ALARM_GPS://Upload GPS information
               NET_EHOME_GPS_INFO struGpsInfo;
               memcpy(&struGpsInfo, pAlarmMsg->pAlarmInfo, sizeof(NET_EHOME_GPS_INFO));
               printf("GPS info: Device ID[%s], SampleTime[%s], Longitude[%d],Latitude[%d]!\n",
               struGpsInfo.byDeviceID, struGpsInfo.bySampleTime, struGpsInfo.dwLongitude,struGpsInfo.dwLatitude );
               break;
          case EHOME_ALARM_CID_REPORT://Upload CID alarm information of security-
               NET_EHOME_CID_INFO struCIDInfo;
               memcpy(&struCIDInfo, pAlarmMsg->pAlarmInfo, sizeof(NET_EHOME_CID_INFO));
               if(struCIDInfo.dwCIDCode!=1602 && struCIDInfo.dwCIDCode!=1627 && struCIDInfo.dwCIDCode!=1628){
                    /*printf("CID info: Device ID[%s], AlarmTime[%s], CID Code[%d], CIDType[%d], CID Describe[%s], CID SubSystem[%d], UploadTime[%s],DiffTimeH[%d],DiffTimeM[%d],Extend[%d] UserNo[%d],ZoneNo[%d],KeyBoard[%d],VideoChanNo[%d], UserName[%s] ,UserType[%d]",
                    struCIDInfo.byDeviceID,struCIDInfo.byTriggerTime, struCIDInfo.dwCIDCode,struCIDInfo.dwCIDType, struCIDInfo.byCIDDescribe,struCIDInfo.dwSubSysNo,struCIDInfo.byUploadTime,struCIDInfo.byTimeDiffH,struCIDInfo.byTimeDiffM,struCIDInfo.byExtend,struCIDInfo.struCIDParam.lUserNo,struCIDInfo.struCIDParam.lZoneNo,struCIDInfo.struCIDParam.lKeyboardNo,struCIDInfo.struCIDParam.lVideoChanNo,struCIDInfo.struCIDParam.byUserName,struCIDInfo.struCIDParam.dwUserType);
                    */
                   //cerr<<std::string("[") + timestamp() + std::string("]")<<"Alarm: Device ID="<<struCIDInfo.byDeviceID<<"; CID Describe="<<struCIDInfo.byCIDDescribe<<" ;CID code= "<<struCIDInfo.dwCIDCode<<"; Alarm Time="<<struCIDInfo.byTriggerTime<<"; PartitionNo="<<struCIDInfo.dwSubSysNo<<"; ZoneNo(-1 not an event related to zone)="<<struCIDInfo.struCIDParam.lZoneNo<<endl;
                    {
                         NET_EHOME_CID_INFO_INTERNAL_EX struEx;
                         memcpy(&struEx,struCIDInfo.pCidInfoEx , sizeof(NET_EHOME_CID_INFO_INTERNAL_EX));
                         /*printf("Recheck[%d], UUID[%s], VideoURL[%s], CIDDescribeEx[%s], VideoType[%s], byLinkageSubSystem[%d] ",
                    struEx.byRecheck,struEx.byUUID,struEx.byVideoURL,struEx.byCIDDescribeEx,struEx.byVideoType,struEx.byLinkageSubSystem[0]);
                   */
                 // cerr<<"; Recheck="<<to_string(struEx.byRecheck)<<"; VideoURL="<<struEx.byVideoURL<<endl;
                    }
                    NET_EHOME_CID_INFO_PICTUREINFO_EX struPic;
                    memcpy(&struPic,struCIDInfo.pPicInfoEx,sizeof(NET_EHOME_CID_INFO_PICTUREINFO_EX));
                    //printf("PicInfoEx[%s]!\n",struPic.byPictureURL[0]);
                    DB_INSERT_CID_ALARM(&struCIDInfo);
               }
               
               break;
          default:
               break;
     }
     return TRUE;
}
int getAlarmInputParam(LONG lLoginID){
     NET_EHOME_CONFIG config={};
     DWORD size=sizeof(config);
     NET_EHOME_ALARMIN_COND cond={};
     config.pCondBuf=&cond;
     config.dwCondSize=sizeof(cond);
     NET_EHOME_ALARMIN_CFG alarm={};
     config.pOutBuf=&alarm;
     config.dwOutSize=sizeof(alarm);
     if(!NET_ECMS_GetDevConfig(lLoginID,11,&config,size)) printf("ERROR %d\n",NET_ECMS_GetLastError());
}
//DB serach device
bool DB_SEARCH_DEVICE(const char devID[],ALARM_SIP *sip){
     bool test=false;
     std::unique_ptr<sql::Connection> con;
     try {
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);

          std::string devID_s=devID;
          // check if user exist 
          std::string sqlQuery = "SELECT ID_DB,SIP_Login,ID_Client,Login_SDK,ID_code_Appareil FROM `EQUIPEMENT` WHERE ID_Appareil =? AND Login_SDK>-1 " ;
          std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
          pstmt->setString(1, devID_s);
          pstmt->execute();
          std::unique_ptr<sql::ResultSet> res(pstmt->getResultSet());
          while (res->next()) {
               sip->ID_EQUIPEMENT=res->getString(1);
               sip->loginSIP=res->getString(2);
               sip->ID_Client=res->getString(3);
               sip->loginSDK=res->getInt(4);
               sip->serial=res->getString(5);
               test= true;
               break;
               
          }
          con->close();

     }
     catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
          if (con) con->close();
     } 
     return test;
}
void DB_INSERT_CID_ALARM(NET_EHOME_CID_INFO *cidInfo){
ALARM_SIP *sip=new ALARM_SIP();
if(DB_SEARCH_DEVICE(cidInfo->byDeviceID,sip)) {
     std::unique_ptr<sql::Connection> con,con1;
     try {
         
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME1, USER, PASSWD)); //con to local host
          con->setSchema(DB2);
          string sqlQuery;
          string devID=cidInfo->byDeviceID;
          string CIDDescribe=cidInfo->byCIDDescribe;       
          string TriggerTime=cidInfo->byTriggerTime;    
          string UploadTime=cidInfo->byUploadTime;
          string UserName=string(cidInfo->struCIDParam.byUserName);
          /****/
          string  UUID="";    
          string  VideoURL=""; 
          string  CIDDescribeEx="";
          string  VideoType="";
          int Recheck=-1;
          string LinkageSubSystem="";
          /***/
          if(cidInfo->byExtend==1){
               NET_EHOME_CID_INFO_INTERNAL_EX struEx;
               memcpy(&struEx,cidInfo->pCidInfoEx , sizeof(NET_EHOME_CID_INFO_INTERNAL_EX));
               UUID=struEx.byUUID;    
               Recheck=struEx.byRecheck;
               VideoURL=struEx.byVideoURL; 
               CIDDescribeEx=struEx.byCIDDescribeEx;
               VideoType=struEx.byVideoType;
               for(int i=0;i<MAX_SUBSYSTEM_LEN;i++) LinkageSubSystem+=to_string(struEx.byLinkageSubSystem[i])+"/";
               
          }    
          NET_EHOME_CID_INFO_PICTUREINFO_EX struPic;
          memcpy(&struPic,cidInfo->pPicInfoEx,sizeof(NET_EHOME_CID_INFO_PICTUREINFO_EX));
          string PictureURL="";
          for(int i=0;i<MAX_PICTURE_NUM;i++) PictureURL+=string(struPic.byPictureURL[i])+"/";
          /**Genertare ID alerte */
          static const std::string ref = 
          "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789" ;
          static std::mt19937 rng( std::time(0) ) ;
          static std::uniform_int_distribution<std::size_t> distr( 0, ref.size() - 1 ) ;
          std::string token ;
          for( std::size_t i = 0 ; i < 15; ++i ) token += ref[ distr(rng) ] ;
          /****** */
          //Hostname
          char hostname[HOST_NAME_MAX];
          gethostname(hostname, HOST_NAME_MAX);
          // verify group 16 : partition 16 enabled and name == TELEPOLICE
          sip->groupe16=verifieServiceTelepolice(sip->loginSDK);
          if (sip->groupe16 && cidInfo->dwSubSysNo == 16) sip->groupe16 = true;
          else sip->groupe16 = false;
          sqlQuery="INSERT INTO `ENTREE` (ID_Appareil,Prioritaire_code,\
          CIDDescribe_axpro,TriggerTime_axpro, UploadTime_axpro, UserName_axpro, UUID_axpro,VideoURL_axpro,\
          CIDDescribeEx_axpro,VideoType_axpro,LinkageSubSystem_axpro,PictureURL_axpro,Protocol,CIDType_axpro,SubSysNo_axpro,TimeDiffH_axpro,TimeDiffM_axpro,\
          UserType_axpro,UserNo_axpro,ZoneNo_axpro,VideoChanNo_axpro,Recheck_axpro,\
          Code_ID,KeyBoard_axpro,ID_EQUIPEMENT,ID_Alerte,host,ID_asterisk)\
          VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
          std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery));
          pstmt1->setString(1,devID);
          pstmt1->setInt(2, 10);
          pstmt1->setString(3, CIDDescribe);
          pstmt1->setString(4, TriggerTime);
          pstmt1->setString(5, UploadTime);
          pstmt1->setString(6, "");
          pstmt1->setString(7, UUID);
          pstmt1->setString(8, VideoURL);
          pstmt1->setString(9, CIDDescribeEx);
          pstmt1->setString(10, VideoType);
          pstmt1->setString(11, LinkageSubSystem);
          pstmt1->setString(12, PictureURL);
          pstmt1->setString(13,"ISUP");
          pstmt1->setInt(14,cidInfo->dwCIDType);
          pstmt1->setInt(15,cidInfo->dwSubSysNo);
          pstmt1->setInt(16,cidInfo->byTimeDiffH);
          pstmt1->setInt(17,cidInfo->byTimeDiffM);
          pstmt1->setInt(18,cidInfo->struCIDParam.dwUserType);
          pstmt1->setInt(19,cidInfo->struCIDParam.lUserNo);
          pstmt1->setInt(20,cidInfo->struCIDParam.lZoneNo);
          pstmt1->setInt(21,cidInfo->struCIDParam.lVideoChanNo);
          pstmt1->setInt(22,Recheck);
          pstmt1->setInt(23, cidInfo->dwCIDCode);
          pstmt1->setInt(24, cidInfo->struCIDParam.lKeyboardNo);
          pstmt1->setString(25, sip->ID_EQUIPEMENT);
          pstmt1->setString(26, token);//ID alerte
          pstmt1->setString(27, hostname);
          pstmt1->setString(28, sip->groupe16?"16":"0");
          pstmt1->execute();
          //check fo agrression
          string SIAcode=CIDtoSIA(cidInfo->dwCIDCode);
          //cerr<<"CID --- SIA "<<cidInfo->dwCIDCode<< " " <<SIAcode<<endl;
          if(SIAcode=="BA" || SIAcode=="HA" || SIAcode=="FA" || SIAcode=="PA"){
               //check for duplicate alarm
               int count=0;
               con->setSchema(DB2);
               con1 = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
               con1->setSchema(DB2);
               sqlQuery="SELECT COUNT(*) as count FROM alerte WHERE channel = ? AND type=? AND dateStartCustomer >= NOW() - INTERVAL 1 MINUTE";
               std::unique_ptr<sql::PreparedStatement> pstmt2(con->prepareStatement(sqlQuery));
               pstmt2->setString(1, sip->serial);
               pstmt2->setInt(2, cidInfo->dwCIDCode);
               std::unique_ptr<sql::ResultSet> res(pstmt2->executeQuery());
               if (res->next()) {
                    count = res->getInt("count");
                    //cerr << "Number of alerts for axpro " << sip->serial << " within the last minute: " << count << endl;
               }

               if(count==0){
                    
                    if(cidInfo->dwSubSysNo==16) sipService(sip);
               
//                    sqlQuery="INSERT INTO `alerte` (customerID,frame,type,channel,dateStartCustomer,uniqueid) VALUES(?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt2(con->prepareStatement(sqlQuery));
                    pstmt2->setString(1, sip->ID_Client);
                    pstmt2->setString(2, sip->groupe16?"16":"0");
                    pstmt2->setInt(3, cidInfo->dwCIDCode);
                    pstmt2->setString(4, sip->serial);
                    pstmt2->setString(5, TriggerTime);
                    pstmt2->setString(6, token);
                    pstmt2->execute();
                    // Prepare and execute the same query on second server
                    std::unique_ptr<sql::PreparedStatement> pstmt21(con1->prepareStatement(sqlQuery));
                    pstmt21->setString(1, sip->ID_Client);
                    pstmt21->setString(2, sip->groupe16 ? "16" : "0");
                    pstmt21->setInt(3, cidInfo->dwCIDCode);
                    pstmt21->setString(4, sip->serial);
                    pstmt21->setString(5, TriggerTime);
                    pstmt21->setString(6, token);
                    pstmt21->execute();
                    con1->setSchema(DB);
                    sqlQuery="INSERT INTO `Alarme_virtuelle` (ID_client,type_alarme,status_alarme,Date_update,code_alarme) VALUES(?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt3(con1->prepareStatement(sqlQuery));
                    pstmt3->setString(1, sip->ID_Client);
                    pstmt3->setInt(2, cidInfo->dwCIDCode);
                    pstmt3->setInt(3, 0);
                    pstmt3->setString(4, TriggerTime);
                    pstmt3->setString(5, token);
                    pstmt3->execute();
                    con1->close();
               }
          }
          //cerr<<"code "<<token<<endl;
          con->close();

          }
          catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
          if (con) con->close();
          if (con1) con1->close();
     }
}
}
/*Callback of alarm listening, device: , alam type: 5
CID info: Device ID[14], AlarmTime[2023-06-01 13:42:29], CID Code[1949], CIDType[12], CID Describe[Network Camera Disconnected], CID SubSystem[0], UploadTime[2023-06-01 13:43:28],DiffTimeH[0],DiffTimeM[0], UserNo[-1],ZoneNo[-1],KeyBoard[-1],VideoChanNo[1], UserName[NONE] Recheck[0], UUID[3c32435e-9ead-4660-bd86-ebce553e2ac5], VideoURL[], CIDDescribeEx[Network Camera Disconnected], VideoType[], byLinkageSubSystem[0] PicInfoEx[]!*/
bool sipService(const ALARM_SIP *sip){
//address ip
     char buffer[INET_ADDRSTRLEN];
     string ipaddr="127.0.0.1";
     /*struct ifaddrs *ifaddr, *ifa;
     if (getifaddrs(&ifaddr) == -1) 
          return false;
     for (ifa = ifaddr; ifa != nullptr; ifa = ifa->ifa_next) {
     if (ifa->ifa_addr == nullptr || ifa->ifa_addr->sa_family != AF_INET)
     continue;

     struct sockaddr_in *sa = reinterpret_cast<struct sockaddr_in*>(ifa->ifa_addr);
     inet_ntop(AF_INET, &(sa->sin_addr), buffer, INET_ADDRSTRLEN);
     if(string(ifa->ifa_name)!="lo"){
          ipaddr=buffer;
          break;
     }
     }
     freeifaddrs(ifaddr);*/
     /*arge1 = ip serveur 
     agr2 = login sip eli fi tabel equipement 
     arge3 =  idconfernce  eli  fi tabel groupclient
     agr3 = *421+id-confernce*/
     //php /usr/local/bin/eagle-scripts/CallSipAxpro.php 188.165.236.167 00268b0886a2 *42118726
     string idconf="";
     std::unique_ptr<sql::Connection> con;
     try {
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);
          // check if user exist 
          std::string sqlQuery = "SELECT id_conference FROM `groupeClient` WHERE idEquipement =?" ;
          std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
          pstmt->setString(1, sip->loginSIP);
          pstmt->execute();
          std::unique_ptr<sql::ResultSet> res(pstmt->getResultSet());
          while (res->next()) {
               idconf=res->getString(1);
               break;
          }
          
          con->close();
     }
     catch (sql::SQLException &e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
     return false;
     }
     //printf("arg1 %s arg2 %s arg3 %s\n",ipaddr.c_str(),sip->loginSIP.c_str(),idconf.c_str());
     string cmd="php /usr/local/bin/eagle-scripts/CallSipAxpro.php "+ipaddr+" "+sip->loginSIP+" *421"+idconf;
     cmd += (sip->groupe16) ? " ON" : " OFF";
     //int result = system(cmd.c_str());

    // Check the return value of system() to see if the command executed successfully
     //if (result == -1) 
     int exitStatus = -1;
     /*try {
          std::string output = exec(cmd.c_str(), exitStatus);
          std::cout << "Output:\n" << output << std::endl;
          if (exitStatus == 0) {
               std::cout << "Command executed successfully.\n";
               return true;
          } else {
               std::cerr << "Command failed with exit status: " << exitStatus << std::endl;
               return false;
          }
          
     } catch (const std::exception& e) {
          std::cerr << "Exception: " << e.what() << std::endl;
          return false;
     }*/
    return true;


}
/*  Les  alarme agrresion  => CID code == 3401 //Armed
Groupe 16 active if  partition 16 is enabled and partiton 16 name is "Telepolice"
Alerte insertion if its "alarm agrression and Groupe 16 est active"
*/
string CIDtoSIA(int cid){
     std::unique_ptr<sql::Connection> con;
     try {
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);
          string sqlQuery;
          string code=to_string(cid);
          sqlQuery = "SELECT SIA_Code FROM `code_CID_SIA_HIK` WHERE  CID_Code='"+code+"' OR HIK_Code='"+code+"'";
          std::unique_ptr<sql::Statement> stmt(con->createStatement());
          std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
          string sia="";
          if (res->next()) {
               sia = res->getString(1); 
          }
          con->close();
          return sia;
     }
     catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
          if (con) con->close();
          return "";
     }
}
string exec(const char* cmd, int& exitStatus){
     std::array<char, 128> buffer;
     std::string result;

     // Open the pipe and read output
     std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
     if (!pipe) {
          throw std::runtime_error("popen() failed!");
     }

     // Capture the output of the command
     while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) != nullptr) {
          result += buffer.data();
     }

     // Get the exit status of the command
     exitStatus = WEXITSTATUS(pclose(pipe.get()));

     return result;
}
