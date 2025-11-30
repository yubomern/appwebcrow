/* //............................................//
            Centrale Management Service (CMS) 
// ..............................................// */ 
#include"../include/models/cms.h"
#include "../include/models/ams.h"
#include "../include/models/cms.h"
#include "../include/models/cmd.h"
#include "../include/models/system.h"
#include "../include/models/user.h"
#include "../include/models/network.h"
#include "../include/models/partition.h"
#include "../include/models/zone.h"
#include "../include/models/module.h"
using namespace std;
std::mutex mu;

// Declare global variables to hold the command-line arguments
extern int PortAMS;
extern int ProxyAMS;
extern int PortCMS;
extern int ProxyCMS;
extern const char* HostIP;
extern const char* ProxyIP;
/////////////////////////////

/// vector of connected devices id's
extern Device *head;
// change init CMS SDK config
bool CMS_INIT_CFG(){
    // OpenSSL Libraries 1.1
    /*char cwd[256];
    getcwd(cwd,256);
    char pssl[256];
    sprintf(pssl,"%s/lib/libssl.so",cwd);
    char pcrypt[256];
    sprintf(pcrypt,"%s/lib/libcrypto.so",cwd);
    // Set CMS Init cfg
    if(!NET_ECMS_SetSDKInitCfg(NET_EHOME_CMS_INIT_CFG_TYPE::NET_EHOME_CMS_INIT_CFG_LIBEAY_PATH,&pcrypt)) return false; 
    if(!NET_ECMS_SetSDKInitCfg(NET_EHOME_CMS_INIT_CFG_TYPE::NET_EHOME_CMS_INIT_CFG_SSLEAY_PATH,&pssl)) return false;
    */
    return true;
    
}
void initProcessDevice(const Device *device){
     try {
          std::ofstream log_file;
          log_file.open("./SDKLogs/device_process.log", std::ios::out | std::ios::app);
          if (log_file.fail())
          throw std::ios_base::failure(std::strerror(errno));
          //printf("Hello new Device loginID:%d and deviceID:%s\n",device->LoginID,device->ID_DB_EQUIPEMENT);
          //mu.lock();
          DEV_ADD_REG_INFO *devInfo = new DEV_ADD_REG_INFO();
          if(!INSERT_REG_ADD_INFO(device,devInfo))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error insert add info DB" << std::endl;
          delete devInfo;
          //mu.unlock();
          mu.lock();
          DEV_USER *user=new DEV_USER();
          if(!DB_INSERT_ALL_USERS(device,user))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting USER info" << std::endl;
     
          delete user;
          mu.unlock();
          mu.lock();
          DEV_ZONE *zone_list=new DEV_ZONE();
          if(!DB_INSERT_ALL_ZONES_PARAM(device,zone_list))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting ZONE info" << std::endl;
          delete zone_list;
          mu.unlock();
          mu.lock();
          DEV_ZONE_STATUS *zone_status=new DEV_ZONE_STATUS();
          if(!DB_INSERT_ALL_ZONES_STATUS(device,zone_status))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting ZONE status" << std::endl;
          delete zone_status;
          mu.unlock();
          mu.lock();
          if(!DB_INSERT_ZONE_COUNT(device))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting ZONE COUNT  info" << std::endl;
          mu.unlock();
          mu.lock();
          DEV_PARTITION *parti_param=new DEV_PARTITION();
          if(!DB_INSERT_ALL_PARTITIONS(device,parti_param))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting PARTITION info" << std::endl;
          DEV_PARTITION_STATUS *parti_status=new DEV_PARTITION_STATUS();
          DB_INSERT_ALL_PARTITION_STATUS(device,parti_status);
          delete parti_status;
          delete parti_param;
          mu.unlock();
          mu.lock();
          //partiton all status
          string status_device="";
          if(!DB_INSERT_ARM_STATUS(device,status_device))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting Device ARM STATUS info" << std::endl;
          mu.unlock();
          mu.lock();
          DEV_STATUS *status=new DEV_STATUS();
          if(!DB_INSERT_DEV_STATUS(device,status))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting STATUS info" << std::endl;
          delete status;
          mu.unlock();
          mu.lock();
          DEV_SYS_PARAM *param=new DEV_SYS_PARAM();
          if(!DB_INSERT_SYS_PARAM(device,param))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting SYS PARAM info" << std::endl;
          delete param;
          mu.unlock();
          mu.lock();
          DEV_NETWORK *net=new DEV_NETWORK();
          if(!DB_INSERT_ALL_NETWORK_PARAM(device,net))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting NETWORK PARAM info" << std::endl;
          delete net;
          mu.unlock();
          mu.lock();
          DEV_ARC *devARC=new DEV_ARC();
          DEV_EHOME *devEHOME=new DEV_EHOME();
          if(!DB_INSERT_ARCs(device,devARC,devEHOME))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting ARC info" << std::endl;
          delete devARC;
          delete devEHOME;
          mu.unlock();
          mu.lock();
          DEV_IPC *ipc=new DEV_IPC();
          if(!DB_INSERT_IPC(device,ipc))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting IPC info" << std::endl;
          //char *resp=new char[512];
          //setIPCParam(device->LoginID,ipc,resp);
          mu.unlock();
          mu.lock();
          DEV_SIREN *siren=new DEV_SIREN();
          if(!DB_INSERT_ALL_SIREN(device,siren))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting SIREN info" << std::endl;
          DEV_SIREN_STATUS *sirenStatus=new DEV_SIREN_STATUS();
          if(!DB_INSERT_ALL_SIREN_STATUS(device,sirenStatus))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting SIREN STATUS info" << std::endl;
          delete siren;
          delete sirenStatus;
          mu.unlock();
          mu.lock();
          DEV_HIK_CONNECT *hik=new DEV_HIK_CONNECT();
          if(!DB_INSERT_HIK(device,hik))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting HIK info" << std::endl;
          delete hik;
          mu.unlock();
          mu.lock();
          DEV_FTP *ftp=new DEV_FTP();
          if(!DB_INSERT_ALL_FTP(device,ftp))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting FTP info" << std::endl;
          delete ftp;
          mu.unlock();
          mu.lock();
          DEV_FAULTS_PARAM *faults=new DEV_FAULTS_PARAM();
          if(!DB_INSERT_DEV_FAULTS_PARAM(device,faults))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting Faults Detection info" << std::endl;
          delete faults;
          mu.unlock();
          mu.lock();
          DEV_ADVANCE_CFG *advance=new DEV_ADVANCE_CFG();
          if(!DB_INSERT_DEV_ADVANCE_CFG_PARAM(device,advance))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting Advance Cfg info" << std::endl;
          delete advance;
          mu.unlock();
          mu.lock();
          string mode="";
          if(!DB_INSERT_DEV_REG_MODE_PARAM(device,mode))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting Reg Mode info" << std::endl;
          mu.unlock();
          mu.lock();
          DEV_SIP *sip=new DEV_SIP();
          if(!DB_INSERT_SIP(device,sip))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting SIP info" << std::endl;
          delete sip;
          mu.unlock();
          mu.lock();
          DEV_CARD *card=new DEV_CARD();
          if(!DB_INSERT_ALL_CARD(device,card))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting CARD info" << std::endl;
          delete card;
          mu.unlock();
          mu.lock();
          DEV_KEYPAD *keypad=new DEV_KEYPAD();
          if(!DB_INSERT_ALL_KEYPAD(device,keypad))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting KEYPAD info" << std::endl;
          delete keypad;
          mu.unlock();
          mu.lock();
          DEV_KEYPAD_STATUS *keypad1=new DEV_KEYPAD_STATUS();
          if(!DB_INSERT_ALL_KEYPAD_STATUS(device,keypad1))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting KEYPAD status info" << std::endl;
          delete keypad1;
          mu.unlock();
          mu.lock();
          DEV_KEYFOB *keyfob=new DEV_KEYFOB();
          if(!DB_INSERT_ALL_KEYFOB(device,keyfob))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting KEYFOB info" << std::endl;
          delete keyfob;
          mu.unlock();
         // exportDeviceCfg(device->LoginID);
          DEV_TIME *time=new DEV_TIME();
          if(!DB_INSERT_TIME_PARAM(device,time))
          log_file << std::string("[") + timestamp() + std::string("] [") + string(device->SerialNum) + std::string("]") + "Error getting  TIME info" << std::endl;
          delete time;
          log_file.close();
         // getCardConfigCap(device->LoginID);
          //getCardReaderConfigCap(device->LoginID);
          //addZone(device->LoginID);
          /*DEV_LOG *log=new DEV_LOG();
          char *resp1=new char[512];
          log->searchID="d46773d2-2476-4d59-a9d5-4601ba1701ae";
          log->majorType="Operation";
          log->minorType="";
          log->startTime="2023-08-07T00:00:00.";
          log->endTime="2023-08-07T23:59:59Z";
          logSearch(device->LoginID,log,resp1);*/
     } 
     catch (const std::exception& e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] Device Process:  " << e.what() << '\n';
     }
          
}
void newDevice(){
     try {
     Device *newDevice = nullptr;
     int k = 0;
     int old_d, new_d;
     int t = 0;
     while (1)
     {
          old_d = getConnectedDevice(head);
          sleep(15);
          new_d = getConnectedDevice(head);
          k = abs(new_d - old_d);
          if(k!=0){
               std::ofstream log_file;
               log_file.open("./SDKLogs/devices.log", std::ios::out | std::ios::app);
               if (log_file.fail())
               throw std::ios_base::failure(std::strerror(errno));
               if (new_d > old_d)
               {
                    //printf("%d new devices, %d devices are connected Now \n", k, new_d);
                    log_file << std::string("[") + timestamp() + std::string("] [") + to_string(k)+" New Connected Devices" + std::string("]") + "Total "+to_string(new_d)+" are connected now" << std::endl;
                    newDevice = getKLastAddDev(head, k, new_d);  
                    std::vector<std::future<void>> futures;        
                    while (newDevice != nullptr)
                    {
                         try{
                              futures.push_back(std::async(std::launch::async, initProcessDevice,newDevice));
                         }
                         catch (const std::exception& e) {
                              cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] new Device: " << e.what() << std::endl;
                         }
                         
                         newDevice = newDevice->next;
                    }
                    // Wait for all the threads to finish
                    for (auto& future : futures) {
                         future.get();
                    }
               }
               else
                    log_file << std::string("[") + timestamp() + std::string("] [") + to_string(k)+" Disconnected Devices" + std::string("]") + "Total "+to_string(new_d)+" are connected now" << std::endl;
                    //printf("%d disconnected devices, %d devices are connected Now \n", k, new_d);
               printConnectedDevice(head);
               log_file.close();
          }
           
     }
     } catch (const std::exception& e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] newDevice(): " << e.what() << std::endl;
     }
     
}
// change local CMS SDK config
bool CMS_LOCAL_CFG(){
    /*char com_path[255];
    sprintf(com_path,"%s/lib/HCAapSDKCom/",cwd);
    if(!NET_ECMS_SetSDKLocalCfg(COM_PATH ,com_path)) printf("error set sdk path%d\n",NET_ECMS_GetLastError());
    else printf("sdk set path:%s\n",com_path);
    char  path[256];
    if(!NET_ECMS_GetSDKLocalCfg(COM_PATH,path)) printf("path get error :%d\n",NET_ECMS_GetLastError());
    else printf("sdk get path:%s\n",path);*/
    ///Listing parameters of registration
    bool mod=true;
    /*if(!NET_ECMS_SetSDKLocalCfg(SESSIONKEY_REQ_MOD ,&mod)) printf("error  setting session CMS: %d\n",NET_ECMS_GetLastError());
    NET_EHOME_REGISTER_LISTEN_MODE mode={0};
    mode.dwSize=sizeof(mode);
    mode.dwRegisterListenMode=0;
    if(!NET_ECMS_SetSDKLocalCfg(REGISTER_LISTEN_MODE,&mode )) printf("error  setting session CMS: %d\n",NET_ECMS_GetLastError());
*/
    NET_EHOME_LOCAL_DEV_PINGREO  pin={0};
    pin.dwSize=sizeof(pin);
    pin.byEnablePingReoCallback=1;
    if(!NET_ECMS_SetSDKLocalCfg(DEV_DAS_PINGREO_CALLBACK,&pin)) printf("error  setting session CMS: %d\n",NET_ECMS_GetLastError());
     
     NET_EHOME_LOCAL_ACCESS_SECURITY secure={0};
     secure.dwSize=sizeof(secure);
     secure.byAccessSecurity=2;
    if(!NET_ECMS_SetSDKLocalCfg(ACTIVE_ACCESS_SECURITY,&secure)) printf("error  setting session CMS: %d\n",NET_ECMS_GetLastError());

     return true;
}
// Device register CALLBACK
BOOL CALLBACK DEVICE_REGISTER(LONG lUserID, DWORD dwDataType, void *pOutBuffer,
DWORD dwOutLen, void *pInBuffer, DWORD dwInLen, void *pUser)
{   

     //static DEV_INIT_REG_INFO dev;
     if (ENUM_DEV_ON == dwDataType)
     {
           
          NET_EHOME_DEV_REG_INFO_V12 *pDevInfo = (tagNET_EHOME_DEV_REG_INFO_V12*)pOutBuffer;
          if(pDevInfo!=nullptr){  
            //cerr<<"ON//Login:,  DeviceID:, Device name: , Device Protocol: , Device serial: %, Device IP:  is  connect..."<<
              //lUserID<< pDevInfo->struRegInfo.byDeviceID<<pDevInfo->sDevName<<pDevInfo->struRegInfo.byDevProtocolVersion<<pDevInfo->struRegInfo.sDeviceSerial<<pDevInfo->struRegInfo.struDevAdd.szIP<<endl;
               //// add new connected device to the linked list
               DEV_INIT_REG_INFO *dev=new DEV_INIT_REG_INFO();
               dev->LoginID=lUserID;
               memcpy(dev->PublicIP, pDevInfo->struRegInfo.struDevAdd.szIP,128);
               memcpy(dev->SerialNum, pDevInfo->struRegInfo.sDeviceSerial,NET_EHOME_SERIAL_LEN);
               bool test=INSERT_REG_INIT_INFO(dev);
               
               if(!test)
               cerr << std::string("[") + timestamp() + std::string("] [") + string(dev->SerialNum) + std::string("]") + "Error insert init info DB" << std::endl;
               
               //printDevInitInfo(dev);
               ////
               Device *newdev=new Device();
               newdev->LoginID=lUserID;
               strcpy(newdev->ID_DB_EQUIPEMENT,dev->ID_DB_EQUIPEMENT);
               
               newdev->id_client=dev->id_client;
     
               strcpy(newdev->SerialNum,dev->SerialNum);
               mu.lock();
               if (head==nullptr) head=newdev; 
               else addConnecteDevice(head,newdev);    
               mu.unlock();

               //printf("Device is online now ----\n");
               //pInBuffer points to the service information NET_EHOME_SERVER_INFO
               NET_EHOME_SERVER_INFO *pServerInfo = (NET_EHOME_SERVER_INFO *)pInBuffer;
               pServerInfo->dwTimeOutCount=6;
               pServerInfo->dwKeepAliveSec=15;
               pServerInfo->dwAlarmServerType = 2; //0-UDP, 1-UDP and TCP 2-MQTT
               size_t ipLength = strlen(ProxyIP);
               memcpy(pServerInfo->struUDPAlarmSever.szIP, ProxyIP,ipLength+1); //IP address of AMS (for UDP)
               pServerInfo->struUDPAlarmSever.wPort = ProxyAMS; //Port No. of AMS should be same as the listening port No.
               memcpy(pServerInfo->struTCPAlarmSever.szIP, ProxyIP,ipLength+1); //IP address of AMS (for TCP)
               pServerInfo->struTCPAlarmSever.wPort = ProxyAMS; //Port No. of AMS  should be same as the listening port No.
          }
          return TRUE;
     }
     else if (ENUM_DEV_OFF == dwDataType)
     {
          /*//Device is offline
          Device *dev_off=new Device();
          mu.lock();
          dev_off=getDevice(head,lUserID);
          mu.unlock();
          printf("Device is off-line now, DevID %s lLoginID: %d lLogin ID1 %d\n",dev_off->ID_DB_EQUIPEMENT,dev_off->LoginID,lUserID);
          
          // update device status in DB to 0 offline
          if(UPDATE_DEV_OFF(dev_off)) printf("Device is off DB\n");
          else printf("Device error is off DB\n");
          if(!NET_ECMS_ForceLogout(dev_off->LoginID)) printf("Logout error: %d\n",NET_ECMS_GetLastError());
          mu.lock();
          deleteConnectedDevice(&head,dev_off->LoginID);
          mu.unlock();
          //delete dev_off;*/
          if(!UPDATE_DEV_OFF(lUserID))
          cerr << std::string("[") + timestamp() + std::string("] [") + "LoginSDK "+to_string(lUserID) + std::string("]") + "Error Device error is offline" << std::endl;
          return TRUE;
     }
     else if (ENUM_DEV_AUTH == dwDataType)
     {    
          //For the authentication of device that supports ISUP in version 5.0
          NET_EHOME_DEV_REG_INFO_V12 *pDevInfo = (NET_EHOME_DEV_REG_INFO_V12*)pOutBuffer;
          if(pDevInfo!=nullptr){
               //memcpy(devID, pDevInfo->struRegInfo.byDeviceID,MAX_DEVICE_ID_LEN);
     
              //strcpy(devID,(char*)pDevInfo->struRegInfo.byDeviceID);
               //Print device information
               DEV_INIT_REG_INFO *dev=new DEV_INIT_REG_INFO();
               //cerr<<"AUTH // DeviceID: , Device name: , Device Protocol: , Device serial: , Device IP:  is trying to connect..."<< 
              // pDevInfo->struRegInfo.byDeviceID<<pDevInfo->sDevName<<pDevInfo->struRegInfo.byDevProtocolVersion<<pDevInfo->struRegInfo.sDeviceSerial<<pDevInfo->struRegInfo.struDevAdd.szIP;
               //// set device ID 
               memcpy(dev->DeviceID, pDevInfo->struRegInfo.byDeviceID,MAX_DEVICE_ID_LEN);
               // set device NAME
               memcpy(dev->Name, pDevInfo->sDevName,MAX_DEVNAME_LEN_EX);
               /// set device Serial number
               memcpy(dev->SerialNum, pDevInfo->struRegInfo.sDeviceSerial,NET_EHOME_SERIAL_LEN);
               memcpy(dev->protocolVer,pDevInfo->struRegInfo.byDevProtocolVersion,6); 
               /// Device is in Registerd in theDatabase??
               char szEHomeKey[32];
               if(!DEVICE_IS_REGISTRED(dev,szEHomeKey)){
                    cerr << std::string("[") + timestamp() + std::string("] [") + "ISUP AUTH "+string((char*)pDevInfo->struRegInfo.byDeviceID)+ std::string("]") + "Device not Registred in DB" << std::endl;
                    if(!NET_ECMS_ResetDevRegisterState((char*)dev->DeviceID))
                    cerr << std::string("[") + timestamp() + std::string("] [") + "ISUP AUTH "+string((char*)pDevInfo->struRegInfo.byDeviceID)+ std::string("]") + "Error reset device registration" << std::endl;
                    return FALSE;
               }
               //printf("key %s\n",szEHomeKey);
               strcpy((char*)pInBuffer, szEHomeKey); //Set device EhomeKey for auth
               //getDevInfo(pDevInfo);
          }
          return TRUE;      
            
          //
     }
     else if(ENUM_DEV_DAS_EHOMEKEY_ERROR == dwDataType){
        // Device is registred but wrong key
        //printf("Reset the registration status\n");
        /*if(NET_ECMS_ResetDevRegisterState((char*)dev->DeviceID)) printf("Wrong Key ...try again\n");
        else printf("error reset device registration");*/
        return FALSE;

     }
     else if (ENUM_DEV_SESSIONKEY == dwDataType)
     {
          //For the authentication of device that supports ISUP in version 5.0, the ehome must be configured
          NET_EHOME_DEV_REG_INFO_V12 *pDevInfo = (NET_EHOME_DEV_REG_INFO_V12*)pOutBuffer;   
          printf("Device is authentified now, DeviceID: %s\n",
          pDevInfo->struRegInfo.byDeviceID);  
         
          /// set seesion key
          NET_EHOME_DEV_SESSIONKEY struSessionkey = {0};
          memcpy(struSessionkey.sDeviceID, pDevInfo->struRegInfo.byDeviceID,
          MAX_DEVICE_ID_LEN);
          memcpy(struSessionkey.sSessionKey, pDevInfo->struRegInfo.bySessionKey,
          MAX_MASTER_KEY_LEN);
          if(!NET_ECMS_SetDeviceSessionKey(&struSessionkey))
          cerr << std::string("[") + timestamp() + std::string("] [") + "ISUP Session "+string((char*)pDevInfo->struRegInfo.byDeviceID)+ std::string("]") + "Error setting session CMS: "+to_string(NET_ECMS_GetLastError()) << std::endl;
          if(!NET_EALARM_SetDeviceSessionKey(&struSessionkey))
          cerr << std::string("[") + timestamp() + std::string("] [") + "ISUP Session "+string((char*)pDevInfo->struRegInfo.byDeviceID)+ std::string("]") + "Error setting session AMS: "+to_string(NET_EALARM_GetLastError()) << std::endl;
          return TRUE;

     }
     
     else if (ENUM_DEV_SESSIONKEY_REQ == dwDataType) printf("key error %d\n",NET_ECMS_GetLastError());
     else if (ENUM_DEV_DAS_REQ == dwDataType)
     {          
          char szDASIP[128]; //das server ip
          snprintf(szDASIP, sizeof(szDASIP), "%s", HostIP); 
          DWORD dwPort=PortCMS;// das port
          sprintf((char*)pInBuffer, "{\"Type\":\"DAS\",\"DasInfo\":{\"Address\":\"%s\"," "\"Domain\":\"test.ys7.com\",\"ServerID\":\"das_%s_%d\",\"Port\":%d,\"UdpPort\":%d}}", szDASIP, szDASIP,dwPort, dwPort, dwPort);
        

     }
     else if (ENUM_DEV_ADDRESS_CHANGED == dwDataType)
     {
          //The IP address of device changed (e.g., when the device is in mobile network and crosses the base station)
          NET_EHOME_DEV_REG_INFO_V12 *pDevInfo = (NET_EHOME_DEV_REG_INFO_V12 *)pOutBuffer;
          //Print the device information
          Device *dev_ip=new Device();
          mu.lock();
          dev_ip=getDevice(head,lUserID);
          mu.unlock();
          //printf("[Device IP Changed] DeviceID[%s] New IP[%s]\n", 
          //pDevInfo->struRegInfo.byDeviceID, pDevInfo->struRegInfo.struDevAdd.szIP);
          if(!UPDATE_DEV_ADDRESS(dev_ip,(char*)pDevInfo->struRegInfo.struDevAdd.szIP))
          cerr << std::string("[") + timestamp() + std::string("] [") + "ISUP @ip Changed "+string((char*)pDevInfo->struRegInfo.byDeviceID)+ std::string("]") + "Error update @ip DB"<< std::endl;
         
     }
     else if (ENUM_DEV_DAS_REREGISTER == dwDataType)
     {
          //Register the registered device again when the device information changed
          NET_EHOME_DEV_REG_INFO_V12 *pDevInfo = (NET_EHOME_DEV_REG_INFO_V12 *)pOutBuffer;
          //Print the device information
          Device *dev_ip=new Device();
          mu.lock();
          dev_ip=getDevice(head,lUserID);
          mu.unlock();
          printf("[Device ReRegister] DeviceID[%s] IP[%s]\n", 
          pDevInfo->struRegInfo.byDeviceID, pDevInfo->struRegInfo.struDevAdd.szIP);
          if(!UPDATE_DEV_ADDRESS(dev_ip,(char*)pDevInfo->struRegInfo.struDevAdd.szIP))
          cerr << std::string("[") + timestamp() + std::string("] [") + "ISUP @ip Register "+string((char*)pDevInfo->struRegInfo.byDeviceID)+ std::string("]") + "Error update @ip DB"<< std::endl;
         
          //delete dev_ip;
          return TRUE;
     }
     else if(ENUM_DEV_SLEEP == dwDataType){
          printf("Device gets into Sleep ....\n");
     }
     else if(ENUM_DEV_DAS_PINGREO == dwDataType){
          //printf("heartbeat ...\n");
          //printf("error  heartbeat: %d\n",NET_ECMS_GetLastError());
     
     } 
     else{
     
     }
     return TRUE;
}
/// Device is in Registerd in the table Device
bool DEVICE_IS_REGISTRED(DEV_INIT_REG_INFO *dev,char* pass){
     std::unique_ptr<sql::Connection> con;
     try {
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);
          
          std::string devID_s= dev->DeviceID;
          std::string serial_s= dev->SerialNum;
          
          string sqlQuery = "SELECT PASS_DEVICE,ID_DB FROM `EQUIPEMENT` WHERE ID_Appareil ='"+devID_s+"' AND ID_code_Appareil='"+serial_s+"'";
          std::unique_ptr<sql::Statement> stmt(con->createStatement());
          std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
          bool test=false;
          while (res->next()) {
               /* Access column data by alias or column name */
               /*cout << res->getString("_message") << endl;
               cout << "\t... MySQL says it again: ";
               /* Access column data by numeric offset, 1 is the first column */
               //cout << "res:"<<res->getString(1) << endl;
               strcpy(pass,res->getString(1).c_str());
               strcpy(dev->ID_DB_EQUIPEMENT,res->getString(2).c_str());
               
               test=true;
          }

          std::string devName_s= dev->Name;
          std::string devProtocol_s= dev->protocolVer;
          // update table 2
          string sqlQuery2 = "UPDATE `EQUIPEMENT` SET Protocol=? WHERE ID_DB=?";
          std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery2));
          //pstmt->setString(1, devName_s);
          pstmt->setString(1, "ISUP"+devProtocol_s);
          pstmt->setString(2,dev->ID_DB_EQUIPEMENT);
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

