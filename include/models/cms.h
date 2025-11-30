/* //............................................//
           Centrale Management Service (CMS) 
// ..............................................// */ 
#ifndef CMS_H
#define CMS_H
#include <stdio.h> 
#include <iostream> 
#include <unistd.h>
#include <cstdlib>
#include <cstring>
#include <csignal>
#include<vector>
#include<map>
#include <bits/stdc++.h>
#include <ctime>
#include<string>
#include <memory> //////// for unique_ptr
#include<mysql/mysql.h>
#include <locale>
#include <codecvt>
#include <future>
#include <fcntl.h>
#include <sys/stat.h>
#include <limits.h>
#include <errno.h>
#include<ctype.h>
#include <signal.h>
#include <cstdlib>
#include <vector>
#include <cstring>
#include <string>
#include <fstream>
#include <unistd.h>
#include<thread>
#include <future>
#include <iconv.h>
#include <sstream>
#include <libxml/xmlreader.h>
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <random>
#include <ctime>
#include <codecvt>
//#include<rapidxml.hpp>
//#include<rapidxml_print.hpp>
#include "rapidxml_ext.h"
#include <jsoncpp/json/json.h>
/**/
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
/***/

////

using namespace rapidxml;
#include "HCISUPPublic.h"
#include "HCISUPCMS.h"
#include "HCISUPAlarm.h"
#include "HCISUPSS.h"
#include "handlers/session.h"
using namespace std;
#define USER_NAME_LEN   32
#define USER_PASSWORD_LEN   16
#define HOSTNAME1 "tcp://127.0.0.1:3306" //alarm server // version2 table == ENTREE localhost
// #define HOSTNAME "tcp://web.alip.ovh:3306" //main server // version 2 table != ENTREE ovh
#define HOSTNAME "tcp://162.55.135.142:3306"
#define USER "useraxpro"
#define PASSWD "#user5axpro#!!" 
#define DB "EAGLE_Master"
#define DB1 "IPCamera_"
#define DB2 "EAGLE_SuperVision"
#define succ "ok" //apk cmd response
#define failed "Failed" //apk cmd response
#define NoArg "NoArg" //apk cmd response
#define InvalidArg "InvalidArg" //apk cmd response
#define id_error "wrong id"
#define resp_length 128
#define code_admin "001" //used for admin user

#define __FILENAME__ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)
#define LOGMSG "This is file: "+ string(__FILENAME__)+" ,function: "+ string(__func__)
// structure device info

typedef struct tag_DEV_ADD_REG_INFO
{   
    char devName[MAX_DEVNAME_LEN_EX];           // Name of the device
    char FullSerialNum[MAX_SERIALNO_LEN];       // Full serial number of the device
    char SerialNum[NET_EHOME_SERIAL_LEN] = "";  // Shortened serial number
    DWORD Type;                                // Type of the device
    int NetworkType;                           // Network type for the device
    char SoftVer[MAX_VERSION_LEN];              // Software version of the device
    char HardVer[MAX_VERSION_LEN];              // Hardware version of the device
    char encodingVer[MAX_VERSION_LEN];          // Encoding version
    char SIMCardSN[MAX_SERIALNO_LEN];           // SIM card serial number
    char SIMCardPhoneNum[MAX_PHOMENUM_LEN];     // SIM card phone number
    int maxDigitChannelNumbr;                   // Maximum number of digital channels
    int totalAlarmIn;                           // Total number of input alarms
    int totalAlarmOut;                          // Total number of output alarms
    int AudioFormat;                            // Audio format of the device
    int two_wayAdudioChan;                      // Two-way audio channel
    struct tag_DEV_ADD_REG_INFO *next = nullptr; // Pointer to the next device registration info
} DEV_ADD_REG_INFO;

typedef struct tag_DEV_INIT_REG_INFO
{   
    LONG LoginID;                              // Login ID allocated by SDK
    char DeviceID[MAX_DEVICE_ID_LEN];          // Unique device ID
    char Name[MAX_DEVNAME_LEN_EX];             // Name of the device
    char protocolVer[6];                       // Protocol version
    char PublicIP[128];                        // Public IP address of the device
    char SerialNum[NET_EHOME_SERIAL_LEN];      // Serial number of the device
    char ID_DB_EQUIPEMENT[MAX_DEVICE_ID_LEN];  // Equipment table primary key ID
    string id_client = "";                     // Client ID
} DEV_INIT_REG_INFO;

typedef struct tag_Device
{   
    LONG LoginID = -1;                         // Login ID allocated by SDK
    char SerialNum[NET_EHOME_SERIAL_LEN];      // Serial number of the device
    char ID_DB_EQUIPEMENT[MAX_DEVICE_ID_LEN];  // Primary key of the equipment table
    string id_client = "";                     // Client ID
    struct tag_Device *next = nullptr;         // Pointer to the next device
} Device;

// Device security capabilities
typedef struct tag_DEV_SECURITY_CAP
{
    int secureVer;                             // Security version
    string salt;                               // Salt used for security
    bool bIrreversible;                        // Whether the encryption is irreversible
    int keyIterateNum;                         // Number of key iterations
} DEV_SECURITY_CAP;

