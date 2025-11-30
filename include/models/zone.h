/*Zone is a basic concept in the security control panel system. It refers to a protection area in the
system, and is regarded as the maximum recognizable unit to distinguish the alarm event. As a
connection between the detector and the security control panel, it determines whether to trigger
an alarm according to the resistance value of the alarm controller.*/
#ifndef ZONE_H
#define ZONE_H
#include "cms.h"
using namespace std;
extern int ZONE_NUMBER;
extern int ZONE_NAME_LEN;
extern int PARTITION_NUMBER;
extern int ZONE_SEQ;
extern int ZONE_CHANNEL;

typedef struct tag_DEV_ZONE_STATUS
{
    int zoneID=-1;
    int subSystemNo=-1;
    char zoneName[64]="";
    char status[32]="";
    int magnetOpenStatus=-1;
    int tamperEvident=-1;
    int shielded=-1;
    int bypassed=-1;
    int armed=-1;
    int isArming=-1;
    int alarm=-1;
    char charge[32]="";
    int chargeValue=-1;
    int signal=-1;
    int temperature=-1;
    char model[32]="";
    int stayAway=-1;
    int isViaRepeater=-1;
    int isSupportAddType=-1;
    char version[32]="";
    int deviceNo=-1;
    int abnormalOrNot=-1;
    tag_DEV_ZONE_STATUS *next=nullptr;

}DEV_ZONE_STATUS;
struct RelatedChan{
    char relator[32]="";
    int relatedChan=-1;
    char linkageCameraName[64]="";
    char cameraSeq[64]="";
    struct RelatedChan *next=nullptr;
    
};
struct CrossZoneCfg{
    int isAssociated=-1;
    //int *supportAssociatedZone=new int[ZONE_NUMBER];
    vector<int> supportAssociatedZone;
    //int *alreadyAssociatedZone=new int[ZONE_NUMBER];
    vector<int> alreadyAssociatedZone;
    vector<int> associateZoneCfg;
    int associateTime=-1;
    //int *supportLinkageChannelID=new int[ZONE_CHANNEL];
    vector<int>  supportLinkageChannelID;
    //int *alreadyLinkageChannelID=new int[ZONE_CHANNEL];
    vector<int> alreadyLinkageChannelID;
    vector<int> linkageChannelID;
};
struct RelatedPIRCAM{
    //int *supportLinkageZones=new int[ZONE_NUMBER];
    vector<int> supportLinkageZones;
    vector<int> linkageZone;
    char linkagePIRCAMName[64]="";
    
};
enum DetectorType{
    magnetic_Contact,
    slimMagneticContact,
    passiveInfraredDetector,
    curtainInfraredDetector,
    indoorDualTechnologyDetector,
    glassBreakDetector,
    pircam,
    panicButton,
    wirelessSmokeDetector,
    magnetShockDetector,
    none

};
typedef struct tag_DEV_DETECTOR
{
    int zoneID=-1;
    DetectorType detectorType=none;
    int LEDEnabled=-1;
    int heartBeatInterval=-1;
    int magneticEnabled=-1;
    char magneticType[32]="";
    int triggerNum=-1;
    char picColorResolution[64]="";
    int picNum=-1;
    int triggerTime=-1;
    char sensitivityLevel[32]="";
    int shockDetectionEnabled=-1;
    int tiltDetectionEnabled=-1;
    int tiltAngle=-1;
    int exCommPacketLoss=-1;
    char alarmLogic[32]="";
    int sameTriggeredTimeInterva=-1;
    char panicButtonType[64]="";
    int pollingOptionEnable=-1;
    char workMode[64]="";
    char triggerMode[64]="";
    vector<int> supportAssociatedRelay;
    vector<int> associateRelayCfg;
    int triggerNumLimited=-1;
    struct Input *inputList=nullptr;
    tag_DEV_DETECTOR *next=nullptr;

}DEV_DETECTOR;
struct Input{
    int enabled=-1;
    int id=-1;
    char mode[32]="";
    int pulseNum=-1;
    int timmeout=-1;
    int zoneID=-1;
    struct Input *next=nullptr;
};
typedef struct tag_DEV_ZONE
{
    int zoneID=-1;
    char zoneName[64]="";
    char detectorType[64]="";
    char zoneType[64]="";
    int subSystemNo=-1;
    vector<int> linkageSubSystem;
    vector<int> supportLinkageSubSystemList;
    int enterDelay=-1;
    int exitDelay=-1;
    int stayArmDelayTime=-1;
    int sirenDelayTime=-1;
    int stayAwayEnabled=-1;
    int chimeEnabled=-1;
    int silentEnabled=-1;
    char chimeWarningType[32]="";
    char timeoutType[32]="";
    int timeout=-1;
    int relateDetector=-1;
    char detectorSeq[64]="";
    struct RelatedChan *relatedChan=nullptr;
    struct CrossZoneCfg *crossZone=nullptr;
    struct RelatedPIRCAM *relatedPIR=nullptr;
    int doubleKnockEnabled=-1;
    int doubleKnockTime=-1;
    char newKeyZoneTriggerTypeCfg[32]="";
    char zoneStatusCfg[32]="";
    int armNoBypassEnabled=-1;
    int reportSendDelayTime=-1;
    int reportSendDelayTimeEnabled=-1;
    int finalDoorExitEnabled=-1;
    int timeRestartEnabled=-1;
    char armMode[8]="";
    char zoneAttrib[32]="" ;
    vector<int> chan;
    //tag_DEV_DETECTOR *detector=nullptr;
    tag_DEV_ZONE *next=nullptr;

}DEV_ZONE;
//Get  zone configuration capability
bool getZoneConfigCap(const LONG lLoginID);
//Get multiple zones'parameters
int getAllZoneParam(const LONG lLoginID,DEV_ZONE *zone_list);
//Get parameters of a specific zone
int getZoneParam(const LONG,DEV_ZONE *zone);
//Set the parameters of a specific zone
int setZoneParam(const LONG lLoginID,DEV_ZONE *zone,char *resp);
//add zone and detector
int addZone(const LONG lLoginID,DEV_ZONE *zone,char *resp);
//get number of zones
int getZonCount(const LONG lLoginID);
//Get configuration capability of detector
bool getDetectorConfigCap(const LONG lLoginID,DetectorType det);
//Get parameters of the detector of a specific zone
int getDetectorParam(const LONG lLoginID,DEV_DETECTOR *detector);
//Set Detector param
int setDetectorParam(const LONG lLoginID,DEV_DETECTOR *detector,char *resp);
//Get all  zone status.
int getAllZoneStatus(const LONG lLoginID, DEV_ZONE_STATUS *zone_status);
//get zone status
int getZoneStatus(const LONG lLoginID,DEV_ZONE_STATUS *zone_status);
//
int zoneBypass(const LONG lLoginID,const int zoneID,const int cmd,char *resp);
/* DB */
bool DB_INSERT_ALL_ZONES_PARAM(const Device *device,DEV_ZONE *zone_list);
bool DB_INSERT_ALL_ZONES_STATUS(const Device *device,DEV_ZONE_STATUS *status);
bool DB_INSERT_ZONE_PARAM(const Device *device,DEV_ZONE *zone);
bool DB_INSERT_ZONE_STATUS(const Device *device,DEV_ZONE_STATUS *status);
int DB_INSERT_ZONE_COUNT(const Device *device);
bool DB_INSERT_DETECTOR_PARAM(const Device *device,DEV_DETECTOR *detector);
bool DB_UPDATE_ZONE_PARAM(const Device *device,DEV_ZONE *zone,char *resp);
bool DB_UPDATE_DETECTOR_PARAM(const Device *device,DEV_DETECTOR *detector,char *resp);
bool DB_UPDATE_ZONE_BYPASS(const Device *device,const int zoneID,const int cmd,char *resp);
/*************/
DetectorType stringToEnum(const string &str);
string enumeToString(DetectorType detectorType);

#endif // !ZONE_H
//http://192.168.1.35/ISAPI/SecurityCP/status/transmitterStatus?format=json
//http://192.168.1.35/ISAPI/SecurityCP/Configuration/zones/mode/capabilities?format=json
//http://192.168.1.35/ISAPI/SecurityCP/Configuration/zones/mode?format=json PUT
/*{"ZoneMode":{"mode":"enter","sequence":"Q1388576-1","deviceType":"-1x-1-1-1-11"}}: */