//// Get device all informations
/*void getDevInfo(NET_EHOME_DEV_REG_INFO_V12 *pDevInfo){
     printf("Device ID: %s\n",pDevInfo->struRegInfo.byDeviceID);
     printf("Device Full Serial Num: %s\n",pDevInfo->byDeviceFullSerial);
     printf("Device Name: %s\n",pDevInfo->sDevName);
     printf("Device IP: %s\n",pDevInfo->struRegAddr.szIP);
     printf("Device Port: %d\n",pDevInfo->struRegAddr.wPort);
     printf("Device ID: %s\n",pDevInfo->struRegInfo.byDeviceID);
     //printf("Device Size: %d\n",pDevInfo->struRegInfo.dwSize);
     printf("Device Firmware Version: %s\n",pDevInfo->struRegInfo.byFirmwareVersion);
     printf("Device IP: %s\n",pDevInfo->struRegInfo.struDevAdd.szIP);
     printf("Device Type: %d\n",pDevInfo->struRegInfo.dwDevType);
     printf("Device Manfucture Type: %d\n",pDevInfo->struRegInfo.dwManufacture);
     printf("Device Password: %s\n",pDevInfo->struRegInfo.byPassWord);
     printf("Device Serial Num: %s\n",pDevInfo->struRegInfo.sDeviceSerial);
     printf("Device Support: %s\n",pDevInfo->struRegInfo.bySupport);
     
   
}*/
bool printDevInitInfo(DEV_INIT_REG_INFO *devInfo1){
     printf("Device ID: %s\n",devInfo1->DeviceID);
     printf("Device Name: %s\n",devInfo1->Name);
     printf("Device Serial Num: %s\n",devInfo1->SerialNum);
     printf("Device IP: %s\n",devInfo1->PublicIP);
     printf("Device DB ID: %s\n",devInfo1->ID_DB_EQUIPEMENT);
     printf("Device login SDK: %d\n",devInfo1->LoginID);
     printf("Device version: %s\n",devInfo1->protocolVer);
     return true;
}
// Add registration initials info to DB
bool INSERT_REG_INIT_INFO(DEV_INIT_REG_INFO *dev){
     std::unique_ptr<sql::Connection> con;
     try {
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);

          int result;
          std::string devIP_s= dev->PublicIP;
          std::string devSerialNum_s= dev->SerialNum;
          string devID_s="";
          string sqlQuery = "SELECT ID_DB,ID_Appareil,ID_Client FROM `EQUIPEMENT` WHERE  ID_code_Appareil='"+devSerialNum_s+"'";
          std::unique_ptr<sql::Statement> stmt(con->createStatement());
          std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
          while (res->next()) {
               strcpy(dev->ID_DB_EQUIPEMENT,res->getString(1).c_str());
               devID_s=res->getString(2);
               dev->id_client=res->getString(3);
          }
          /* chech if row exist*/
          bool test=false;
          sqlQuery = "SELECT 1 FROM `CONNEXION_UP_DOWN` WHERE ID_EQUIPEMENT='"+string(dev->ID_DB_EQUIPEMENT)+"'";
          std::unique_ptr<sql::Statement> stmt1(con->createStatement());
          std::unique_ptr<sql::ResultSet> res1(stmt1->executeQuery(sqlQuery));
          while (res1->next()) {
               test=true;
               break;

          }
          if(!test){
               sqlQuery = "INSERT INTO `CONNEXION_UP_DOWN` (ID_Appareil, Protocol, IP_Adresse_Client, ID_code_Appareil,status_Device,ID_EQUIPEMENT,Date_update_Adresse_Client) VALUES (?,?,?,?,?,?,CURRENT_TIMESTAMP)";
               std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
               pstmt->setString(1, devID_s);
               pstmt->setString(2, "AX PRO");
               pstmt->setString(3, devIP_s);
               pstmt->setString(4, devSerialNum_s);
               pstmt->setInt(5, 1);
               pstmt->setString(6, dev->ID_DB_EQUIPEMENT);
               pstmt->execute();

          }
          else{
               sqlQuery = "UPDATE `CONNEXION_UP_DOWN` SET IP_Adresse_Client=?, ID_code_Appareil=?,status_Device=?,ID_Appareil=?,Date_update_Adresse_Client=CURRENT_TIMESTAMP WHERE ID_EQUIPEMENT='"+string(dev->ID_DB_EQUIPEMENT)+"'";
               std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
               pstmt->setString(1, devIP_s);
               pstmt->setString(2, devSerialNum_s);
               pstmt->setInt(3, 1);
               pstmt->setString(4, devID_s);
               pstmt->executeUpdate();

          }
          // update table 2
           sqlQuery = "UPDATE `EQUIPEMENT` SET  Login_SDK=?,Equipement_status=?,IP_WAN=? WHERE ID_DB=?";
          std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
          pstmt->setInt(1, dev->LoginID);
          pstmt->setInt(2, 10);
          pstmt->setString(3, devIP_s);
          pstmt->setString(4, dev->ID_DB_EQUIPEMENT);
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

bool DEVICE_ONLINE(DEV_INIT_REG_INFO *init){

}
// Update Device Status in the DB//
bool UPDATE_DEV_OFF(const LONG lLoginID){
     //Device is offline
     Device *dev_off=new Device();
     mu.lock();
     dev_off=getDevice(head,lLoginID);//
     mu.unlock();
     if(!NET_ECMS_ForceLogout(dev_off->LoginID)){
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] Logout DEV : "<<NET_ECMS_GetLastError()<<endl;
          return false;
     }
     // update device status in DB to 0 offline
     std::unique_ptr<sql::Connection> con;
     try {
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);

          string sqlQuery = "UPDATE `CONNEXION_UP_DOWN` SET status_Device=?,Date_Down_Adresse_Client=CURRENT_TIMESTAMP WHERE ID_EQUIPEMENT =?";
          std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
          pstmt->setInt(1, 0);
          pstmt->setString(2, dev_off->ID_DB_EQUIPEMENT);
          pstmt->executeUpdate();
          // update table 2
          sqlQuery = "UPDATE `EQUIPEMENT` SET Login_SDK=?,Equipement_status=? WHERE ID_DB =?";
          std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery));
          pstmt1->setInt(1, -1);
          pstmt1->setInt(2, 00);
          pstmt1->setString(3, dev_off->ID_DB_EQUIPEMENT);
          pstmt1->executeUpdate();
          con->close();
          
     }
     catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
          if (con) con->close();
          return false;
     }
     mu.lock();
     deleteConnectedDevice(&head,dev_off->LoginID);
     mu.unlock();
     return true;
}
//update device @ in the DB
bool UPDATE_DEV_ADDRESS(const Device *dev,const char* addr){
     std::unique_ptr<sql::Connection> con;
     try {
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);
          
          std::string devAddr_s= string(addr);
          string sqlQuery = "UPDATE `CONNEXION_UP_DOWN` SET IP_Adresse_Client=?,Date_update_Adresse_Client=CURRENT_TIMESTAMP WHERE ID_EQUIPEMENT ='"+string(dev->ID_DB_EQUIPEMENT)+"'";
          std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
          pstmt->setString(1, devAddr_s);
          pstmt->executeUpdate();
          sqlQuery = "UPDATE `EQUIPEMENT` SET IP_WAN=? WHERE ID_DB=?";
          std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery));
          pstmt1->setString(1, devAddr_s);
          pstmt1->setString(2, dev->ID_DB_EQUIPEMENT);
          pstmt1->executeUpdate();
          con->close();
     }
     catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
          if (con) con->close();
          return false;
     }
     return true;

}
// Update Device init reg info
/*bool updateInitRegInfo(DEV_INIT_REG_INFO *devInfo){
     MYSQL *connect;
     connect=mysql_init(nullptr);
     if (!connect)
     {
          printf("MySQL Initialization failed");
          return false;
     }
     mysql_real_connect(connect, HOST, USER, PASSWD, DB ,3306,nullptr,0);
     if (connect)
     {
          std::string devID_s=devInfo->ID;
          std::string devIP_s= devInfo->PublicIP;
          std::string devName_s= devInfo->Name;
          std::string devType_s= to_string(devInfo->Type);
          std::string devSerialNum_s= devInfo->SerialNum;
          std::string devStatus_s= devInfo->Status;
          string instrument="UPDATE Device_Registration SET IP_public='"+devIP_s+"', Name='"+devName_s+"', Type='"+devType_s+"', court_serial_number='"
          +devSerialNum_s+"', status_Device='"+devStatus_s+"' , last_update=CURRENT_TIMESTAMP"+" WHERE ID_Device= '"+devID_s+"'";
          int query_state=mysql_query(connect, instrument.c_str());
          if(query_state!=0){
               printf("update init info error: %s\n",mysql_error(connect));
               mysql_close (connect);
               return false;
          }
          mysql_close (connect);
          
          return true;
     }


     //printf("connection failed\n");
     mysql_close (connect);
     return false; 

}*/
// Add registration additional info to DB
bool INSERT_REG_ADD_INFO(const Device *device,DEV_ADD_REG_INFO *devInfo){
     
     if(!getDevAddInfo(device->LoginID, devInfo)) return false;
     strcpy(devInfo->SerialNum,device->SerialNum);
     std::unique_ptr<sql::Connection> con;
     try {
          sql::Driver * driver =get_driver_instance();
          con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
          con->setSchema(DB);

          std::string devFullSerial_s= devInfo->FullSerialNum;
          std::string devSoftVer_s= devInfo->SoftVer;
          std::string devHardVer_s= devInfo->HardVer;
          std::string devEncodingVer_s= devInfo->encodingVer;
          std::string devSIMCardPhoneNum_s= devInfo->SIMCardPhoneNum;
          std::string devSIMCardSN_s= devInfo->SIMCardSN;
          std::string devAudioFormat="";
          if(devInfo->AudioFormat==0) devAudioFormat="G.722";
          else if(devInfo->AudioFormat==1) devAudioFormat="G.711U";
          else if(devInfo->AudioFormat==2) devAudioFormat="G.711A";
          else if(devInfo->AudioFormat==3) devAudioFormat="G.726";
          else if(devInfo->AudioFormat==4) devAudioFormat="AAC";
          else if(devInfo->AudioFormat==5) devAudioFormat="MP2L2";
          else if(devInfo->AudioFormat==6) devAudioFormat="PCM";
          /*std::string devNetworkType="";
          if(devInfo->NetworkType==1) devNetworkType="10 MB half-duplex";
          else if(devInfo->NetworkType==2) devNetworkType="10 MB full-duplex";
          else if(devInfo->NetworkType==3) devNetworkType="100 MB half-duplex";
          else if(devInfo->NetworkType==4) devNetworkType="100 MB full-duplex";
          else if(devInfo->NetworkType==5) devNetworkType="10 MB/100 MB/1000 MB self-adaptive";
          else if(devInfo->NetworkType==6) devNetworkType="1000 MB full-duple";*/
          string sqlQuery = "UPDATE `EQUIPEMENT` SET Full_Serial_Number=?, `Nam_Live-Guarding`=? WHERE ID_DB=?";
          std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
          pstmt->setString(1, devFullSerial_s);
          pstmt->setString(2,getDevName(device->LoginID));
          pstmt->setString(3, device->ID_DB_EQUIPEMENT);
          pstmt->executeUpdate();
          // check if hik info exist exist 
          sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
          bool test=false;
          std::unique_ptr<sql::Statement> stmt(con->createStatement());
          std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
          while (res->next()) {
               test=true;
               break;
          }
          //insert hik info
          if(!test){
               sqlQuery = "INSERT INTO `Hik_info_Axpro` (ID_Equipement,Encoding_version, \
               Hardware_version,Software_version,SIM_card_number,Serial_No_SIM,Audio_format,Num_2way_audio_chan,\
               Total_num_alarm_outputs,Total_num_alarm_inputs,Max_digit_num_chan,Type_ref) VALUES(?,?,?,?,?,?,?,?,?,?,?,?)";
               std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
               pstmt->setString(1, device->ID_DB_EQUIPEMENT);
               pstmt->setString(2, devEncodingVer_s);
               pstmt->setString(3, devHardVer_s);
               pstmt->setString(4, devSoftVer_s);
               pstmt->setString(5, devSIMCardPhoneNum_s);
               pstmt->setString(6, devSIMCardSN_s);
               pstmt->setString(7, devAudioFormat);
               pstmt->setInt(8, devInfo->two_wayAdudioChan);
               pstmt->setInt(9, devInfo->totalAlarmOut);
               pstmt->setInt(10, devInfo->totalAlarmIn);
               pstmt->setInt(11, devInfo->maxDigitChannelNumbr);
               pstmt->setInt(12, devInfo->Type);
               
               pstmt->execute();
          }
          else{
               sqlQuery = "UPDATE `Hik_info_Axpro` SET Encoding_version=?, \
               Hardware_version=?,Software_version=?,SIM_card_number=?,Serial_No_SIM=?,Audio_format=?,Num_2way_audio_chan=?,\
               Total_num_alarm_outputs=?,Total_num_alarm_inputs=?,Max_digit_num_chan=?,Type_ref=? WHERE ID_Equipement=?";
               std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
               pstmt->setString(1, devEncodingVer_s);
               pstmt->setString(2, devHardVer_s);
               pstmt->setString(3, devSoftVer_s);
               pstmt->setString(4, devSIMCardPhoneNum_s);
               pstmt->setString(5, devSIMCardSN_s);
               pstmt->setString(6, devAudioFormat);
               pstmt->setInt(7, devInfo->two_wayAdudioChan);
               pstmt->setInt(8, devInfo->totalAlarmOut);
               pstmt->setInt(9, devInfo->totalAlarmIn);
               pstmt->setInt(10, devInfo->maxDigitChannelNumbr);
               pstmt->setInt(11, devInfo->Type);
               pstmt->setString(12, device->ID_DB_EQUIPEMENT);
               pstmt->executeUpdate();
          }
          con->close();
     }
     catch (sql::SQLException &e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
          if (con) con->close();
          return false;
     }
     return true;

}

