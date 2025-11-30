#ifndef USER_ROUTE_H
#define USER_ROUTE_H
using namespace std;
#include "../models/cms.h"
#include "../models/user.h"
/***USERs****/
int GET_USERS_PARAM(const string serial,const user_session *login,DEV_USER *user);
int GET_USER_PARAM(const string serial,const user_session *login,DEV_USER *user);
int UPDATE_USER_PARAM(const string serial,const user_session *login,DEV_USER *user,char *resp);
int UPDATE_USER_PERM(const string serial,const user_session *login,DEV_USER_PERM *perm,char *resp);
int DELETE_USER(const string serial,const user_session *login,const int userID,char *resp);
int ADD_USER(const string serial,const user_session *login,DEV_USER *user,char *resp);
#endif // !USER_H
