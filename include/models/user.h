/*      User Management
You can add, set, and delete users of the security control panel. When setting the users, you can
assign the permissions of message notification, bypass, bypass recovery, and so on, to the users.*/
#ifndef USER_H
#define USER_H
#include "cms.h"
using namespace std;
#define USER_NAME_LEN   32
#define USER_PASSWORD_LEN   16
typedef struct tag_DEV_USER_PERM
{
    //DEV_USER *user=nullptr;
    int userID;
    char subUserType[USER_NAME_LEN]="";
    char userType[USER_NAME_LEN]="";
    int logsView=-1;
    int parameterCfg=-1;
    int restartShutdown=-1;
    int upgrade=-1;
    int remoteArm=-1;
    int localArm=-1;
    int remoteDisarm=-1;
    int localDisarm=-1;
    int clearAlarm=-1;
    int zoneBypass=-1;
    int zoneBypassRecover=-1;
    int remoteAutomatisation=-1;
    int localAutomatisation=-1;
    int subSysManagement=-1;
    int ptz=-1;
    int local=0;
    int remote=0;
    vector<int> supportLinkageSubSystemList;
    vector<int> subSystem;
    vector<int> local_supportLinkageSubSystemList;
    vector<int> local_subSystem;
    vector<string> userOfModifyKeypadPasswordList;
    vector<string> userOfModifyUserPermissionList;

}DEV_USER_PERM;
typedef struct tag_DEV_USER
{
    int userID=-1;
    //char DeviceID[MAX_DEVICE_ID_LEN]="";
    int userNo=-1;
    char userName[USER_NAME_LEN]="";
    char userLevel[USER_NAME_LEN]="";
    
    int singleKeypadEnable=-1;
    int invalidkeypadPassword=-1;
    int invalidDuressPassword=-1;
    int userOperateType=-1;
    char password[USER_PASSWORD_LEN]="";
    char duressPassword[USER_PASSWORD_LEN]="";
    char keypadPassword[USER_PASSWORD_LEN]="";
    int enabled=-1;
    vector<int> tag;
    vector<string> tag_name;
    vector<int> keyfob;
    vector<string> keyfob_name;
    DEV_USER_PERM *perm=nullptr;
    tag_DEV_USER *next_user=nullptr;

}DEV_USER;

//Get User Management Capability
bool getUserMangCap(const LONG lLoginID);
// Get Multiple Users' Parameter 
int getAllUserParam(const LONG lLoginID,DEV_USER *user_list);
// Get a user parameter 
int getUserParam(const LONG lLoginID,DEV_USER *user);
//Set A User's Parameters
int setUserParam(const LONG lLoginID,DEV_USER *user,char *resp);
// Add  User
int addUser(const LONG lLoginID,DEV_USER *user,char *resp);
//Delete A User
int deleteUser(const LONG lLoginID,const int  userID,char *resp);
//Get Capability of Getting User Names of Users that Can Remotely Configure Devices
void getRemoteUserCap(const LONG lLoginID);
//Get User Names of Users that Can Remotely Configure Devices
void getRemoteUsers(const LONG lLoginID);
// Get the configuration capability of a specific user
void getUserCfgCap(const LONG lLoginID);
//Get configuration capability of all users' permissions
bool getUserPermissionCfgCap(const LONG lLoginID);
//Get permissions of all users
void getAllUserPerm(const LONG lLoginID);
//Get permission of one user
int getUserPerm(const LONG lLoginID,DEV_USER_PERM *userPerm);
//Assign permission to all users
void setAllUserPerm(const LONG lLoginID);
//Assign permission to one user
int setUserPerm(const LONG lLoginID,DEV_USER_PERM *perm,char *resp);
/*      Lock and Unlock User*/
//To be done
/*DB*/
bool DB_INSERT_ALL_USERS(const Device *device, DEV_USER *users);
bool DB_INSERT_USER(const Device *device, DEV_USER *users);
bool DB_UPDATE_USER(const Device *device, DEV_USER *users,char *resp);
bool DB_DELETE_USER(const Device *device, const int userID,char *resp);
bool DB_ADD_USER(const Device *device, DEV_USER *user,char *resp);
bool DB_UPDATE_USER_PERM(const Device *device, DEV_USER_PERM *perm,char *resp);
#endif // !USER_H
/*http://192.168.50.87:8899/ISAPI/Security/users/123?security=1&iv=c8d95e36a88b298e9b8997a9779d306a
<?xml version: "1.0" encoding="utf-8"?><User xmlns="http://www.isapi.org/ver20/XMLSchema" version="2.0">
<id>123</id><userName>48987f1e011d52be1a81ef173a0f1b29</userName>
<userOperateType>2</userOperateType><singleKeypadEnable>false</singleKeypadEnable><keypadPassword>2644e501533b92f35073be1e60bb8375</keypadPassword></User>*/



/* http://192.168.50.87:8899/ISAPI/Security/users?security=1&iv=0bfc05bc87453eaec1c9bf0c740e6606
security: 1
iv: 0bfc05bc87453eaec1c9bf0c740e6606
<?xml version: "1.0" encoding="utf-8"?><UserList xmlns="http://www.isapi.org/ver20/XMLSchema" version="2.0"><User><id>123</id><userName>1e1f49eae56ebed63a862605ee31bb00</userName><enabled>true</enabled></User></UserList>*/