typedef struct tag_ResponseStatus
{
    int statusCode = 0;                        // Status code of the response
    string statusString = "";                  // Status message
    string subStatusCode = "";                 // Substatus code, if applicable
    int errorCode = 0;                         // Error code, if any
    string errorMsg = "";                      // Error message, if any
} ResponseStatus;

// change init CMS SDK config
bool CMS_INIT_CFG();
// change local CMS SDK config
bool CMS_LOCAL_CFG();
// Device register CALLBACK
BOOL CALLBACK DEVICE_REGISTER(LONG lUserID, DWORD dwDataType, void *pOutBuffer,
DWORD dwOutLen, void *pInBuffer, DWORD dwInLen, void *pUser);
/****DB****************/
/// Device is in Registerd in theDatabase

bool DEVICE_IS_REGISTRED(DEV_INIT_REG_INFO *dev,char* pass);
// Add registration init info to DB
bool INSERT_REG_INIT_INFO( DEV_INIT_REG_INFO *device);
// add Device additional reg info
bool INSERT_REG_ADD_INFO(const Device *device,DEV_ADD_REG_INFO *info);
// Update Device Status and date  in the DB
bool UPDATE_DEV_OFF(const LONG lLoginID);
//update device @ in the DB
bool UPDATE_DEV_ADDRESS(const Device *dev,const char* addr);
//DB serach device
//bool DB_SEARCH_DEVICE(const Device *device,char* ID_Device);
/**********************/
/*****Anage Connected devices**************/
// get number of connected devices in the server
int getConnectedDevice(Device *head);
// delete device after deconnecting
void deleteConnectedDevice(Device **head, int id);
/// add device to list of connected devices
void addConnecteDevice(Device *head, Device *device);
// get list of newly connected devices
Device* getKLastAddDev(Device *head,int k,int s);
// check if device is exist
bool isConnected(const Device *head,LONG LloginID);
//get device struct from login sdk
Device* getDevice(Device *head,LONG lLoginID);
//search device
Device* searchDevice(Device *head,const char* serial);
//print
void printConnectedDevice(Device *head);
/****************************************/
/***ISUP methodes**************/
/// get Device additional reg info
bool getDevAddInfo(const LONG lUserID,DEV_ADD_REG_INFO *devAddInfo);
bool printDevInitInfo(DEV_INIT_REG_INFO *devInfo);
void devCtrlCommand(LONG lUserID);
void devBinaryCfg(LONG lUserID);
void getUserConfig(LONG ID);
string getDevName(LONG lLoginID);
//void addUser(LONG ID);
//void updateUser(LONG lUserID);
//void updateUserPerm(LONG lUserID);
// SecurityCap capability message
DEV_SECURITY_CAP* getSecurityCap(LONG lUserID);
void getSysConfig(LONG lUserID);
/*********************************/
/*****ISAPI methodes***********************/
// send ISAPI get methode for Capilities check
bool NET_CMS_ISAPI_GET_CAP(LONG lUserID, char url[], string inPath);
char* NET_CMS_ISAPI_GET_CAP_BUFF(LONG lUserID, char url[], string inPath);
// send ISAPI get methode and save into buffer
int NET_CMS_ISAPI_GET_BUFF(LONG lUserID, char url[], string inPath,int multi,char **buffer);
// send ISAPI put
int NET_CMS_ISAPI_PUT(LONG lUserID, char url[], char inBuffer[], string outPath,char **outBuffer);
int NET_CMS_ISAPI_PUT(LONG lUserID, char url[], const string input, const string outPath,char **outBuffer);
int NET_CMS_ISAPI_PUT(LONG lUserID, char url[], const string input, const string outPath,int multi,char **outBuffer);
/****************************/
/************Commun functions****************** */
///max size to allocate memory get max number fro device cap
int getMaxOf(const LONG lLoginID,const string param);
//get list of device models
vector<string> getDeviceModels(const LONG lLoginID, string type);
/// convert json list to string
void listToString(int *arr,string *str);
void listToString(char **arr,string *str);
void vectorToString(vector<string> vect,string *str);
void structToString(struct holiday *node,string *str);
void vectorToString(vector<int> vect,string *str);
std::vector<std::string> split( std::string const& original, char separator );
////init process for device newly connected to server
void newDevice();
void initProcessDevice(const Device *device);
std::string mac2String(BYTE *ar);
bool isInt(const char *arr);
string replace(string str,string substr,int pos);
/****************************/
//json xml response
int getJsonResponse(const char *input,char *output);
int getJsonResponse(const char *input,ResponseStatus &output);
int getXmlResponse(char *input,char *output);
int getXmlResponse(char *input,ResponseStatus &output);
int readFromSftp();
std::string timestamp();
bool intToBool(int i);
int stringToInt(const string str);
std::string ConvertToUTF8(const char* input, size_t length);
















 

#endif // !CMS_H
