#include "../include/routes/system.h"
#include "../include/routes/device.h"
/*****************/
int GET_DEV_STATUS(const string serial,const user_session *login,DEV_STATUS *status){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_DEV_STATUS(dev.get(),status)) return 2;
    //error
    return -1;
    
}
int GET_SYS_PARAM(const string serial,const user_session *login,DEV_SYS_PARAM *param){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_SYS_PARAM(dev.get(),param)) return 2;
    //error
    return -1;
}
int UPDATE_SYS_PARAM(const string serial,const user_session *login,DEV_SYS_PARAM *param,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_SYS_PARAM(dev.get(),param,resp)) return 2;
    //error
    return -1;
}
int GET_SYS_FAULTS_PARAM(const string serial,const user_session *login,DEV_FAULTS_PARAM *param){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_DEV_FAULTS_PARAM(dev.get(),param)) return 2;
    //error
    return -1;
}
int UPDATE_SYS_FAULTS_PARAM(const string serial,const user_session *login,DEV_FAULTS_PARAM *param,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_DEV_FAULTS_PARAM(dev.get(),param,resp)) return 2;
    //error
    return -1;
}
int GET_SYS_ADVANCE_PARAM(const string serial,const user_session *login,DEV_ADVANCE_CFG *param){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_DEV_ADVANCE_CFG_PARAM(dev.get(),param)) return 2;
    //error
    return -1;
}
int UPDATE_SYS_ADVANCE_PARAM(const string serial,const user_session *login,DEV_ADVANCE_CFG *param,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_DEV_ADVANCE_CFG_PARAM(dev.get(),param,resp)) return 2;
    //error
    return -1;
}
int GET_SYS_REG_MODE(const string serial,const user_session *login,string& mode){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_DEV_REG_MODE_PARAM(dev.get(),mode)) return 2;
    //error
    return -1;
}
int UPDATE_SYS_REG_MODE(const string serial,const user_session *login,const string mode,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_DEV_REG_MODE_PARAM(dev.get(),mode,resp)) return 2;
    //error
    return -1;
}
int REMOTE_CTRL_CMD(const string serial,const user_session *login,const int cmd,char *resp){
    std::unique_ptr<Device> dev(new Device());
    bool test=false;
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    switch (cmd)
    {
    case 1:{
        if(shutdownDevice(dev->LoginID,resp)) test=true;
        break;
    }
    case 2:{
        if(rebootDevice(dev->LoginID,resp)) test=true;
        break;
    }
    case 3:{
        if(resetDevice(dev->LoginID,resp))test=true;
        break;
    }
    default:{
        break;
    }
    }
    if(test==true){
        if (UPDATE_DEV_OFF(dev->LoginID)){
            printf("Device %d is offline \n",dev.get()->LoginID);
            return 2;
            }
        else{
            printf("Device error is offline\n");
            return -1;
        } 
    }    
return -1;
}
int GET_SYS_LOGS(const string serial,const user_session *login,DEV_LOG *logs){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_LOGS(dev.get(),logs)) return 2;
    //error
    return -1;
}
int GET_SYS_TIME(const string serial,const user_session *login,DEV_TIME *time){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_TIME_PARAM(dev.get(),time)) return 2;
    //error
    return -1;
}
int UPDATE_SYS_TIME(const string serial,const user_session *login,DEV_TIME *time,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_TIME_PARAM(dev.get(),time,resp)) return 2;
    //error
    return -1;
}