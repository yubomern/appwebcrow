#ifndef NETWORK_ROUTE_H
#define NETWORK_ROUTE_H
using namespace std;
#include "../models/cms.h"
#include "../models/network.h"
///Netwok settings
int GET_NETWORK_INETERFACES(const string serial,const user_session *login,DEV_NETWORK *net);
int UPDATE_NETWORK_INETERFACE(const string serial,const user_session *login,DEV_NETWORK *net,char* resp);
///hik seetings
int GET_HIK_PARAM(const string serial,const user_session *login,DEV_HIK_CONNECT *hik);
//set hik param
int UPDATE_HIK_CONNECT(const string serial,const user_session *login,DEV_HIK_CONNECT *hik,char* resp);
//arc
int GET_ARC_PARAM(const string serial,const user_session *login,DEV_ARC *arc, DEV_EHOME *ehome);
int UPDATE_ARC_PARAM(const string serial,const user_session *login,DEV_ARC *arc, DEV_EHOME *ehome,char *resp);
//ftp
int GET_FTP_PARAM(const string serial,const user_session *login, DEV_FTP *ftp);
int UPDATE_FTP_PARAM(const string serial,const user_session *login, DEV_FTP *ftp,char *resp);
int FTP_TEST(const string serial,const user_session *login,DEV_FTP *ftp,char *resp);
//ftp
int GET_SIP_PARAM(const string serial,const user_session *login, DEV_SIP *sip);
int UPDATE_SIP_PARAM(const string serial,const user_session *login, DEV_SIP *sip,char *resp);
/*****************/
#endif // !NETWORK_H
