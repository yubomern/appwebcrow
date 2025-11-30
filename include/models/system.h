#ifndef SYSTEM_H
#define SYSTEM_H
#include "cms.h"
using namespace std;
typedef struct tag_DEV_SYS_PARAM
{
    int wordVoiceEnabled=-1;
    int disArmAndClearAlarmVoicePrompt=-1;
    int armingPromot=-1;
    int armedPromot=-1;
    int disarmedPromot=-1;
    int alarmPromot=-1;
    int sysVolume=-1;
    int ezvizIndicatorEnabled=-1;
    char motionDetectorRestore[32]="";
    int energySavingMode=-1;
    char jammingSensitivity[32]="";
    int oneKeyLockEnabled=-1;
    int mandatoryArmEnabled=-1;
    int armIndicatorLightAlwaysOnEnabled=-1;
    int tamperDetectionEnabled=-1;
    int tamperLinkageAlarmEnabled=-1;
    int faultMixedAutoArmEnabled=-1;
    int UKLocalCertificationEnabled=-1;
    int ATPFaultSendDelayTime=-1;
    int faultIndicatorEnabled;
    int zonesfaultArming=-1;
    int systemfaultArming=-1;
    int systemIndicatorControl=-1;
    int sounderTime=-1;
}DEV_SYS_PARAM;
typedef struct tag_DEV_STATUS
{

    bool tamperEvident=-1;
    bool ACConnect=-1;
    char EzvizNetwork[32]="";
    char batteryStatus[32]="";
    int batteryPercent=-1;
    int batteryVoltge=-1;
    char wired[32]="";
    char wifi[32]="";
    int wifiSignal=-1;
    char wifiName[128]="";
    char mobile[32]="";
    int mobileSignal=-1;
    char cloud[32]="";
    std::map<int,string> arc;
    int R3AverageNoise=-1;
    int RXAverageNoise=-1;
}DEV_STATUS;

typedef struct tag_DEV_FAULTS_PARAM
{
    int ipcDetectEnabled=-1;
    int batteryLostDetectionEnabled=-1;
    int batteryLowDetectionEnabled=-1;
    int LANDetectionEnabled=-1;
    int LANDetectionDelayTime=-1;
    int WIFIDetectionEnabled=-1;
    int WIFIDetectionDelayTime=-1;
    int cellularDetectionEnabled=-1;
    int cellularDetectionDelayTime=-1;
    int ACcheckTime=-1;
    int mainPowerDetectionEnabled=-1;
    int batteryLowDelayTime=-1;
    int batteryLostDelayTime=-1;
    int ipcDetectDelayTime=-1;

}DEV_FAULTS_PARAM;
typedef struct tag_DEV_ADVANCE_CFG
{
    int armProcessEnabled=-1;
    int delayTime=-1;
    int preAlarmEnabled=-1;
    vector<string> preventionOfArm;
    vector <string> armWithFault;
    int disArmAndClearAlarmVoicePrompt=-1;
    int armFaultTipsEnabled=-1;
}DEV_ADVANCE_CFG;
typedef struct tag_LOG_ITEM{
    string metaID="";
    string startDateTime="";
    string userName="";
    string ipAddress="";
    string object="";
    string params="";
    struct tag_LOG_ITEM *next=nullptr;

}LOG_ITEM;
typedef struct tag_DEV_LOG
{
    string searchID="";
    string majorType="";
    string minorType="";
    string startTime="";
    string endTime="";
    int position=0;
    int max=40;
    int numOfMatches=0;
    int totalMatches=0;
    int responseStatus=-1;
    char responseStatusStrg[32]="";
    LOG_ITEM *items=new LOG_ITEM();
}DEV_LOG;
typedef struct tag_DEV_TIME
{
    char timeMode[32]="";
    char localTime[260]="";
    char timeZone[260]="";
    char ipAddress[128]="";
    int portNo=-1;
    int synchronizeInterval=-1;
}DEV_TIME;
/* System Configuration*/
// Get System Configuration Capability
bool getSysCfgCap(const LONG lLoginID);
//Get System Parameters
int getSysParam(const LONG lLoginID,DEV_SYS_PARAM* sysParam);
//Set System Parameters
int setSysParam(const LONG lLoginID,DEV_SYS_PARAM* sysParam,char *resp);
/* *********************/
/* Device configuration*/
//Get Capability of SecurityControl Panel
bool getDeviceCap(const LONG lLoginID);
//Get Configuration Capability of Security Control Panel
void getDeviceCfg(const LONG lLoginID);
/***************************/
/*Device Information Settings*/
bool getDevInfoCap(const LONG lLoginID);
///Get device information
int getDevInfo(const LONG lLoginID);
//Set device information
int setDevName(const LONG lLoginID,const char *name,char *resp);
/************************/
//Shut down device
int shutdownDevice(const LONG lLoginID,char *resp);
//Reboot device 
int rebootDevice(const LONG lLoginID,char *resp);
//Restore device to defaultsettings
int resetDevice(const LONG lLoginID,char *resp);
//Get Operation and Control Capability
bool getDeviceControlCap(const LONG lLoginID);
/************************************/
/*Upgrade*/
//Get upgrade capability of peripherals' firmwares
bool getDeviceUpgradeCap(const LONG lLoginID);
//Upgrade device's firmware
int upgradeDevice(const LONG lLooginID,char *resp);
//Upgrade slave device's firmware
int upgradeDeviceSlave(const LONG lLoginID,char *res);
//Upgrade peripheral module's firmware
int upgradeDeviceModule(const LONG lLoginID,char *resp);
//Get device upgrading status 
int getDeviceUpgradeStatus(const LONG lLoginID,char *resp);
//export device cfg
int exportDeviceCfg(const LONG lLoginID);
//import device cfg
int importDeviceCfg(const LONG lLoginID,char*);
/****************/
/* Status Monitoring*/
//Get Capability of Security Control Panel's Status
bool getDeviceStatusMonitorCap(const LONG lLoginID);
//Get All Statuses of Security Control Panel
int getDeviceAllStatus(const LONG lLoginID,DEV_STATUS* sysStatus);
/**********************************/