/// get additional info
bool getDevAddInfo(const LONG lUserID,DEV_ADD_REG_INFO *devAddInfo){
     NET_EHOME_CONFIG devConfig_p{};
     NET_EHOME_CONFIG *devConfig=&devConfig_p;
     devConfig->pCondBuf=nullptr;
     devConfig->dwCondSize=sizeof(devConfig->pCondBuf);
     devConfig->pInBuf=nullptr;
     devConfig->dwInSize=sizeof(devConfig->pInBuf);
     NET_EHOME_DEVICE_INFO *devInfo=new NET_EHOME_DEVICE_INFO();
     devConfig->pOutBuf=devInfo;
     devConfig->dwOutSize=sizeof(*devInfo);
     /* get device information*/
     if(NET_ECMS_GetDevConfig(lUserID,NET_EHOME_GET_DEVICE_INFO,devConfig,sizeof(devConfig_p))){
     
          /*printf("Total number of channels (analog and digital channels): %d\n",devInfo->dwChannelAmount);
          printf("Device type: %d\n",devInfo->dwDevType);
          printf("Device serial No: %s\n",devInfo->sSerialNumber);
          printf("Number of analog video channels: %d\n",devInfo->dwChannelNumber);
          printf("Start No. of video channel: %d\n",devInfo->dwStartChannel);
          printf("Number of HDDs in the device: %d\n",devInfo->dwDiskNumber);
          printf("Total number of alarm inputs: %d\n",devInfo->dwAlarmInAmount);
          printf("Number of alarm inputs linked with analog channel: %d\n",devInfo->dwAlarmInPortNum);
          printf("Total number of alarm outputs: %d\n",devInfo->dwAlarmOutAmount);
          printf("Number of alarm outputs linked with analog channel: %d\n",devInfo->dwAlarmOutPortNum);
          printf("Start No. of video channel.! %d\n",devInfo->dwStartChannel);
          printf("Number of two-way audio channels: %d\n",devInfo->dwAudioChanNum);
          printf("Maximum number of digital channels supported by device: %d\n",devInfo->dwMaxDigitChannelNum);
          printf("Audio format of two-way audio: %d\n",devInfo->dwAudioEncType);
          printf("Serial No. of SIM card (extension of mobile device): %s\n",devInfo->sSIMCardSN);
          printf("SIM card number (extension of mobile device): %s\n",devInfo->sSIMCardPhoneNum);
          printf("Supported number of channel-zero: %d\n",devInfo->dwSupportZeroChan);
          printf("Start No. of channel-zero, the default No. is 10000:%d\n",devInfo->dwStartZeroChan);
          */
          // add data to structure add info
          sprintf(devAddInfo->FullSerialNum,(char *)devInfo->sSerialNumber,MAX_SERIALNO_LEN);
          devAddInfo->AudioFormat=devInfo->dwAudioEncType;
          devAddInfo->Type=devInfo->dwDevType;
          devAddInfo->totalAlarmIn=devInfo->dwAlarmInAmount;
          devAddInfo->totalAlarmOut=devInfo->dwAlarmOutAmount;
          devAddInfo->maxDigitChannelNumbr=devInfo->dwMaxDigitChannelNum;
          devAddInfo->two_wayAdudioChan=devInfo->dwAudioChanNum;
          strcpy(devAddInfo->SIMCardPhoneNum,(char*)devInfo->sSIMCardPhoneNum);
          strcpy(devAddInfo->SIMCardSN,(char*)devInfo->sSIMCardSN);
     }
     else{
          printf("error getDevAddInfo1: %d\n",NET_ECMS_GetLastError());
          return false;
     } 
     delete devInfo;

     /*get version information */
     NET_EHOME_VERSION_INFO *devVer=new NET_EHOME_VERSION_INFO();
     devConfig->pOutBuf=devVer;
     devConfig->dwOutSize=sizeof(*devVer);
     if(NET_ECMS_GetDevConfig(lUserID,NET_EHOME_GET_VERSION_INFO,devConfig,sizeof(devConfig_p))){
          /*printf("Software version No: %s\n",devVer->sSoftwareVersion);
          printf("Hardware version No: %s\n",devVer->sHardwareVersion);
          printf("Encoding version No: %s\n",devVer->sDSPSoftwareVersion);
          printf("Panel version No: %s\n",devVer->sPanelVersion);*/
          // add data to structure add info
          sprintf(devAddInfo->HardVer,(char *)devVer->sHardwareVersion,MAX_VERSION_LEN);
          sprintf(devAddInfo->SoftVer,(char *)devVer->sSoftwareVersion,MAX_VERSION_LEN);
          sprintf(devAddInfo->encodingVer,(char *)devVer->sDSPSoftwareVersion,MAX_VERSION_LEN);
     }
     else{
          printf("error getDevAddInfo2: %d\n",NET_ECMS_GetLastError());
          return false;
     } 
     delete devVer;
     /* get network parameters*/
     
     /*NET_EHOME_NETWORK_CFG *devNetwork=new NET_EHOME_NETWORK_CFG();
     devConfig->pOutBuf=devNetwork;
     devConfig->dwOutSize=sizeof(*devNetwork);
     BYTE mac[6]= {0};
     BYTE *mac_p=mac;
     if(NET_ECMS_GetDevConfig(lUserID,NET_EHOME_GET_NETWORK_CFG,devConfig,sizeof(devConfig_p))){
          printf("Local IP address of device: %s\n",devNetwork->struEtherNet.struDevIP.sIpV4);
          printf("Device mask addres: %s\n",devNetwork->struEtherNet.struDevIPMask.sIpV4);
          printf("Network card type: %d\n",devNetwork->struEtherNet.dwNetInterface);
          printf("Device port No: %d\n",devNetwork->struEtherNet.wDevPort);
          printf("IP address of security control panel: %s\n",devNetwork->struAlarmHostIP.sIpV4);
          printf("Port No. of security control panel: %d\n",devNetwork->wAlarmHostPort);
          printf("IP address of analytics server: %s\n",devNetwork->struIPResolver.sIpV4);
          printf("Port No. of analytics server: %d\n",devNetwork->wIPResolverPort);
          //BYTE array[6]=devNetwork->struEtherNet.byMACAddr;
          char hexstr[19];
          int i;
          for (i=0; i<sizeof(devNetwork->struEtherNet.byMACAddr); i++) {
          if(i!=sizeof(devNetwork->struEtherNet.byMACAddr)-1)sprintf(hexstr+i*3, "%02x:", devNetwork->struEtherNet.byMACAddr[i]);
          else sprintf(hexstr+i*3, "%02x", devNetwork->struEtherNet.byMACAddr[i]);
          }
          //hexstr[i*2] = 0;

          printf("Device MAC address: %s\n",hexstr);
          printf("Gateway address: %s\n",devNetwork->struGateWayIP.sIpV4);
          // add data to structure add info

          devAddInfo->NetworkType=devNetwork->struEtherNet.dwNetInterface;
     }
     else printf("error getDevAddInfo3: %d\n",NET_ECMS_GetLastError());
     delete devNetwork;*/
     /*get basic device information*/
     /*NET_EHOME_DEVICE_CFG *devCfg=new NET_EHOME_DEVICE_CFG();
     devConfig->pOutBuf=devCfg;
     devConfig->dwOutSize=sizeof(*devCfg);
     if(NET_ECMS_GetDevConfig(lUserID,NET_EHOME_GET_DEVICE_CFG,devConfig,sizeof(devConfig_p))){
          printf("Device name: %s\n",devCfg->sServerName);
     
     }
     else printf("error getDevAddInfo4: %d\n",NET_ECMS_GetLastError());
     delete devCfg;*/
     return true;
}
/**************************/
//// get the number of the connected device 

