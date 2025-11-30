#include "../include/routes/user.h"
#include "../include/routes/device.h"
/***USERs****/
int GET_USERS_PARAM(const string serial,const user_session *login,DEV_USER *user){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_USERS(dev.get(),user)) return 2;
    //error
    return -1;
}
int GET_USER_PARAM(const string serial,const user_session *login,DEV_USER *user){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_USER(dev.get(),user)) return 2;
    //error
    return -1;
}
int UPDATE_USER_PARAM(const string serial,const user_session *login,DEV_USER *user,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_USER(dev.get(),user,resp)) return 2;
    //error
    return -1;
}
int DELETE_USER(const string serial,const user_session *login,const int userID,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_DELETE_USER(dev.get(),userID,resp)) return 2;
    //error
    return -1;
}
int UPDATE_USER_PERM(const string serial,const user_session *login,DEV_USER_PERM *perm,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_USER_PERM(dev.get(),perm,resp)) return 2;
    //error
    return -1;
}
int ADD_USER(const string serial,const user_session *login,DEV_USER *user,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_ADD_USER(dev.get(),user,resp)) return 2;
    //error
    return -1;
}