/*Time Settings*/
// Get time configuration capability
bool getDeviceTimeCfgCap(const LONG lLoginID);
// get device time
int getDeviceTimeParam(const LONG lLoginID,DEV_TIME *time);
//set device time
int setDeviceTimeParam(const LONG lLoginID,DEV_TIME *time,char *resp);
// delete ntp server
/**************************/
//Get Wi-Fi configuration capability
/* Search for logs of security control panel*/
//To be done
/* upgrade and configuration file*/
//To be done
/* print structures*/

/*Fault detection*/
void deviceFaultDetection(LONG login);
//Get Configuration Capability of Fault Detection
bool getDeviceFaultDetectionCap(const LONG lLoginID);
//Get Fault Detection Parameters
int getDeviceFaultDetectionParam(const LONG lLoginID,DEV_FAULTS_PARAM *param);
//Set Fault Detection Parameters
int setDeviceFaultDetectionParam(const LONG lLoginID,DEV_FAULTS_PARAM *param,char *resp);
/*Registration Mode********/
//Get Configuration Capability of Registration Mode
bool getDeviceRegModeCap(const LONG lLoginID);
//Get Parameters of Registration Mode
int getDeviceRegModeParam(const LONG lLoginID,string& mode);
//Set Parameters of Registration Mode
int setDeviceRegModeParam(const LONG lLoginID,const string mode,char *resp);
/*Advanced Configuratio*///////////
//Get Advanced Configuration Capability
bool getDeviceAdvanceCfgCap(const LONG lLoginID);
//Get Advanced Configuration Parameters
int getDeviceAdvanceCfgParam(const LONG lLoginID,DEV_ADVANCE_CFG *param);
//Set Advanced Configuration Parameters
int setDeviceAdvanceCfgParam(const LONG lLoginID,DEV_ADVANCE_CFG *param,char *resp);
// Audio and Video Detection
int deviceAudVidDetection(const LONG lLoginID,DEV_ADVANCE_CFG *param);
//Get storage capability.
bool getStorageMangeCap(const LONG lLoginID);
//Search for log files
int logSearch(const LONG lLoginID,DEV_LOG *log);
/*DB*/
bool DB_INSERT_DEV_STATUS(const Device *device, DEV_STATUS *devStatus);
bool DB_INSERT_SYS_PARAM(const Device *device,DEV_SYS_PARAM *param);
bool DB_UPDATE_SYS_PARAM(const Device *device,DEV_SYS_PARAM *param,char *resp);
bool DB_UPDATE_DEV_NAME(const Device *device ,const char *name,char *resp);
bool DB_UPDATE_DEV_SHUTDOWN(const Device *device,char *resp);
bool DB_UPDATE_DEV_REBOOT(const Device *device,char *resp);
bool DB_UPDATE_DEV_RESET(const Device *device,char *resp);
bool DB_INSERT_DEV_FAULTS_PARAM(const Device *device,DEV_FAULTS_PARAM *param);
bool DB_INSERT_DEV_REG_MODE_PARAM(const Device *device,string& mode);
bool DB_INSERT_DEV_ADVANCE_CFG_PARAM(const Device *device,DEV_ADVANCE_CFG *param);
bool DB_UPDATE_DEV_FAULTS_PARAM(const Device *device,DEV_FAULTS_PARAM *param,char* resp);
bool DB_UPDATE_DEV_REG_MODE_PARAM(const Device *device,const string mode,char *resp);
bool DB_UPDATE_DEV_ADVANCE_CFG_PARAM(const Device *device,DEV_ADVANCE_CFG *param,char *resp);
bool DB_INSERT_LOGS(const Device *device,DEV_LOG *log);
bool DB_INSERT_TIME_PARAM(const Device *device,DEV_TIME *time);
bool DB_UPDATE_TIME_PARAM(const Device *device,DEV_TIME *time,char *resp);
#endif // !SYSTEM_H
