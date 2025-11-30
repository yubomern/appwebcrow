#include "../include/routes/zone.h"
#include "../include/routes/device.h"
/**Zones********/
int GET_ZONES_PARAM(const string serial,const user_session *login,DEV_ZONE *zone){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_ZONES_PARAM(dev.get(),zone)) return 2;
    //error
    return -1;
}
int GET_ZONE_PARAM(const string serial,const user_session *login,DEV_ZONE *zone){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ZONE_PARAM(dev.get(),zone)) return 2;
    //error
    return -1;
}
int GET_ZONES_STATUS(const string serial,const user_session *login,DEV_ZONE_STATUS *status){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_ZONES_STATUS(dev.get(),status)) return 2;
    //error
    return -1;
}
int GET_ZONE_STATUS(const string serial,const user_session *login,DEV_ZONE_STATUS *status){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ZONE_STATUS(dev.get(),status)) return 2;
    //error
    return -1;
}
int UPDATE_ZONE_PARAM(const string serial,const user_session *login,DEV_ZONE *zone,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_ZONE_PARAM(dev.get(),zone,resp)) return 2;
    //error
    return -1;
}
int GET_DETECTOR_PARAM(const string serial,const user_session *login,DEV_DETECTOR *det){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_DETECTOR_PARAM(dev.get(),det)) return 2;
    //error
    return -1;
}
int UPDATE_DETECTOR_PARAM(const string serial,const user_session *login,DEV_DETECTOR *det,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_DETECTOR_PARAM(dev.get(),det,resp)) return 2;
    //error
    return -1;
}
int ADD_ZONE(const string serial,const user_session *login,DEV_ZONE *zone,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(addZone(dev->LoginID,zone,resp)){
        if(DB_INSERT_ZONE_PARAM(dev.get(),zone))
        return 2;
    } 
    //error
    return -1;
}
int ZONE_BYPASS(const string serial,const user_session *login,const int zoneID,const int cmd,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_ZONE_BYPASS(dev.get(),zoneID,cmd,resp)) return 2;
    //error
    return -1;
}