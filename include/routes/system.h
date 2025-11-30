#ifndef SYSTEM_ROUTE_H
#define SYSTEM_ROUTE_H
using namespace std;
#include "../models/cms.h"
#include "../models/system.h"
//axpo status
int GET_DEV_STATUS(const string serial,const user_session *login,DEV_STATUS *status);
/********/
//sys param
int GET_SYS_PARAM(const string serial,const user_session *login,DEV_SYS_PARAM *param);
int UPDATE_SYS_PARAM(const string serial,const user_session *login,DEV_SYS_PARAM *param,char *resp);
int GET_SYS_FAULTS_PARAM(const string serial,const user_session *login,DEV_FAULTS_PARAM *param);
int UPDATE_SYS_FAULTS_PARAM(const string serial,const user_session *login,DEV_FAULTS_PARAM *param,char *resp);
int GET_SYS_ADVANCE_PARAM(const string serial,const user_session *login,DEV_ADVANCE_CFG *param);
int UPDATE_SYS_ADVANCE_PARAM(const string serial,const user_session *login,DEV_ADVANCE_CFG *param,char *resp);
int GET_SYS_REG_MODE(const string serial,const user_session *login,string& mode);
int UPDATE_SYS_REG_MODE(const string serial,const user_session *login,const string mode,char *resp);
//Remote ctrl commands:reste:reboot:shutdwon
int REMOTE_CTRL_CMD(const string serial,const user_session *login,const int cmd,char *resp);
int GET_SYS_LOGS(const string serial,const user_session *login,DEV_LOG *logs);
int GET_SYS_TIME(const string serial,const user_session *login,DEV_TIME *time);
int UPDATE_SYS_TIME(const string serial,const user_session *login,DEV_TIME *time,char *resp);
#endif // !SYSTEM_H
