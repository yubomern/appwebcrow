#include "../include/routes/module.h"
#include "../include/routes/device.h"
/**Device Modules*/
//siren
int GET_SIREN_PARAM(const string serial,const user_session *login,DEV_SIREN *siren){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_SIREN(dev.get(),siren)) return 2;
    //error
    return -1;
}
int GET_SIREN_STATUS(const string serial,const user_session *login,DEV_SIREN_STATUS *siren){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_SIREN_STATUS(dev.get(),siren)) return 2;
    //error
    return -1;
}
int UPDATE_SIREN_PARAM(const string serial,const user_session *login,DEV_SIREN *siren,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_SIREN(dev.get(),siren,resp)) return 2;
    //error
    return -1;
}
int UPDATE_SIREN_TEST(const string serial,const user_session *login,const int id,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(setSirenTest(dev->LoginID,id,resp)) return 2;
    //error
    return -1;
}
int ADD_SIREN(const string serial,const user_session *login,DEV_SIREN *siren,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(addSiren(dev->LoginID,siren,resp)) return 2;
    //error
    return -1;
}
int DELETE_SIREN(const string serial,const user_session *login,const int id,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_DELETE_SIREN(dev.get(),id,resp)) return 2;
    //error
    return -1;
}
int GET_IPC_PARAM(const string serial,const user_session *login,DEV_IPC *ipc){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_IPC(dev.get(),ipc)) return 2;
    //error
    return -1;
}
int UPDATE_IPC_PARAM(const string serial,const user_session *login,DEV_IPC *ipc,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_IPC(dev.get(),ipc,resp)) return 2;
    //error
    return -1;
}
int ADD_IPC(const string serial,const user_session *login,DEV_IPC *ipc,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(addIPC(dev->LoginID,ipc,resp)) return 2;
    //error
    return -1;
}
int GET_IPC_STREAM(const string serial,const user_session *login,DEV_IPC_STREAM *stream){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_IPC_STREAM(dev.get(),stream)) return 2;
    //error
    return -1;
}
int DELETE_IPC(const string serial,const user_session *login,const int id,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_DELETE_IPC(dev.get(),id,resp)) return 2;
    //error
    return -1;
}
int UPDATE_IPC_STREAM(const string serial,const user_session *login,DEV_IPC_STREAM *stream,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_IPC_STREAM(dev.get(),stream,resp)) return 2;
    //error
    return -1;
}
//card
int GET_CARD_PARAM(const string serial,const user_session *login,DEV_CARD *card){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_CARD(dev.get(),card)) return 2;
    //error
    return -1;
}
int UPDATE_CARD_PARAM(const string serial,const user_session *login,DEV_CARD *card,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_CARD(dev.get(),card,resp)) return 2;
    //error
    return -1;
}
int ADD_CARD(const string serial,const user_session *login,DEV_CARD *card,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_ADD_CARD(dev.get(),card,resp)) return 2;
    //error
    return -1;

}
//Keypad
int GET_KEYPAD_PARAM(const string serial,const user_session *login,DEV_KEYPAD *keypad){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_KEYPAD(dev.get(),keypad)) return 2;
    //error
    return -1;
}
int GET_KEYPAD_STATUS(const string serial,const user_session *login,DEV_KEYPAD_STATUS *keypad){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_KEYPAD_STATUS(dev.get(),keypad)) return 2;
    //error
    return -1;
}
int UPDATE_KEYPAD_PARAM(const string serial,const user_session *login,DEV_KEYPAD *keypad,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_KEYPAD(dev.get(),keypad,resp)) return 2;
    //error
    return -1;
}
int ADD_KEYPAD(const string serial,const user_session *login,DEV_KEYPAD *keypad,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_ADD_KEYPAD(dev.get(),keypad,resp)) return 2;
    //error
    return -1;

}
//keyfob
int GET_KEYFOB_PARAM(const string serial,const user_session *login,DEV_KEYFOB *keyfob){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_INSERT_ALL_KEYFOB(dev.get(),keyfob)) return 2;
    //error
    return -1;
}
int UPDATE_KEYFOB_PARAM(const string serial,const user_session *login,DEV_KEYFOB *keyfob,char *resp){
    std::unique_ptr<Device> dev(new Device());
    //not exist
    if(!GET_LOGIN(serial,login,dev.get())) return 0;
    //offline
    if(dev->LoginID==-1) return 1;
    //ok
    if(DB_UPDATE_KEYFOB(dev.get(),keyfob,resp)) return 2;
    //error
    return -1;
}