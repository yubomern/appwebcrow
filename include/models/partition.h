/*                  Partition Configuration
Partition, which is an independent control system of a security control panel, allows you to batch
arm or disarm all zones in it. If the security control panel has two partitions, you have two
independent systems for arming or disarming.*/


#ifndef PARTITION_H
#define PARTITION_H
#include "cms.h"
using namespace std;
#define PARTITION_NAME_LEN   32
struct holiday{
    string start="";
    string end="";
    struct holiday *next=nullptr;
};
typedef struct tag_DEV_PARTITION{

    int id=0;
    char name[PARTITION_NAME_LEN]="";
    bool enabled=0;
    vector<int> linkageZones;
    vector<int> linkageKeypads;
    vector<int> linkageCardReaders;
    vector<int> linkageSirens;
    vector<int> linkageRelays;
    vector<int> linkageTransmitters;
    vector<int> linkageIPCs;
    //time settings
    int autoArmingEnable=-1;
    char autoArming[32]="";
    int autoDisarmingEnable=-1;
    char autoDisarming[32]="";
    int lateWarningEnable=-1;
    char lateWarning[32]="";
    vector<string> WeekCfg;
    int holidayEnable=-1;
    //map<string,string> HolidayCfg;
    struct holiday *HolidayCfg=nullptr;
    int weekendsExceptEnable=-1;
    int autoArmAndDisarmSoundPromotSingle=-1;
    int mandatoryArmEnabled=-1;
    struct tag_DEV_PARTITION *next=nullptr;
}DEV_PARTITION;
typedef struct tag_DEV_PARTITION_STATUS{

    int id=0;
    char name[PARTITION_NAME_LEN]="";
    int enabled=0;
    char arming[32]="";
    int alarm=0;
    int delayTime=-1;
    struct tag_DEV_PARTITION_STATUS *next=nullptr;
}DEV_PARTITION_STATUS;
// Get partition configuration capability
bool getPartitionCap(const LONG lLoginID);
// Get partition time configuration capability
bool getPartitionTimeCap(const LONG lLoginID);
//Get parameters of all partitions
int getAllPartitionParam(const LONG LloginID, DEV_PARTITION* partition);
// get eparameters of one parttition
int getPartitionParam(const LONG LloginID, DEV_PARTITION* partition);
// Set parameters enabled
int setPartitionParam(const LONG lLoginID,DEV_PARTITION *partition, char *response);
// arm partition
int armPartition(const LONG lLoginID,const int id,const int way,char *response);
int armPartitionsBatch(const LONG lLoginID,DEV_PARTITION_STATUS *partition,char *resp);
// disrm partition
int disarmPartition(const LONG lLoginID,const int id,char *response);
// disarm all partition
int disarmAllPartition(const LONG lLoginID,char *resp);
int disarmArmPartitionsBatch(const LONG lLoginID,DEV_PARTITION_STATUS *partition,char *resp);
///cmd arm disarm in batch or alone
//arming progress stay,away failed
string armingProgress(const LONG lLoginID,DEV_PARTITION_STATUS *partition,int size);
//get arm status arm disarm partielle
int getArmStatus(const LONG lLoginID,string& status);
int getAllPartitionStatus(const LONG lLoginID,DEV_PARTITION_STATUS *partition);
string &partitionSearch(const LONG lLoginID,string &str);
string &hostStatus(const LONG lLoginID,string &str);
int getPartitionStatus(const LONG lLoginID,DEV_PARTITION_STATUS *partition);
//Clear alarms for a partition.
int clearPartitionAlarms(const LONG lLoginD,const int id,char *resp);
//Clear alarms for partitions in a batch.
int clearPartitionsBatchAlarms(const LONG lLoginID,DEV_PARTITION_STATUS *partitions,char *resp);
/*                  Public Partition
Public partition is considered a special partition which can be shared by other partitions. It is
usually applied to manage or control the public area related with other areas controlled by other
partitions in one building. The public partition is armed automatically when all partitions linked
with the public partition are in the arming status. The public partition is disarmed automatically
when any of partitions linked with the public partition is in the disarming status. You can also arm
or disarm the public partition independently.*/

// TO BE DONE
// insert All partition into DB
bool DB_INSERT_ALL_PARTITIONS(const Device *device,DEV_PARTITION* partition);
bool DB_INSERT_PARTITION(const Device *device,DEV_PARTITION* partition);
bool DB_UPDATE_PARTITON_PARAM(const Device *device,DEV_PARTITION *partition,char *resp);
bool DB_UPDATE_PARTITION_ARM(const Device *device,const int id, const int way,char *resp);
bool DB_UPDATE_PARTITION_DISARM(const Device *device,const int id,char *resp);
bool DB_UPDATE_PARTITION_ALL_DISARM(const Device *device,char *resp);
bool DB_INSERT_ARM_STATUS(const Device *device,string& status);
bool DB_INSERT_ALL_PARTITION_STATUS(const Device *device,DEV_PARTITION_STATUS *partition);
bool DB_INSERT_PARTITION_STATUS(const Device *device,DEV_PARTITION_STATUS *partition);
// check if parttions of device is registred
//verfie service telepolice for partition 16
bool verifieServiceTelepolice(const LONG lLoginID);
#endif // !PARTITION_H