int getConnectedDevice(Device *head){
     int count=0;
     while(head !=nullptr){
          count++;
          head=head->next;
     }
     return count;
}
void deleteConnectedDevice(Device **head_ref, int id){
     Device *tmp=*head_ref;
     Device *prev=nullptr;
     if(tmp!=nullptr && tmp->LoginID==id){
          *head_ref=tmp->next;
          delete tmp;
          return;
     }
     while(tmp!=nullptr && tmp->LoginID!=id){
          prev=tmp;
          tmp=tmp->next;
     }
     if(tmp!=nullptr){
          prev->next=tmp->next;
          delete tmp;
          return;
     }
     return;
}
void addConnecteDevice(Device *head, Device *device){
     while(head->next){
     head=head->next;}
     head->next=device;

}
Device* getKLastAddDev(Device *head,int k,int s){
     Device *tmp=head;
     int p=0;
     while(tmp!=nullptr && p<s-k){
          tmp=tmp->next;
          p++;

     } 
     return tmp;
}
// check if device is exist
bool isConnected(const Device *head,LONG LloginID){
     while(head){
          if(head->LoginID==LloginID) return true;
          head=head->next;
     }
     return false;
}
// get decvice
Device* getDevice(Device *head,LONG lLoginID){
     while(head){
          if(head->LoginID==lLoginID){
               return head; 
          }
          head=head->next;
     }
     return nullptr;
}
//search
Device* searchDevice(Device *head,const char* serial){
     while(head){
          if(strcmp(serial,head->SerialNum)==0){
               //Device *device=head;
               return head;
          }
          head=head->next;
     }
     return nullptr;
}
void printConnectedDevice(Device *head){
     if(head) printf("\n");
     while(head){
          printf("id::[%s] login::[%d] Serial::[%s]",head->ID_DB_EQUIPEMENT,head->LoginID,head->SerialNum);
          if(!head->next) printf("\n");
          head=head->next;
          
     }
     //;
}
/***********************************/
string mac2String(BYTE *ar){
  string s;
  for (int i = 0; i < 6; ++i)
  {
    char buf[3];
    sprintf(buf, "%2X", *(ar+i));
    s += buf;
    if (i < 5) s +=":";
  }
  return s;
}
bool isInt(const char *arr){
     const int n=strlen(arr);
     for(int i=0;i<n;i++){
          if(!isdigit(arr[i]))return false;
     }
     return true;
}

