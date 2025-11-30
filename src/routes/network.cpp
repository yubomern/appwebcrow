#include "../include/routes/network.h"
#include "../include/routes/device.h"
/*************/
int GET_NETWORK_INETERFACES(const string serial,const user_session *login,DEV_NETWORK *net){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_NETWORK_PARAM(dev.get(),net)) return 2;
    //error
    return -1;
}
int UPDATE_NETWORK_INETERFACE(const string serial,const user_session *login,DEV_NETWORK *net,char* resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_NETWORK_PARAM(dev.get(),net,resp)) return 2;
    //error
    return -1;
}
int UPDATE_HIK_CONNECT(const string serial,const user_session *login,DEV_HIK_CONNECT *hik,char* resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_HIK(dev.get(),hik,resp)) return 2;
    //error
    return -1;
}
/*************************/
int GET_HIK_PARAM(const string serial,const user_session *login,DEV_HIK_CONNECT *hik){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_HIK(dev.get(),hik)) return 2;
    //error
    return -1;
}
/*****************/
int GET_ARC_PARAM(const string serial,const user_session *login,DEV_ARC *arc, DEV_EHOME *ehome){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ARCs(dev.get(),arc,ehome)) return 2;
    //error
    return -1;
}
int UPDATE_ARC_PARAM(const string serial,const user_session *login,DEV_ARC *arc, DEV_EHOME *ehome,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_ARCs(dev.get(),arc,ehome,resp)) return 2;
    //error
    return -1;
}
/*****************/
int GET_FTP_PARAM(const string serial,const user_session *login, DEV_FTP *ftp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_FTP(dev.get(),ftp)) return 2;
    //error
    return -1;
}
int UPDATE_FTP_PARAM(const string serial,const user_session *login,DEV_FTP *ftp,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_FTP(dev.get(),ftp,resp)) return 2;
    //error
    return -1;
}
int FTP_TEST(const string serial,const user_session *login,DEV_FTP *ftp,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(setFTPTest(dev->LoginID,ftp,resp)) return 2;
    //error
    return -1;
}
/*****************************/
//ftp
int GET_SIP_PARAM(const string serial,const user_session *login, DEV_SIP *sip){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_SIP(dev.get(),sip)) return 2;
    //error
    return -1;
}
int UPDATE_SIP_PARAM(const string serial,const user_session *login, DEV_SIP *sip,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_SIP(dev.get(),sip,resp)) return 2;
    //error
    return -1;
}