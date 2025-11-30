#ifndef MODULES_H
#define MODULES_H
#include "cms.h"
using namespace std;
typedef struct tag_DEV_SIREN{
    
    int id=-1;
    char name[32]="";
    int volume=-1;
    int related=-1;
    char seq[32]="";
    vector<int> subSystem;
    char location[32]="";
    int LEDEnabled=-1;
    int buzzerEnabled=-1;
    int buzzEnabled=-1;
    int disarmTamperEnabled=-1;
    int alarmStrobeFlashEnabled=-1;
    int sounderAlarmDuration=-1;
    char sirenColor[32]="";
    int heartBeatInterval=-1;
    vector<int> supportLinkageSubSystemList;
    int buzzerIndicationEnabled=-1;
    int chimeIndicationEnabled=-1;
    int intercomEnabled=-1;
    int intercomDuration=-1;
    vector<string> models;
    char model[32]="";
    tag_DEV_SIREN *next;


}DEV_SIREN;
typedef struct tag_DEV_SIREN_STATUS{
    
    int id=-1;
    char name[32]="";
    char seq[32]="";
    char status[32]="";
    int tamperEvident=-1;
    int chargeValue=-1;
    int signal=-1;
    char model[32]="";
    int mainPowerSupply=-1;
    int intercomServiceEnabled=-1;
    int temperature=-1;
    int isViaRepeater=-1;
    char version[32]="";
    int deviceNo=-1;
    int abnormalOrNot=-1;
    tag_DEV_SIREN_STATUS *next;


}DEV_SIREN_STATUS;
typedef struct tag_DEV_IPC{
    int channelID=-1;
    char name[32]="";
    vector<int> supportLinkageSubSystemList;
    vector<int> linkageSubSystemList;
    char armMode[32]="";
    char zoneType[32]="";
    int enterDelay=-1;
    int exitDelay=-1;
    int stayArmDelayTime=-1;
    int reportSendDelayTime=-1;
    int reportSendDelayTimeEnabled=-1;
    char timeoutType[32]="";
    int timeout=-1;
    int stayAwayEnabled=-1;
    int silentEnabled=-1;
    int isLinkageZone=-1;
    vector<int>  supportLinkageZoneList;
    vector<int>  alreadyLinkageZoneList;
    vector<int> linkageZoneList;
    int linkageTime=-1;
    //////
    char adminProtocol[32]="";
    char addressingFormatType[32]="ipaddress";
    char ipAddress[128]="";
    char hostname[128]="";
    int managePortNo=-1;
    int srcInputPort=-1;
    char userName[32]="";
    char password[32]="";
    ////////
    int online=-1;
    int streamingProxyChannelId=-1;
    char chanDetectResult[32]="";
    
    tag_DEV_IPC *next=nullptr;


}DEV_IPC;