/****************/

void devCtrlCommand(LONG lUserID){
     char xml[]="<Params>\r\n\
<ConfigCmd>GetDevAbility</ConfigCmd>\r\n\
<ConfigParam1>1</ConfigParam1>\r\n\
<ConfigParam2>0</ConfigParam2>\r\n\
<ConfigParam3>0</ConfigParam3>\r\n\
<ConfigParam4>0</ConfigParam4>\r\n\
</Params>\r\n";
     //char xml_arr[xml.length()+1];
     //strcpy(xml_arr,xml.c_str());
     NET_EHOME_XML_CFG devStatus={0};
     DWORD dwConfigSize=sizeof(devStatus);
     /*FILE *req_file = nullptr;
     string filename_req="./xml/GetDevAbility_input.xml";
     req_file = fopen(filename_req.c_str(),"rb");
     fseek(req_file,0,SEEK_END);
     int size_req = ftell(req_file);
     fseek(req_file, 0, SEEK_SET);
     char *req = (char *)malloc(size_req + 1);
     fread(req, size_req, 1, req_file);
     fclose(req_file);
     req[size_req] = 0;*/
     //fclose(req_file);
     /// 
     FILE *resp_file = nullptr;
     string filename_resp="./xml/GetDevAbility_output.xml";
     resp_file = fopen(filename_resp.c_str(),"rb");
     fseek(resp_file,0,SEEK_END);
     int size_resp = ftell(resp_file);
     char cmd[]="GetDevAbility";
     devStatus.pCmdBuf=&cmd;
     devStatus.dwCmdLen=strlen(cmd)+1;
     devStatus.pInBuf=&xml;
     devStatus.dwInSize=strlen(xml)+1;
     char message[size_resp];
     devStatus.pOutBuf=&message;
     devStatus.dwOutSize=size_resp+1;
     devStatus.dwRecvTimeOut=30 * 1000;
     printf("size %d %d\n",strlen(xml),sizeof(xml));
     printf("size = %d ,commande \n %s\n",devStatus.dwInSize,(char *)devStatus.pInBuf);
     if(NET_ECMS_XMLConfig(lUserID,&devStatus,dwConfigSize)) printf("xml resp %s\n",message);
     else printf("error  command: %d\n",NET_ECMS_GetLastError());

     
     /*FILE *p_file = fopen("./xml/XML_DeviceCap.xml","rb");
     fseek(p_file,0,SEEK_END);
     int size = ftell(p_file);
     fclose(p_file);
     /// ////
     //printf("size of xml_devicecap :%d\n",size);
     char url[]="GET /ISAPI/System/capabilities";
     char message[size];
     NET_EHOME_PTXML_PARAM lpParam={0};
     lpParam.pRequestUrl=(char*)url;
     lpParam.dwRequestUrlLen=sizeof(url);
     lpParam.pOutBuffer=&message;
     lpParam.dwOutSize=size;
     if(NET_ECMS_ISAPIPassThrough(lUserID,&lpParam)) printf("Hik-Connect: %s\n",message);
     else printf("error suport %d\n",NET_ECMS_GetLastError());*/
     
     

	
}
void devBinaryCfg(LONG lUserID){

     /*Get the working status of device. */
     LONG dwCommand=0x70;
     NET_EHOME_BINARY_SEND_DATA pSendData={};
     NET_EHOME_BINARY_RECV_DATA pRecvData={};
     pSendData.dwSize=sizeof(pSendData);
     pSendData.dwRecvTimeOut=60*1000;
     pRecvData.dwSize=sizeof(pRecvData);
     NET_EHOME_TERM_IP_ADDRESS terminalInfo={};
     pRecvData.dwOutBufferSize=sizeof(terminalInfo);
     pRecvData.lpOutBuffer=&terminalInfo;
     if(NET_ECMS_STDBinaryCfg(lUserID,dwCommand,&pSendData,&pRecvData)) printf("done binary: %s\n",terminalInfo.szIpVersion);
     else printf("error binary %d\n",NET_ECMS_GetLastError());


}
int NET_CMS_ISAPI_GET_BUFF(LONG lUserID, char url[], string inPath,int multi,char **buffer){
     try{
     //cerr<<"this clinet "<<to_string(lUserID)<<endl;
     FILE *p_file=fopen(inPath.c_str(),"rb");
     if (p_file == nullptr) {
          string err="Error opening file "+inPath;
          throw std::runtime_error(err);
     }
     fseek(p_file,0,SEEK_END);
     long size=ftell(p_file);
     fclose(p_file);
     //char *message;
     //message=(char*)malloc(size*multi*sizeof(char));
     char message[size*multi]={'\0'};
     NET_EHOME_PTXML_PARAM lpParam={};
     lpParam.pRequestUrl=url;
     lpParam.dwRequestUrlLen=strlen(url);
     lpParam.dwOutSize=size*multi;
     lpParam.pOutBuffer=&message;
     if(NET_ECMS_ISAPIPassThrough(lUserID,&lpParam)){
          //printf("Done ISAPI GET\n");
          //printf("buffer: %s\n",message);
          *buffer=new char[size*multi];
          strcpy(*buffer,message);
          //printf("buffer: %s\n",*buffer);
          return 1;
          
     } 
     else
     cerr << std::string("[") + timestamp() + std::string("] [") + "URL "+url+ std::string("]") + "ISAPI GET error: "+to_string(NET_ECMS_GetLastError())<< std::endl;
     }
     catch (const std::exception& e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] Files: " << e.what() << std::endl;
     }

     return 0;
}
bool NET_CMS_ISAPI_GET_CAP(LONG lUserID, char url[], string inPath){
     try{
          //cerr<<"this clinet "<<to_string(lUserID)<<endl;
     FILE *p_file=fopen(inPath.c_str(),"rb");
     if (p_file == nullptr) {
          string err="Error opening file "+inPath;
          throw std::runtime_error(err);
     }
     fseek(p_file,0,SEEK_END);
     long size=ftell(p_file);
     fclose(p_file);
     char message[size]={'\0'};
     NET_EHOME_PTXML_PARAM lpParam={};
     lpParam.pRequestUrl=url;
     lpParam.dwRequestUrlLen=strlen(url);
     lpParam.dwOutSize=size;
     lpParam.pOutBuffer=&message;
     if(NET_ECMS_ISAPIPassThrough(lUserID,&lpParam)){
         //printf("cap\n%s\n",message);

          return true;
     }
     else
     cerr << std::string("[") + timestamp() + std::string("] [") + "LoginSDK "+to_string(lUserID)+ std::string("]") + "ISAPI GET error: "+to_string(NET_ECMS_GetLastError())<< std::endl;
     }
     catch (const std::exception& e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] Files: " << e.what() << std::endl;
     }
     return false;
}
char* NET_CMS_ISAPI_GET_CAP_BUFF(LONG lUserID, char url[], string inPath){
     try{
     //cerr<<"this clinet "<<to_string(lUserID)<<endl;
     FILE *p_file=fopen(inPath.c_str(),"rb");
     if (p_file == nullptr) {
          string err="Error opening file "+inPath;
          throw std::runtime_error(err);
     }
     fseek(p_file,0,SEEK_END);
     long size=ftell(p_file);
     fclose(p_file);
     char message[size]={'\0'};
     NET_EHOME_PTXML_PARAM lpParam={};
     lpParam.pRequestUrl=url;
     lpParam.dwRequestUrlLen=strlen(url);
     lpParam.dwOutSize=size;
     lpParam.pOutBuffer=&message;
     if(NET_ECMS_ISAPIPassThrough(lUserID,&lpParam)){
          //printf("Done ISAPI GET\n");
          //printf("buffer: %s\n",message);
          static char* buffer=(char*)malloc(size*sizeof(char));
          strcpy(buffer,message);
          return buffer;
     }
     else
     cerr << std::string("[") + timestamp() + std::string("] [") + "Url "+url+ std::string("]") + "ISAPI GET error: "+to_string(NET_ECMS_GetLastError())<< std::endl;
     
     }
     catch (const std::exception& e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] Files: " << e.what() << std::endl;
     }
     return nullptr;
}
int NET_CMS_ISAPI_PUT(LONG lUserID, char url[], char *inBuffer, string outPath,char **outBuffer){
     try{
     FILE *p_file=fopen(outPath.c_str(),"rb");
     if (p_file == nullptr) {
          string err="Error opening file "+outPath;
          throw std::runtime_error(err);
     }
     fseek(p_file,0,SEEK_END);
     long size=ftell(p_file);
     fclose(p_file);
     char message[size]={'\0'};
     NET_EHOME_PTXML_PARAM lpParam={};
     lpParam.pRequestUrl=url;
     lpParam.dwRequestUrlLen=strlen(url);
     lpParam.dwOutSize=size;
     lpParam.pOutBuffer=&message;
     if(inBuffer!=nullptr){
          lpParam.dwInSize=strlen(inBuffer);
          lpParam.pInBuffer=inBuffer;
          //printf("strlen %d\n",strlen(inBuffer));
     }
     if(NET_ECMS_ISAPIPassThrough(lUserID,&lpParam)){
          //printf("ISAPI PUT %s\n",message);
          *outBuffer=(char*)malloc(size*sizeof(char));
          strcpy(*outBuffer,message);
          return 1;
     }
     else
     cerr << std::string("[") + timestamp() + std::string("] [") + "LoginSDK "+to_string(lUserID)+ std::string("]") + "ISAPI PUT error: "+to_string(NET_ECMS_GetLastError())<< std::endl;
     
     }
     catch (const std::exception& e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] Files: " << e.what() << std::endl;
     }
     return 0;
}
int NET_CMS_ISAPI_PUT(LONG lUserID, char url[], const string input, const string outPath,char **outBuffer){
     try{
     printf("ISAPI PUT IN %s\n",input.c_str());
     FILE *p_file=fopen(outPath.c_str(),"rb");
     if (p_file == nullptr) {
          string err="Error opening file "+outPath;
          throw std::runtime_error(err);
     }
     fseek(p_file,0,SEEK_END);
     long size=ftell(p_file);
     fclose(p_file);
     char message[size]={'\0'};
     //printf("CMD:: \n%s\n",input.c_str());
     NET_EHOME_PTXML_PARAM lpParam={};
     lpParam.pRequestUrl=url;
     lpParam.dwRequestUrlLen=strlen(url);
     lpParam.dwOutSize=size;
     lpParam.pOutBuffer=&message;
     if(input!=""){
          lpParam.dwInSize=input.length();
          lpParam.pInBuffer=(char*)input.c_str();
          //printf("strlen %d %s\n",lpParam.dwInSize,lpParam.pInBuffer);
     }
     if(NET_ECMS_ISAPIPassThrough(lUserID,&lpParam)){

          printf("ISAPI PUT OUT %s\n",message);

          *outBuffer=(char*)malloc(size*sizeof(char));
          strcpy(*outBuffer,message);
          return 1;
     }
     else
     cerr << std::string("[") + timestamp() + std::string("] [") + "LoginSDK "+to_string(lUserID)+ std::string("]") + "ISAPI PUT error: "+to_string(NET_ECMS_GetLastError())<< std::endl;
     }
     catch (const std::exception& e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] Files: " << e.what() << std::endl;
     }
     return 0;
}
int NET_CMS_ISAPI_PUT(LONG lUserID, char url[], const string input, const string outPath,int multi,char **outBuffer){
     try{
     printf("ISAPI PUT IN %s\n",input.c_str());
     FILE *p_file=fopen(outPath.c_str(),"rb");
     if (p_file == nullptr) {
          string err="Error opening file "+outPath;
          throw std::runtime_error(err);
     }
     fseek(p_file,0,SEEK_END);
     long size=ftell(p_file);
     fclose(p_file);
     char message[size*multi]={'\0'};
     //printf("CMD:: \n%s\n",input.c_str());
     NET_EHOME_PTXML_PARAM lpParam={};
     lpParam.pRequestUrl=url;
     lpParam.dwRequestUrlLen=strlen(url);
     lpParam.dwOutSize=size*multi;
     lpParam.pOutBuffer=&message;
     if(input!=""){
          lpParam.dwInSize=input.length();
          lpParam.pInBuffer=(char*)input.c_str();
          //printf("strlen %d %s\n",lpParam.dwInSize,lpParam.pInBuffer);
     }
     if(NET_ECMS_ISAPIPassThrough(lUserID,&lpParam)){

          printf("ISAPI PUT OUT %s\n",message);

          if(*outBuffer==nullptr)
               *outBuffer=(char*)malloc(size*multi*sizeof(char));
          else{
               if (strlen(*outBuffer)<strlen(message)) 
               return 0;
          }
          strcpy(*outBuffer,message);
          return 1;
     }
     else
     cerr << std::string("[") + timestamp() + std::string("] [") + "LoginSDK "+to_string(lUserID)+ std::string("]") + "ISAPI PUT error: "+to_string(NET_ECMS_GetLastError())<< std::endl;
     }
     catch (const std::exception& e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] Files: " << e.what() << std::endl;
     }
     return 0;
}
void updateUser(LONG lUserID){
     //char xml[]="<User xmlns=\"http://www.isapi.org/ver20/XMLSchema\" version=\"2.0\"><id>122</id><userName>d166480152791c6251786c84b9840277</userName><userOperateType>2</userOperateType><singleKeypadEnable>false</singleKeypadEnable><keypadPassword>2835a4a461cf9b7a578be3aa51bf1135</keypadPassword></User>";
     char xml[]="<User xmlns=\"http://www.isapi.org/ver20/XMLSchema\" version=\"2.0\">\r\n\
     <id>123</id>\r\n\
     <userName>souad</userName>\r\n\
     <userOperateType>3</userOperateType>\r\n\
     <singleKeypadEnable>true</singleKeypadEnable>\r\n\
     <keypadPassword>112222</keypadPassword>\r\n\
     </User>";
     //char url[]="GET /ISAPI/Security/users/122?security=1&iv=4bf875fbb960ea55ccb92a1226ff288a";
     char url[]="PUT /ISAPI/Security/users/123";
     char message[2*sizeof(xml)]={'\0'};
     NET_EHOME_PTXML_PARAM lpParam={0};
     lpParam.pRequestUrl=(char*)url;
     lpParam.dwRequestUrlLen=sizeof(url);
     lpParam.dwInSize=sizeof(xml);
     lpParam.pInBuffer=xml;
     lpParam.pOutBuffer=&message;
     lpParam.dwOutSize=2*sizeof(xml);
     if(NET_ECMS_PutPTXMLConfig(lUserID,&lpParam)) printf("update user:\n %s\n",message);
     else printf("update user  %d\n",NET_ECMS_GetLastError());

}
void updateUserPerm(LONG lUserID){
     char xml[]="<UserPermission version=\"2.0\" xmlns=\"http://www.isapi.org/ver20/XMLSchema\">\r\n\
<id>123</id>\r\n\
<userID>123</userID>\r\n\
<userType>operator</userType>\r\n\
<localPermission>\r\n\
<subSysOrZoneArm>true</subSysOrZoneArm>\r\n\
<subSysOrZoneDisarm>false</subSysOrZoneDisarm>\r\n\
<operateOutput>false</operateOutput>\r\n\
<supportLinkageSubSystemList>\r\n\
<subSystem>1</subSystem>\r\n\
</supportLinkageSubSystemList>\r\n\
<subSystemList>\r\n\
<subSystem>2</subSystem>\r\n\
</subSystemList>\r\n\
</localPermission>\r\n\
<remotePermission>\r\n\
<logOrStateCheck>true</logOrStateCheck>\r\n\
<parameterConfig>true</parameterConfig>\r\n\
<restartOrShutdown>true</restartOrShutdown>\r\n\
<upgrade>true</upgrade>\r\n\
<subSysOrZoneArm>true</subSysOrZoneArm>\r\n\
<subSysOrZoneDisarm>true</subSysOrZoneDisarm>\r\n\
<subSysOrZoneClearArm>true</subSysOrZoneClearArm>\r\n\
</remotePermission>\r\n\
</UserPermission>";
     //char url[]="GET /ISAPI/Security/users/122?security=1&iv=4bf875fbb960ea55ccb92a1226ff288a";
     char url[]="PUT /ISAPI/Security/UserPermission/123";
     char message[2*sizeof(xml)]={'\0'};
     NET_EHOME_PTXML_PARAM lpParam={0};
     lpParam.pRequestUrl=(char*)url;
     lpParam.dwRequestUrlLen=sizeof(url);
     lpParam.dwInSize=sizeof(xml);
     lpParam.pInBuffer=xml;
     lpParam.pOutBuffer=&message;
     lpParam.dwOutSize=2*sizeof(xml);
     if(NET_ECMS_PutPTXMLConfig(lUserID,&lpParam)) printf("update user perm:\n %s\n",message);
     else printf("update user  %d\n",NET_ECMS_GetLastError());
}
void addUser(LONG lUserID){
     char xml[]="<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\r\n\
<User version=\"2.0\" xmlns=\"http://www.isapi.org/ver20/XMLSchema\">\r\n\
<enabled>true</enabled>\r\n\
<userName>souad</userName>\r\n\
<password>123456</password>\r\n\
<userOperateType>3</userOperateType>\r\n\
<singleKeypadEnable>false</singleKeypadEnable>\r\n\
<keypadPassword>654321</keypadPassword>\r\n\
<userLevel>installer</userLevel>\r\n\
</User>";
     FILE *p_file=nullptr;
     p_file = fopen("./xml/XML_User.xml","rb");
     fseek(p_file,0,SEEK_END);
     int size_req = ftell(p_file);
     fseek(p_file, 0, SEEK_SET);
     char *req = (char *)malloc(sizeof(char)*size_req);
     fread(req, size_req, 1, p_file);
     fclose(p_file);
     //req[size_req] = 0;
     //////////////////
     p_file = fopen("./xml/XML_ResponseStatus.xml","rb");
     fseek(p_file,0,SEEK_END);
     int size = ftell(p_file);
     fclose(p_file);
     char url[]="/ISAPI/Security/users";
     char message[size];
     NET_EHOME_PTXML_PARAM lpParam={0};
     lpParam.pRequestUrl=(char*)url;
     lpParam.dwRequestUrlLen=sizeof(url);
     lpParam.pOutBuffer=&message;
     lpParam.dwOutSize=size;
     lpParam.dwInSize=sizeof(xml);
     lpParam.pInBuffer=(char*) xml;
     printf("new user \n %s\n",(char *)lpParam.pInBuffer);
     if(NET_ECMS_PostPTXMLConfig(lUserID,&lpParam)) printf("add user:\n %s\n",message);
     else printf("add user  %d\n",NET_ECMS_GetLastError());
}
string getDevName(LONG lLoginID){
     string url="GET /ISAPI/System/deviceInfo";
     char *msg=nullptr;
     NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_DeviceInfo.xml",1,&msg);
     //printf("msg %s\n",msg);
     if(msg!=nullptr){
          try{
               xml_node<> *dev_node;
               xml_document<> doc;
               doc.parse<0>(&msg[0]);
               dev_node=doc.first_node("DeviceInfo");
               if(dev_node){
                    if(dev_node->first_node("deviceName"))
                    return dev_node->first_node("deviceName")->value();
                    
                   
               }   
          }
          catch (const rapidxml::parse_error& e)
          {
               cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
               
          }
     }
     return "";
}
DEV_SECURITY_CAP* getSecurityCap(LONG lUserID){ 
     DEV_SECURITY_CAP secureCap={};
     // get the device security capability to know the encryption parameters  
     // isIrreversible true or false
     // salt value
     FILE *p_file = nullptr;
     p_file = fopen("./xml/XML_SecurityCap.xml","rb");
     fseek(p_file,0,SEEK_END);
     int size = ftell(p_file);
     fclose(p_file);
     char message[size]="";

     NET_EHOME_PTXML_PARAM lpParam={};
     char url[]="GET /ISAPI/Security/capabilities";
     lpParam.pRequestUrl=(char*)url;
     lpParam.dwRequestUrlLen=sizeof(url);
     lpParam.pOutBuffer=(char*)message;
     lpParam.dwOutSize=size;
     if(NET_ECMS_ISAPIPassThrough(lUserID,&lpParam)) printf("security cap:\n %s\n",message);
     else printf("add user  %d\n",NET_ECMS_GetLastError());
     p_file = fopen("./out/securityCap.xml","w+b");
     fwrite(message,size,1,p_file);
     fclose(p_file);
     secureCap.bIrreversible=true;
     secureCap.keyIterateNum=100;
     secureCap.salt="437b1e123384415c0af4a539a10e3448251f0d888427dfaaf9ce1de854accaa8";
     secureCap.secureVer=1;
     /*// Generate encryption key
     string strUserName="panelconect@gmail.com";
     string strUserPass="@3q?Z62aaa?";
     string strSalt="437b1e123384415c0af4a539a10e3448251f0d888427dfaaf9ce1de854accaa8";
     int iKeyIterateNum=100;
     bool bIrreversible=true;
     char szOut[64];
     string str=strUserName;
     str+=strSalt+strUserPass;
     str=sha256(str);
     str+="AaBbCcDd1234!@#$";
     for (int i = 0; i < iKeyIterateNum; i++) str = sha256(str);

     printf("sha256: %s\nlenght: %d\n",str,str.length());*/
     return &secureCap;
}
/*string calcSha256(string strUser, BYTE szSalt[], string strPassword){
     string strSrcData = strUser;
     if (sizeof(szSalt) > 64)
     {
     return nullptr;
     }
     char szRealSalt[sizeof(szSalt)+1];
     memcpy(szRealSalt, szSalt, sizeof(szSalt));        
     szRealSalt[sizeof(szSalt)]='\0';
     string strRealSalt(szRealSalt);
     strSrcData = strSrcData + strRealSalt + strPassword;
     return sha256(strSrcData);
}
void getEncryptKey(string strUserName, string strSalt, string strPassword, BYTE *szOut, int
iKeyIterateNum, bool bIrreversible){
     BYTE szSalt[strSalt.length()];
     std::memcpy(szSalt,strSalt.data(),strSalt.length());
     string strSrcData ="";
     if (bIrreversible && strSalt.length() > 0)
     {
          string strIrrPsw = calcSha256(strUserName, szSalt, strPassword);
          if (strIrrPsw.length() > 64)
          {
               strSrcData = strIrrPsw.substr(0,64);
          }
          else
          {
          strSrcData = strIrrPsw;
          }
     }
     else
     {
          if (strPassword.length() > 64)
          {
               strSrcData = strPassword.substr(0,64);
          }
          else
          {
               strSrcData = strPassword;
          }
     }
     strSrcData +="AaBbCcDd1234!@#$";
     if (iKeyIterateNum <= 0)//Iterations
     {
     iKeyIterateNum = 100;
     }
     //For the SHA256 iteration, iKeyIterateNum represents the number of iterations returned by the capability set.
     for (int i = 0; i < iKeyIterateNum; i++)
     {
          strSrcData = sha256(strSrcData);
     }
     BYTE szSHA256[strSrcData.length()];
     std::memcpy(szSHA256,strSrcData.data(),strSrcData.length());
     if (sizeof(szSHA256)> 32)
     {
          szOut=(BYTE*)malloc(sizeof(BYTE)*32);
          memcpy(szOut,szSHA256,32);
     }
     else
     {
          szOut=(BYTE*)malloc(sizeof(BYTE)*sizeof(szSHA256));
          memcpy(szOut,szSHA256,sizeof(szSHA256));
     }
}
void GetInitVector(BYTE *szInitVector){
     szInitVector=(BYTE*)malloc(sizeof(BYTE)*16);
     srandom(16);
     memset(szInitVector, random(), 16);   

}
void getEncryptContent(string strInitVextor, BYTE *szAESKey, string strSrcContent, string *strOut, int
iSecurityVersion){
     BYTE szInitVextor[strInitVextor.length()];
     std::memcpy(szInitVextor,strInitVextor.data(),strInitVextor.length());
     std::vector<BYTE> szSrcContent(strSrcContent.begin(),strSrcContent.end());
     string strSrcBase64=base64_encode(&szSrcContent[0],szSrcContent.size());
     
}*/
int getMaxOf(const LONG lLoginID, string param){
     int max=1;
     char url[]="GET /ISAPI/SecurityCP/capabilities?format=json";
     char *msg=nullptr;
     //NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_SecurityCPCap.txt",1,msg);
     
     if(NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_SecurityCPCap.txt",1,&msg)){
         // printf("max of %s\n",msg);
          Json::Reader parser;
          Json::Value root;
          bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
          if(bIsParsed){
            const Json::Value values=root["SecurityCPCap"];
            max=values[param].asInt();
          }
     }
     if(max==0) return 1;
     return max;

}
//get list of device models
vector<string> getDeviceModels(const LONG lLoginID, string type){
     vector <string> models;
     char url[]="GET /ISAPI/SecurityCP/capabilities?format=json";
     char *msg=nullptr;
     //NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_SecurityCPCap.txt",1,msg);
     
     if(NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_SecurityCPCap.txt",1,&msg)){
         // printf("max of %s\n",msg);
          Json::Reader parser;
          Json::Value root;
          bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
          if(bIsParsed){
            const Json::Value values=root["SecurityCPCap"];
            if(values.isMember(type)){
               int i=0;
               while(i<values[type]["@opt"].size()){
                    models.push_back(string(values[type]["@opt"][i].asCString()));
                    i++;
               }
            }
          }
     }
     return models;
}
//DB serach device
/*bool DB_SEARCH_DEVICE(const Device *device,char *ID_Device){
     try {
          sql::Driver *driver;
          sql::Connection *con;
          sql::ResultSet *res;
          sql::PreparedStatement *pstmt;

          // Create a connection 
          driver = get_driver_instance();
          con = driver->connectn(HOSTNAME, USER, PASSWD);
          // Connect to the MySQL test database 
          con->setSchema(DB);
          ////printf("connection Succeeded\n");
          // check if user exist 
          std::string sqlQuery = "SELECT ID_DB FROM `EQUIPEMENT` WHERE ID_Appareil =? AND ID_code_Appareil =?" ;
          pstmt = con->prepareStatement(sqlQuery);
          pstmt->setString(1, devID_s);
          pstmt->setString(2, devSerial_s);
          pstmt->execute();
          res=pstmt->getResultSet();
          while (res->next()) {
               string s=res->getString("ID_DB");
               //s=s.substr(0,23);
               strcpy(ID_Device,s.c_str());
               delete res;
               delete pstmt;
               delete con;
               return true;
               
          }
          

     }
     catch (sql::SQLException &e) {
     cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
     return false;
     }
     return false;
}*/
void listToString(int *arr,string *str){
     *str="";
     int i=0;
     while(arr[i]>=0){
          //printf("zone test %d\n",arr[i]);
          *str+=to_string(arr[i])+"/";
          i++;
     }
}
void listToString(char **arr,string *str){
     *str="";
     int i=0;
     while(strcmp(arr[i],"\0")){
          *str+=arr[i];
          *str+="/";
          i++;
     }
}
void vectorToString(vector<string> vect,string *str){
     *str="";
     int i=0;
     for(i=0; i <vect.size()-1; i++) {
     *str+=vect[i]+",";
     }
     *str+=vect[i];
}
//
void vectorToString(vector<int> vect,string *str){
     *str="";
     int i=0;
     for(i=0; i <vect.size()-1; i++) {
     *str+=to_string(vect[i])+",";
     }
     *str+=to_string(vect[i]);
}
void structToString(struct holiday *node,string *str){
     *str="";
     while (node->next){
          *str+=node->start+"/"+node->end+",";
          node=node->next;
     }
     if(node) *str+=node->start+"/"+node->end;
}
//split 
std::vector<std::string> split( std::string const& original, char separator )
{
    std::vector<std::string> results;
    std::string::const_iterator start = original.begin();
    std::string::const_iterator end = original.end();
    std::string::const_iterator next = std::find( start, end, separator );
    while ( next != end ) {
        results.push_back( std::string( start, next ) );
        start = next + 1;
        next = std::find( start, end, separator );
    }
    results.push_back( std::string( start, next ) );
    return results;
}

