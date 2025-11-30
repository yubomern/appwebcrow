#ifndef NETWORK_H
#define NETWORK_H
#include "cms.h"
using namespace std;
typedef struct tag_DEV_NETWORK
{
    int id=-1;
    char ipVer[32]="v4"; //v4 v6 dual
    char ip[128]="";
    char mask[128]="";
    char gateway[128]="";
    char dns1[128]="";
    char dns2[128]="";
    char  MAC[192]="";
    char type[32]=""; //dynamique statique
    //DEV_PROTOCOL *protocol=nullptr;
    int protocolHTTP=-1;
    struct tag_DEV_NETWORK *next=nullptr;


}DEV_NETWORK;
typedef struct tag_DEV_PROTOCOL
{
    int id=-1;
    char protocol[16]=""; 
    int  portNo=-1;
    struct tag_DEV_PROTOCOL *next=nullptr;


}DEV_PROTOCOL;
typedef struct tag_DEV_ARC
{

    int id=-1;
    int enabled=-1;
    int spareEnabled=-1;
    char addrType[32]="";
    char ipVersion[32]="";
    char hostName[128]="";
    char ipAddress[128]="";
    int port=-1;
    char centerAccount[128]="";
    char protocol[32]="";
    char protocolVersion[32]="";
    char transMode[32]="";
    int timeout=-1;
    int retryTime=-1;
    int periodicTestEnabled=-1;
    int periodicTestTimeCfg=-1;
    char company[128]="";
    char pircamUploadMode[32]="";
    int timeStampGMTEnabled=-1;
    int alarmRecheckEnabled=-1;
    struct tag_DEV_ARC *next=nullptr;
}DEV_ARC;