typedef struct tag_DEV_IPC_STREAM{
    int id=-1;
    int channelID=-1;
    char channelName[64]="";
    int stream_enabled=-1;
    int video_enabled=-1;
    int videoInputChannelID=-1;
    char videoCodecType[32]="";
    int videoResolutionWidth=-1;
    int videoResolutionHeight=-1;
    char videoQualityControlType[32]="";
    int constantBitRate=-1;
    int fixedQuality=-1;
    int maxFrameRate=-1;
    char snapShotImageType[32]="";
    int vbrLowerCap=-1;
    int vbrUpperCap=-1;
    int audio_enabled=-1;
    int audioInputChannelID=-1;
    char audioCompressionType[32]="";
    int frontRecordTime=-1;
    int afterRecordTime=-1;
    string width="";
    string heigh="";
    vector<int> front;
    vector<int> after;
    tag_DEV_IPC_STREAM *next=nullptr;


}DEV_IPC_STREAM;
typedef struct tag_DEV_CARD{
    int id=-1;
    char name[64]="";
    int enabled=-1;
    char seq[32]="";
    char type[32]="";
    char username[64]="";
    int userID=-1;
    map<int,string> names;
    tag_DEV_CARD *next=nullptr;

}DEV_CARD;
typedef struct TimeSegment{
    int id=-1;
    int enabled=-1;
    char beginTime[32]="";
    char endTime[32]="";
    TimeSegment *next=nullptr;
}TimeSegment; 
typedef struct tag_DEV_KEYPAD{
    int id=-1;
    int related=-1;
    char name[64]="";
    vector<int> subSystem;
    vector<int> supportLinkageSubSystemList;
    int alarmVoicePromptEnabled=-1;
    int muteMedicalAlarmEnabled=-1;
    int armByKeyEnabled=-1;
    int armWithoutKeyPasswordEnabled=-1;
    char seq[32]="";
    char keypadAttrib[32]="";
    int heartBeatInterval=-1;
    int exCommPacketLoss=-1;
    TimeSegment *timeSeg=new TimeSegment();
    int activeDelayEnabled=-1;
    int alarmBuzzerEnabled=-1;
    int buttonBuzzerEnabled=-1;
    char attribute[32]="";
    char armAndDisarmAuthorityCfg[32]="";
    char company[64]="";
    char phoneNo[64]="";
    int backlightBrightness=-1;
    int wakeUpTime=-1;
    char operationMode[32]="";
    vector<string> models;
    char model[32]="";
    //int deviceNo-1;
    tag_DEV_KEYPAD *next=nullptr;

}DEV_KEYPAD;
typedef struct tag_DEV_KEYPAD_STATUS{
    int id=-1;
    char name[64]="";
    char seq[32]="";
    char status[32]="";
    int tamperEvident=-1;
    char charge[32]="";
    int chargeValue=-1;
    int signal=-1;
    int temperature=-1;
    int isViaRepeater=-1;
    char version[32]="";
    int abnormalOrNot=-1;
    int deviceNo=-1;
    char model[32]="";
    tag_DEV_KEYPAD_STATUS *next=nullptr;

}DEV_KEYPAD_STATUS;
typedef struct tag_DEV_KEFOB{
    int id=-1;
    int enabled=-1;
    char name[64]="";
    char seq[32]="";
    char relatedNetUserName[64]="";
    map<int,string> names;
    vector<int> subSystem;
    vector<int> supportLinkageSubSystemList;
    map<string,string> CombKeyList;
    map<string,string> SelKeyList;
    //status
    char charge[32]="";
    int abnormalOrNot=-1;
    char version[32]="";
    char model[32]="";
    tag_DEV_KEFOB *next=nullptr;

}DEV_KEYFOB;
/*A siren is an output device that make a sound to alert people when alarm is triggered*/
//Get siren configuration capability
bool getSirenConfigCap(const LONG lLoginID);
//get max number of chan nel
vector<int> getChannels(const LONG LloginID);
// get All siren parameter
int getAllSirenParam(const LONG LloginID,DEV_SIREN *siren_list);
int getSirenParam(const LONG LloginID,DEV_SIREN *siren);
int getAllSirenStatus(const LONG LloginID,DEV_SIREN_STATUS *status);
// insert all siren to DB
bool DB_INSERT_ALL_SIREN(const Device *device,DEV_SIREN *siren);
bool DB_INSERT_ALL_SIREN_STATUS(const Device *device,DEV_SIREN_STATUS *siren);
// insert siren to DB
bool DB_INSERT_SIREN(const Device *device,DEV_SIREN *siren);
//set a siren param
int setSirenParam(const LONG lLoginID,DEV_SIREN *siren,char* resp);
int setSirenTest(const LONG lLoginID,const int id,char* resp);
int addSiren(const LONG lLoginID,DEV_SIREN *siren,char* resp);
int deleteSiren(const LONG lLoginID,const int id,char *resp);
//update siren param
bool DB_UPDATE_SIREN(const Device *device,DEV_SIREN *siren,char *resp);
bool DB_DELETE_SIREN(const Device *device,const int id,char* resp);
/******************************/
//Get  repeater configuration capability
bool getRepeaterConfigCap(const LONG lLoginID);
//Get  output module configuration capability
bool getOutputModuleConfigCap(const LONG lLoginID);
//Get  RemoteCtrl configuration capability
bool getRemoteCtrlConfigCap(const LONG lLoginID);
//Get  keypad configuration capability
bool getKeypadConfigCap(const LONG lLoginID);
//Get  card configuration capability
bool getCardConfigCap(const LONG lLoginID);
int getAllCardParam(const LONG lLoginID,DEV_CARD *card);
int getCardParam(const LONG lLoginID,DEV_CARD *card);
int setCardParam(const LONG lLoginID,DEV_CARD *card,char *resp);
int addCard(const LONG lLoginID,DEV_CARD *card,char *resp);
//Get the capability of controlling asynchronous card parameters adding mode.
bool getAddCardCap(const LONG lLoginID);
/************************/
/*Keypad Configuration*/
//Get keypad configuration capability
bool getKeypadConfigCap(const LONG lLoginID);
//Get parameters of all keypads
int getAllKeypadParam(const LONG loginId, DEV_KEYPAD *keypadList);
//Set parameters of a keypad
int setKeypadParam(const LONG loginId, DEV_KEYPAD *keypadList,char *resp);
//get keypad status
int getAllKeypadStatus(const LONG lLoginID,DEV_KEYPAD_STATUS *keypad);
int addKeypad(const LONG loginId, DEV_KEYPAD *keypad,char *resp);
 /****************************/
