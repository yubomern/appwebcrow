#ifndef PARTITION_ROUTE_H
#define PARTITION_ROUTE_H
using namespace std;
#include "../models/cms.h"
#include "../models/partition.h"
/***Partitions****/
int GET_PARTITIONS_STATUS(const string serial,const user_session *login,DEV_PARTITION_STATUS *status);
int GET_PARTITION_STATUS(const string serial,const user_session *login,DEV_PARTITION_STATUS *status);
int GET_PARTITIONS_PARAM(const string serial,const user_session *login,DEV_PARTITION *partition);
int GET_PARTITION_PARAM(const string serial,const user_session *login,DEV_PARTITION *partition);
int UPDATE_PARTITION_PARAM(const string serial,const user_session *login,DEV_PARTITION *partition,char *resp);
int CMD_PARTITION(const string serial,const user_session *login,DEV_PARTITION_STATUS *partition,char *resp);
int CMD_PARTITION1(const string serial,const user_session *login,DEV_PARTITION_STATUS *partition,char *resp);
int CLEAR_PARTITIONS_ALARMS(const string serial,const user_session *login,DEV_PARTITION_STATUS *partition,char *resp);
string &HOST_STATUS(const string serial,const user_session *login,string &str);
string &PARTITION_SEARCH(const string serial,const user_session *login,string &str);
#endif // !PARTITION_H