typedef struct tag_DEV_EHOME
{
    int id=-1;
    int enabled=-1;
    int port=-1;
    char key[32]="";
    char devID[MAX_DEVICE_ID_LEN]="";
    char addressingFormatType[32]="";
    char hostName [128]="";
    char ipAddress[128]="";
    int registerStatus=-1;
    int netWork=-1;
    int periodicTestTime=-1;
    int periodicTestEnabled=-1;
    struct tag_DEV_EHOME *next=nullptr;
    
}DEV_EHOME;
typedef struct tag_DEV_HIK_CONNECT
{
    int enabled=-1;
    int registerStatus=-1;
    int redirect=-1;
    int periodicTestEnabled=-1;
    int periodicTestTime=-1;
    int netWork=-1;
    char addressingFormatType[32]="";
    char hostName[128]="";
    char ipAddress[128]="";
    char code[128]="";
    
}DEV_HIK_CONNECT;
typedef struct tag_DEV_FTP
{
    int id=-1;
    int enabled=-1;
    int portNo=-1;
    char userName[32]="";
    char password[32]="";
    char addressingFormatType[32]="";
    char hostname [128]="";
    char ipAddress[128]="";
    int annoyftp=-1;
    int pathDepth=-1;
    char topDirNameRule[32]="";
    char topDirName[128]="";
    char subDirNameRule[32]="";
    char subDirName[128]="";
    char uploadProtocolType[32]="";
    struct tag_DEV_FTP *next=nullptr;
    
}DEV_FTP;
typedef struct tag_DEV_SIP
{
    int enabled=-1;
    int localPort=-1;
    int registerStatus=-1;
    char addressingFormatType[32]="";
    char registrar[128]="";
    char hostName[128]="";
    int registrarPort=-1;
    int expires=-1;
    char userName[32]="";
    char password[32]="";
    int twoWay=-1;
    char protocol[32]="";
    int sirenID=0;
    vector<int> supp;
    char mode[32]="";
    struct tag_DEV_SIP *next=nullptr;
    
}DEV_SIP;
/*Alarm Receiving Center Configuration*/
//Get Configuration Capability
bool getDeviceARCCfgCap(const LONG lLoginID);
//Get Multiple ARCs' Parameters
int getDeviceAllARCParm(const LONG lLoginID, DEV_ARC* devARC);
// Get An ARC's Parameters
int getDeviceARCParam(const LONG lLoginID,const int id, DEV_ARC* devARC);
// Set An ARC's Parameters
int setDeviceARCParam(const LONG lLoginID, const DEV_ARC *arc,char *resp);
/*************************************/
//Get configuration capability of EHome server access
bool getDeviceEhomeCap(const LONG lLoginID);
// Get parameters of all EHome servers
int getDeviceAllEhomeParam(const LONG lLoginID, DEV_EHOME* ehome);
// Get parameters of a EHome server
int getDeviceEhomeParam(const LONG lLoginID,const int id, DEV_EHOME* ehome);
// set access parameters of EHome server according to the enter ID
int setDeviceEhomePara(const LONG lLoginID,const DEV_EHOME *ehome,char *resp);
/****************/
//Get the Hik-Connect access configuration capability
bool getHikConnectCap(const LONG lLoginID);
//Get  access parameters of Hik-Connect
int getHikConnectParam(const LONG lLoginID,DEV_HIK_CONNECT *hik);
//Set access parameters of Hik-Connect
int setHikConnectParam(const LONG lLoginID,DEV_HIK_CONNECT *hik,char *resp);
//Edit verification code for Hik-Connect
int setHikConnectCode();
//Get Hik-Connect QR code
int getHikConnectQR();
//Unbind devices from Hik-Connect account
int unbindHikConnect();
/*Network Interface*/
//Get configuration capability of multiple network interfaces
bool getDeviceNetworkCfgCap(const LONG lLoginID);
// Get information of multiple network interfaces
int getDeviceAllNetworkParam(const LONG lLoginID,DEV_NETWORK* network);
//get parameters of one network interface
int  getDeviceNetworkParam(const LONG lLoginID, const int id,DEV_NETWORK* network);
//set parameters of one network interface
int setDeviceNetworkParam(const LONG lLoginID,const DEV_NETWORK *net,char *resp);
void printNetwork(DEV_NETWORK *net);
/*************************************/
//File Transfer Protocol (FTP) Server
//Get configuration capability ofFTP server
bool getFTPCap(const LONG lLoginID);
//Get parameters of one FTP server
int getFTPParam(const LONG lLoginID,DEV_FTP *ftp);
//Get parameters of all FTP servers
int getAllFTPParam(const LONG lLoginID,DEV_FTP *ftp);
//Set parameters of all FTP servers
int setFTPParam(const LONG lLoginID,DEV_FTP *ftp,char *resp);
//Perform FTP server test
int setFTPTest(const LONG lLoginID,DEV_FTP *ftp,char *resp);
/*************************************/
//Session Initialization Protocol (SIP) Server
//Get configuration capability of SIP server
bool getSIPCap(const LONG lLoginID);
//Get parameters of one SIP server
int getSIPParam(const LONG lLoginID,DEV_SIP *sip);
//Get parameters of all SIP servers
int getAllSIPParam(const LONG lLoginID,DEV_SIP *sip);
//Set parameters of all SIP servers
int setSIPParam(const LONG lLoginID,DEV_SIP *sip,char *resp);
//get 2way cfg cap
bool getTwoWayCap(const LONG lLoginID);
/*****Protocol Access*****/
//Get configuration capability of protocol access
bool getProtocolCap(const LONG lLoginID);
//Get access parameters of multiple protocols
int getAllProtocolParam(const LONG lLoginID,DEV_NETWORK *net);
// set access parameters of one protocol
int setProtocolParam(const LONG lLoginID,DEV_NETWORK *net,char *resp);
/*DB*/
bool DB_INSERT_NETWORK_PARAM(const Device *device);
bool DB_INSERT_ALL_NETWORK_PARAM(const Device *device,DEV_NETWORK *net);
bool DB_UPDATE_NETWORK_PARAM(const Device *device,DEV_NETWORK *net,char *resp);
bool DB_INSERT_ARCs(const Device *device,DEV_ARC *arc,DEV_EHOME *ehome);
bool DB_INSERT_HIK(const Device *device,DEV_HIK_CONNECT *hik);
bool DB_UPDATE_HIK(const Device *device,DEV_HIK_CONNECT *hik,char *resp);
bool DB_UPDATE_ARCs(const Device *device,DEV_ARC *arc,DEV_EHOME *ehome,char *resp);
bool DB_INSERT_ALL_FTP(const Device *device,DEV_FTP *ftp);
bool DB_INSERT_FTP(const Device *device,DEV_FTP *ftp);
bool DB_UPDATE_FTP(const Device *device,DEV_FTP *ftp,char *resp);

bool DB_INSERT_SIP(const Device *device,DEV_SIP *sip);
bool DB_UPDATE_SIP(const Device *device,DEV_SIP *sip,char *resp);
#endif // !NETWORK_H
