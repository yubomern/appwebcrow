/* //............................................//
            Alarm Management Service (AMS) 
// ..............................................// */ 
#ifndef AMS_H
#define AMS_H
#include"cms.h"
#include"partition.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>
#include <stdio.h>      
#include <sys/types.h>
#include <ifaddrs.h>
#include <netinet/in.h> 
#include <string.h> 
#include <arpa/inet.h>


#include <sys/ioctl.h>
#include <linux/if.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
typedef struct tag_ALARM_SIP
{
    string ID_EQUIPEMENT = ""; // Primary key of the equipment table
    string ID_Client = "";     // ID of the client
    string serial = "";        // Serial number of the equipment
    int loginSDK = -1;         // Login ID allocated by the SDK
    string loginSIP = "";      // SIP ID for the equipment
    bool groupe16 = 0;         // Indicates if the equipment belongs to group 16
} ALARM_SIP;

// change init CMS SDK config
bool AMS_INIT_CFG();
// change local CMS SDK config
bool AMS_LOCAL_CFG();
//// Alarm Register CALLBACK Function
BOOL CALLBACK AlarmMSGCallBack(LONG lHandle, NET_EHOME_ALARM_MSG *pAlarmMsg, void *pUserData);
int getAlarmInputParam(LONG lLoginID);
// insert alarm DB
void DB_INSERT_CID_ALARM(NET_EHOME_CID_INFO *cidInfo);
//search device DB
bool DB_SEARCH_DEVICE(const char devID[],ALARM_SIP *sip);
bool sipService(const ALARM_SIP *sip);
string CIDtoSIA(int cid);
string exec(const char* cmd, int& exitStatus);
#endif // AMS_H