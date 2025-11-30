#ifndef DEVICE_H
#define DEVICE_H
using namespace std;
#include "../models/cms.h"
typedef struct all_device{
    string name="";
    string serial="";
    string ip="";
    string id="";
    string pass="";
    string ver="";
    string status="";
    string up="";
    string down="";
    string id_client="";
    string arming="";
    string reg="";
    string ftp="";
    string sip="";
    int zone_count=-1;
    string add="";
    struct all_device *next=nullptr;
}ALL_DEVICE;
typedef struct device_dashboard{
    map<string,string> connected;
    map<string,string> disconnected;
    vector<string> stock;
    map<string,string> linked;

}Device_DASHBOARD;
/**Dashboard*/
int GET_DASHBOARD_INFO(Device_DASHBOARD *dash);
///get all device
bool GET_LOGIN(string serial,const user_session *login,Device *device);
int GET_ALL_DEVICE(ALL_DEVICE *all_device,const string code);
int ADD_DEVICE(ALL_DEVICE *device,const string code);
int UPDATE_DEVICE(ALL_DEVICE *device,const user_session *login);
int UPDATE_DEVICE_NAME(ALL_DEVICE *device,const user_session *login,char *resp);
bool DELETE_DEVICE(string serial,const user_session *login);
bool DELETE_DEVICES(vector<string> serial,const user_session *login);
////online device
bool GET_BASIC_INFO(DEV_ADD_REG_INFO *info,const user_session *login);
/****Addons****/
string getClient(const string serial);
int customerIsExist(const string code_client);
#endif // !DEVICE_H