/**************************/
//json xml response
int getJsonResponse(const char *input,char *output){
     if(input && output){
     Json::Reader parser;
     //printf("output %s\n",input);
     Json::Value root;
     bool bIsParsed=parser.parse(input,root);
     //strcpy(output,failed);
     
          if(bIsParsed){
               if(root.isMember("subStatusCode")) strcpy(output,root["subStatusCode"].asCString());
             
               if(root.isMember("statusCode")){
                    if(root["statusCode"].asInt()==1) return 1;
               }
          }   

     }

     return 0;

}
int getJsonResponse(const char *input,ResponseStatus &output){
     if(input){
     Json::Reader parser;
     //printf("output %s\n",input);
     Json::Value root;
     bool bIsParsed=parser.parse(input,root);
     //strcpy(output,failed);
     
          if(bIsParsed){
               if(root.isMember("statusCode"))
                    output.statusCode=root["statusCode"].asInt();
               if(root.isMember("statusString"))
                    output.statusString=root["statusString"].asCString();
               if(root.isMember("subStatusCode"))
                    output.subStatusCode=root["subStatusCode"].asCString();
               if(root.isMember("errorCode"))
                    output.errorCode=root["errorCode"].asInt();
               if(root.isMember("errorMsg"))
                    output.errorMsg=root["errorMsg"].asCString();
               
               if(output.statusCode==1) return 1;
               
          }   

     }

     return 0;

}
int getXmlResponse(char *input,char *output){
     if(input && output){
          //printf("output %s\n",input);
          try{
               xml_node<> *node;
               xml_document<> doc;
               doc.parse<0>(&input[0]);
               node=doc.first_node("ResponseStatus");
               if(node){
               if(node->first_node("subStatusCode"))
                    strcpy(output,node->first_node("subStatusCode")->value());
               
               if(node->first_node("statusCode")){
                    if((atoi(node->first_node("statusCode")->value()))==1) return 1;
               }
               }
          }
          catch (const rapidxml::parse_error& e)
          {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
          }
     } 
     return 0;
}
int getXmlResponse(char *input,ResponseStatus &output){
     if(input){
          //printf("output %s\n",input);
          try{
               xml_node<> *node;
               xml_document<> doc;
               doc.parse<0>(&input[0]);
               node=doc.first_node("ResponseStatus");
               if(node){
                    if(node->first_node("statusCode"))
                         output.statusCode=atoi(node->first_node("statusCode")->value());
                    if(node->first_node("statusString"))
                         output.statusString=node->first_node("statusString")->value();
                    if(node->first_node("subStatusCode"))
                         output.subStatusCode=node->first_node("subStatusCode")->value();
                    if(node->first_node("errorCode"))
                         output.errorCode=atoi(node->first_node("errorCode")->value());
                    if(node->first_node("errorMsg"))
                         output.errorMsg=node->first_node("errorMsg")->value();
                    
                    if(output.statusCode==1) return 1;
               }
          }
          catch (const rapidxml::parse_error& e)
          {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
          }
     } 
     return 0;
}
string replace(string str,string substr,int pos){
     vector<string> vec;
     string res="";
     size_t start=0;
     size_t end=str.find_first_of(',');
     while (end <= std::string::npos)
     {
          vec.emplace_back(str.substr(start, end-start));
          if (end == std::string::npos)
               break;
          start=end+1;
          end = str.find_first_of(',', start);
     }
     int i=0;
     int size=vec.size();
     while(i<size){
          if(i==pos){
                vec[i]=substr;
                break;
          }
          i++;
     }
     i=0;
     while(i<size-1){
          res+=vec[i]+",";
          i++;
     }
     res+=vec[size-1];
     return res;

}
std::string timestamp(){
     char date[32];
     time_t t = time(0);
     tm my_tm;
     #if defined(_MSC_VER) || defined(__MINGW32__)
     #ifdef CROW_USE_LOCALTIMEZONE
               localtime_s(&my_tm, &t);
     #else
               gmtime_s(&my_tm, &t);
     #endif
     #else
     #ifdef CROW_USE_LOCALTIMEZONE
               localtime_r(&t, &my_tm);
     #else
               gmtime_r(&t, &my_tm);
     #endif
     #endif
     size_t sz = strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", &my_tm);
     return std::string(date, date + sz);
}
     

bool intToBool(int i){if(i==1) return true; else return false;}
int stringToInt(const string str){
     int i=-1;
     if (str.empty()) {
          std::cerr << "Empty string\n";
          return i;
     }
     for (char c : str) {
          if (!std::isdigit(c)) {
               std::cerr << "Invalid input: non-numeric character\n";
               return i;
          }
     }
     try{
          i=std::stoi(str);
         
     }
     catch (std::invalid_argument const& ex){
     std::cerr << "std::invalid_argument::what(): " << ex.what() << '\n';
     return -1;
     }
     catch (std::out_of_range const& ex){
     std::cerr << "std::out_of_range::what(): " << ex.what() << '\n';
     return -1;
     }
     return i;
}
std::string ConvertToUTF8(const char* input, size_t length) {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    std::wstring wideStr(input, input + length);
    return converter.to_bytes(wideStr);
}