//Get  card reader configuration capability
bool getCardReaderConfigCap(const LONG lLoginID);
//Get  transmitter configuration capability
bool getTransmitterConfigCap(const LONG lLoginID);
/***************************/
/* Keyfob Configuration*/
//Get keyfob configuration capability
bool getKeyfobConfigCap(const LONG lLoginID);
//Get parameters of all keyfobs
int getAllKeyfobParam(const LONG loginId, DEV_KEYFOB *keyfobList);
//set keyfobparam
int setKeyfobParam(const LONG lLoginID, DEV_KEYFOB *keyfob,char *resp);
/******************************/
//Get  IPC configuration capability
bool getIPCConfigCap(const LONG lLoginID);
// get All ipc parameter
int getAllIPCsParam(const LONG LloginID,DEV_IPC *ipc_list);
int getIPCStream(const LONG lLoginID,DEV_IPC_STREAM *stream);
int setIPCParam(const LONG lLoginID,DEV_IPC *ipc,char *resp);
int setIPCStream(const LONG lLoginID,DEV_IPC_STREAM *stream,char *resp);
int addIPC(const LONG lLoginID,DEV_IPC *ipc,char *resp);
int deleteIPC(const LONG lLoginID,const int id,char *resp);
///  insert ipc to DB
bool DB_INSERT_IPC(const Device *device,DEV_IPC *ipc );
bool DB_UPDATE_IPC(const Device *device,DEV_IPC *ipc,char *resp );
bool DB_UPDATE_IPC_STREAM(const Device *device,DEV_IPC_STREAM *stream,char *resp );
bool DB_INSERT_IPC_STREAM(const Device *device,DEV_IPC_STREAM *stream );
bool DB_DELETE_IPC(const Device *device,const int id,char* resp);
//insert card
bool DB_INSERT_CARD(const Device *device,DEV_CARD *card);
bool DB_INSERT_ALL_CARD(const Device *device,DEV_CARD *card);
bool DB_UPDATE_CARD(const Device *device,DEV_CARD *card,char *resp);
bool DB_ADD_CARD(const Device *device,DEV_CARD *card,char *resp);
//insert keypad
bool DB_INSERT_KEYPAD(const Device *device,DEV_KEYPAD *keypad);
bool DB_INSERT_ALL_KEYPAD_STATUS(const Device *device,DEV_KEYPAD_STATUS *keypad);
bool DB_INSERT_ALL_KEYPAD(const Device *device,DEV_KEYPAD *keypad);
bool DB_UPDATE_KEYPAD(const Device *device,DEV_KEYPAD *keypad,char *resp);
bool DB_ADD_KEYPAD(const Device *device,DEV_KEYPAD *keypad,char *resp);
//Keyfob
bool DB_INSERT_ALL_KEYFOB(const Device *device,DEV_KEYFOB *keyfob);
bool DB_UPDATE_KEYFOB(const Device *device,DEV_KEYFOB *keyfob,char *resp);
/*************************/

#endif // !MODULESN_H
/*{"CardMode":{"mode":"enter","userID":123}}: 
{
    "Card": {
        "status": "processing",
        "id": 1,
        "enabled": false,
        "seq": "",
        "name": "",
        "cardType": "operateCard",
        "relatedNetUserName": ""
    }
}
{
    "Card": {
        "status": "failed",
        "id": 1,
        "enabled": false,
        "seq": "",
        "name": "",
        "cardType": "operateCard",
        "relatedNetUserName": ""
    }
}
*/
/*format: json
{"Siren":{"id":1,"name":"Sirène 1",
"related":true,
"seq":"Q17558081",
"volume":1,"subSystem":[1],
"location":"audio",
"alarmStrobeFlashEnabled":true,
"heartBeatInterval":300,
"sounderAlarmDuration":10,
"buzzEnabled":true,
"disarmTamperEnabled":true,
"ArmAndDisarmIndicatorCfg":{
    "LEDEnabled":false,
    "buzzerEnabled":false
    },
    "buzzerIndicationEnabled":false,
    "chimeIndicationEnabled":false,"
    intercomEnabled":true,"intercomDuration":5,
    "exCommPacketLoss":4}}: */
    /*
http://192.168.50.101:8899/ISAPI/SecurityCP/status/remoteStatus?format=json
{
    "RemoteList": [
        {
            "Remote": {
                "id": 1,
                "name": "Télécommande 1",
                "seq": "Q10779816",
                "model": "0x81000",
                "charge": "normal",
                "isViaRepeater": false,
                "subSystemList": [
                    1
                ],
                "SelKeyList": [
                    {
                        "SelKey": {
                            "key": 3,
                            "func": "queryArmState"
                        }
                    },
                    {
                        "SelKey": {
                            "key": 4,
                            "func": "stayArming"
                        }
                    }
                ],
                "CombKeyList": [
                    {
                        "CombKey": {
                            "keys": "13",
                            "func": ""
                        }
                    },
                    {
                        "CombKey": {
                            "keys": "24",
                            "func": ""
                        }
                    },
                    {
                        "CombKey": {
                            "keys": "34",
                            "func": ""
                        }
                    },
                    {
                        "CombKey": {
                            "keys": "12",
                            "func": ""
                        }
                    }
                ],
                "relatedNetUserName": "isup@liveguarding.be",
                "version": "V1.0.2",
                "deviceNo": 1,
                "abnormalOrNot": false
            }
        }
    ]
}*/