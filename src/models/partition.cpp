#include <stdio.h> 
#include <iostream> 
#include <unistd.h>
#include <cstdlib>
#include <cstring>
#include<vector>
#include <ctime>
#include<string>
#include <memory> //////// for unique_ptr
#include<mysql/mysql.h>
#include <locale>
#include <codecvt>
#include <iconv.h>
#include <sstream>
#include <libxml/xmlreader.h>
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <fstream>
#include<rapidxml.hpp>
#include <jsoncpp/json/json.h>
#include "../include/models/partition.h"
#include "../include/models/cms.h"
#include "../include/models/system.h"
/**/
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
/***/
using namespace rapidxml;
bool getPartitionCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/subSys/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_SubSysCap.txt")) return true;
    return false;
}
// Get partition time configuration capability
bool getPartitionTimeCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/subSysTime/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_SubSysCap.txt")) return true;
    return false;
}
int getAllPartitionParam(const LONG lLoginID, DEV_PARTITION* partition){
    int test=0;
    if(getPartitionCap(lLoginID)&& getPartitionTimeCap(lLoginID)){
        int maxPartition=getMaxOf(lLoginID,"partitionNum");
        char *msg=nullptr;
        char *msg1=nullptr;
        string str,str1;
        str="GET /ISAPI/SecurityCP/Configuration/subSys?format=json";
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str.c_str(),"./json/JSON_List_SubSys.txt",maxPartition,&msg);
        str1="GET /ISAPI/SecurityCP/Configuration/subSysTime?format=json";
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str1.c_str(),"./json/JSON_List_SubSysTime.txt",maxPartition,&msg1);
        Json::Reader parser,parser1;
        Json::Value root,root1;
        bool bIsParsed=false;
        bool bIsParsed1=false;
        if(msg && msg1){
            bIsParsed=parser.parse(msg,root);
            bIsParsed1=parser1.parse(msg1,root1);
            //printf("message\n%s\n",msg1);
            if(bIsParsed && bIsParsed1){
                if(root.isMember("List") && root1.isMember("List")){
                    const Json::Value values=root["List"];
                    const Json::Value values1=root1["List"];
                    int i=0;
                    DEV_PARTITION *current,*previous;
                    current=partition;
                    previous=partition;
                    int part_no=values.size();
                    if(part_no==0) return 0;
                    //printf("size %d\n",values.size());
                    while(i<part_no){
                        if(!current){
                            DEV_PARTITION *newPartition = new DEV_PARTITION();
                            current=newPartition;
                            previous->next=current;
                            previous=current;
                        }
                        if(values[i].isMember("SubSys") && values1[i].isMember("SubSysTime") &&
                        values[i]["SubSys"]["id"].asInt()==values1[i]["SubSysTime"]["id"].asInt()){
                            current->id=values[i]["SubSys"]["id"].asInt();
                            current->enabled=values[i]["SubSys"]["enabled"].asInt();
                            if(values[i]["SubSys"].isMember("name"))
                                strcpy(current->name,values[i]["SubSys"]["name"].asCString());
                            int size=values[i]["SubSys"]["linkageZones"].size();
                            if(size){
                                //printf("size %d\n",size);
                                int j;
                                for(j=0;j<size;j++)
                                    current->linkageZones.push_back(values[i]["SubSys"]["linkageZones"][j].asInt());
                                
                            }
                            ////timer
                            current->autoArmingEnable=values1[i]["SubSysTime"]["autoArmingEnable"].asInt();
                            if(values1[i]["SubSysTime"].isMember("autoArming"))
                            strcpy(current->autoArming,values1[i]["SubSysTime"]["autoArming"].asCString());
                            ///
                            current->autoDisarmingEnable=values1[i]["SubSysTime"]["autoDisarmingEnable"].asInt();
                            if(values1[i]["SubSysTime"].isMember("autoDisarming"))
                            strcpy(current->autoDisarming,values1[i]["SubSysTime"]["autoDisarming"].asCString());
                            ///
                            current->lateWarningEnable=values1[i]["SubSysTime"]["lateWarningEnable"].asInt();
                            if(values1[i]["SubSysTime"].isMember("lateWarning"))
                            strcpy(current->lateWarning,values1[i]["SubSysTime"]["lateWarning"].asCString());
                            //
                            current->weekendsExceptEnable=values1[i]["SubSysTime"]["weekendsExceptEnable"].asInt();
                            if(values1[i]["SubSysTime"].isMember("WeekCfg")){
                                int j=0;
                                while(j<values1[i]["SubSysTime"]["WeekCfg"].size()){
                                    if(values1[i]["SubSysTime"]["WeekCfg"][j].isMember("dayOfWeek"))
                                        current->WeekCfg.push_back(values1[i]["SubSysTime"]["WeekCfg"][j]["dayOfWeek"].asCString());

                                    j++;
                                }
                            }
                            if(values1[i]["SubSysTime"].isMember("HolidayExceptionsCfg")){
                                current->holidayEnable=values1[i]["SubSysTime"]["HolidayExceptionsCfg"]["enable"].asInt();
                                if(values1[i]["SubSysTime"]["HolidayExceptionsCfg"].isMember("HolidayCfg")){
                                int s1=values1[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"].size();
                                if(s1>0){
                                    int j=0;
            
                                    current->HolidayCfg=new holiday();
                                    holiday *curr1=current->HolidayCfg;
                                    holiday *prev1=current->HolidayCfg;
                                    while(j<s1){
                                        if(!curr1){
                                            curr1=new holiday();
                                            prev1->next=curr1;
                                            prev1=curr1;
                                        }
                                        if(values1[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j].isMember("startDate") &&
                                        values1[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j].isMember("endDate")){
                                        curr1->start= values1[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j]["startDate"].asCString();
                                        curr1->end= values1[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j]["endDate"].asCString();}
                                        j++;
                                        curr1=curr1->next;
                                    }
                                }
                                }
                            }
                            //
                            current->autoArmAndDisarmSoundPromotSingle=values1[i]["SubSysTime"]["autoArmAndDisarmSoundPromotSingle"].asInt();
                            current->mandatoryArmEnabled=values1[i]["SubSysTime"]["mandatoryArmEnabled"].asInt();                       
                        
                        }                   
                       
                        i++;
                        current=current->next;
                    }
                    test=1;
                    

                }
                
                else{
                    return 0;
                }        
            }
            
        }
        //get linked devices
        /*if(getDeviceStatusMonitorCap(lLoginID)){
            str="GET /ISAPI/SecurityCP/status/host?format=json";
            url=new char[str.size()+1];
            strcpy(url,str.c_str());
            msg=nullptr;
            NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_AlarmHostStatus.txt",1,&msg);
            //printf("message\n%s\n",msg);

        }*/ 
    }
    return test;
}
int getPartitionParam(const LONG lLoginID, DEV_PARTITION* partition){
    int test=0;
    if(getPartitionCap(lLoginID)){
        int maxPartition=getMaxOf(lLoginID,"partitionNum");
        char *msg=nullptr;
        char *url=nullptr;
        string str;
        str="GET /ISAPI/SecurityCP/Configuration/subSys?format=json";
        url=new char[str.size()+1];
        strcpy(url,str.c_str());
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_List_SubSys.txt",maxPartition,&msg);
        //cerr<<msg<<endl;
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(msg){
            if(bIsParsed){
                if(root.isMember("List")){
                    const Json::Value values=root["List"];
                    int i=0;
                    //printf("size %d\n",values.size());
                    while(i<values.size()){
                    
                        if(values[i].isMember("SubSys")){
                            if(values[i]["SubSys"]["id"].asInt()==partition->id){
                                partition->enabled=values[i]["SubSys"]["enabled"].asInt();
                                if(values[i]["SubSys"].isMember("name"))
                                strcpy(partition->name,values[i]["SubSys"]["name"].asCString());
                                int size=values[i]["SubSys"]["linkageZones"].size();
                                if(size){
                                    
                                    int j;
                        
                                    for(j=0;j<size;j++)
                                        partition->linkageZones.push_back(values[i]["SubSys"]["linkageZones"][j].asInt());

                                }
                                
                                test=1;
                                break;                       
                            }                            
                        }                   
                        i++;
                    }
                    if(getPartitionTimeCap(lLoginID)){
                    str="GET /ISAPI/SecurityCP/Configuration/subSysTime?format=json";
                    char *msg=nullptr;
                    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str.c_str(),"./json/JSON_List_SubSysTime.txt",maxPartition,&msg);
                    Json::Reader parser;
                    Json::Value root;
                    bool bIsParsed=false;
                    if(msg) bIsParsed=parser.parse(msg,root);
                    if(msg){
                        //printf("message\n%s\n",msg);
                        if(bIsParsed){
                            if(root.isMember("List")){
                            const Json::Value values=root["List"];
                            int i=0;
                            while(i<values.size()){
                                if(values[i].isMember("SubSysTime")){
                                    if(values[i]["SubSysTime"]["id"].asInt()==partition->id){
                                    partition->autoArmingEnable=values[i]["SubSysTime"]["autoArmingEnable"].asInt();
                                    if(values[i]["SubSysTime"].isMember("autoArming"))
                                    strcpy(partition->autoArming,values[i]["SubSysTime"]["autoArming"].asCString());
                                    ///
                                    partition->autoDisarmingEnable=values[i]["SubSysTime"]["autoDisarmingEnable"].asInt();
                                    if(values[i]["SubSysTime"].isMember("autoDisarming"))
                                    strcpy(partition->autoDisarming,values[i]["SubSysTime"]["autoDisarming"].asCString());
                                    ///
                                    partition->lateWarningEnable=values[i]["SubSysTime"]["lateWarningEnable"].asInt();
                                    if(values[i]["SubSysTime"].isMember("lateWarning"))
                                    strcpy(partition->lateWarning,values[i]["SubSysTime"]["lateWarning"].asCString());
                                    //
                                    partition->weekendsExceptEnable=values[i]["SubSysTime"]["weekendsExceptEnable"].asInt();
                                    if(values[i]["SubSysTime"].isMember("WeekCfg")){
                                        int j=0;
                                        while(j<values[i]["SubSysTime"]["WeekCfg"].size()){
                                            if(values[i]["SubSysTime"]["WeekCfg"][j].isMember("dayOfWeek"))
                                                partition->WeekCfg.push_back(values[i]["SubSysTime"]["WeekCfg"][j]["dayOfWeek"].asCString());

                                            j++;
                                        }
                                    }
                                    if(values[i]["SubSysTime"].isMember("HolidayExceptionsCfg")){
                                        partition->holidayEnable=values[i]["SubSysTime"]["HolidayExceptionsCfg"]["enable"].asInt();
                                        if(values[i]["SubSysTime"]["HolidayExceptionsCfg"].isMember("HolidayCfg")){
                                        int s1=values[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"].size();
                                        if(s1>0){
                                            int j=0;
                    
                                            partition->HolidayCfg=new holiday();
                                            holiday *curr1=partition->HolidayCfg;
                                            holiday *prev1=partition->HolidayCfg;
                                            while(j<s1){
                                                if(!curr1){
                                                    curr1=new holiday();
                                                    prev1->next=curr1;
                                                    prev1=curr1;
                                                }
                                                if(values[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j].isMember("startDate") &&
                                                values[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j].isMember("endDate")){
                                                curr1->start= values[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j]["startDate"].asCString();
                                                curr1->end= values[i]["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j]["endDate"].asCString();}
                                                j++;
                                                curr1=curr1->next;
                                            }
                                        }
                                        }
                                    }
                                    //
                                    partition->autoArmAndDisarmSoundPromotSingle=values[i]["SubSysTime"]["autoArmAndDisarmSoundPromotSingle"].asInt();
                                    partition->mandatoryArmEnabled=values[i]["SubSysTime"]["mandatoryArmEnabled"].asInt();
                                    }
                                }
                                i++;
                            }
                            }
                        }
                    }
                    }
                }
                else{
                    return 0;
                }      
            }
           
        }
        //if(resp) strcpy(resp,succ);
    }
    return test;
}
int getArmStatus(const LONG lLoginID,string& status){
    if(getDeviceStatusMonitorCap(lLoginID)){
        char url[]="GET /ISAPI/SecurityCP/status/subSystems?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_AlarmHostStatus.txt",1,&msg);
        Json::Reader parser;
        Json::Value root;
       // printf("msg %s\n",msg);
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            const Json::Value values=root["SubSysList"];
            int part=values.size();
            int j=0;
            int arm=0;
            while(j<part){
                if(values[j]["SubSys"].isMember("arming")){
                    if(string(values[j]["SubSys"]["arming"].asCString())!="disarm"){
                       // printf("%s\n",values[j]["SubSys"]["arming"].asCString());
                    status="Partielle";
                    arm++;
                }
                }
                j++;
            }
            if (arm==part) status="Armed";

            return 1;
        }
        //printf("message\n%s\n",msg);
    }
    return 0;
}
int getAllPartitionStatus(const LONG lLoginID,DEV_PARTITION_STATUS *partition){
    if(getPartitionCap(lLoginID)){
        int maxPartition=getMaxOf(lLoginID,"partitionNum");
        char *msg=nullptr;
        char *url=nullptr;
        string str;
        str="GET /ISAPI/SecurityCP/status/subSystems?format=json";
        url =new char[str.size()+1];
        strcpy(url,str.c_str());
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_List_SubSys.txt",maxPartition,&msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(msg){
           // printf("msg\n%s\n",msg);
            if(root.isMember("SubSysList")){
                    const Json::Value values=root["SubSysList"];
                    int i=0;
                    DEV_PARTITION_STATUS *current,*previous;
                    current=partition;
                    previous=partition;
                    int part_no=values.size();
                    if(part_no==0) return 0;
                   //printf("size %d\n",values.size());
                    while(i<part_no){
                        if(!current){
                            DEV_PARTITION_STATUS *newPartition = new DEV_PARTITION_STATUS();
                            current=newPartition;
                            previous->next=current;
                            previous=current;
                        }
                        if(values[i].isMember("SubSys")){
                            current->id=values[i]["SubSys"]["id"].asInt();
                            current->enabled=values[i]["SubSys"]["enabled"].asInt();
                            current->alarm=values[i]["SubSys"]["alarm"].asInt();
                            current->delayTime=values[i]["SubSys"]["delayTime"].asInt();
                            if(values[i]["SubSys"].isMember("name"))
                                strcpy(current->name,values[i]["SubSys"]["name"].asCString());
                                                    
                            if(values[i]["SubSys"].isMember("arming"))
                                strcpy(current->arming,values[i]["SubSys"]["arming"].asCString());
                        }                   

                        i++;
                        current=current->next;
                    }
                    return 1;

                }
        }
        return 0;
    }
}
//APIs for partition user inteerface;
string &partitionSearch(const LONG lLoginID,string &str){
    char *msg=nullptr;
    int partition=getMaxOf(lLoginID,"partitionNum");
    int zone=getMaxOf(lLoginID,"wirelessZoneNum");
    int siren=getMaxOf(lLoginID,"sirenNum");
    int cardReader=getMaxOf(lLoginID,"cardReaderNum");
    int transmitter=getMaxOf(lLoginID,"transmitterNum");
    int ipc=getMaxOf(lLoginID,"partitionNum");
    int output=getMaxOf(lLoginID,"partitionNum");
    int outputMod=getMaxOf(lLoginID,"outputModNum");
    int keypad=getMaxOf(lLoginID,"keypadNum");
    int remote=getMaxOf(lLoginID,"remoteCtrlNum");
    int repeater=getMaxOf(lLoginID,"wirelessRelayNum");

    int s=zone+siren+cardReader+transmitter+ipc+output+outputMod+keypad+remote+repeater;
    string url="POST /ISAPI/SecurityCP/subSys/search?format=json";
    string input="{\"searchID\":\"505ef952-3e58-4c4d-a281-c1c4be6d\",\"maxResults\":100,\"searchResultPosition\":1}";
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",s*partition,&msg);
    if(msg){
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("MatchResults")) str=msg;
        }
    }
    return str;
}
string &hostStatus(const LONG lLoginID,string &str){
    char *msg=nullptr;
    int zone=getMaxOf(lLoginID,"wirelessZoneNum");
    int siren=getMaxOf(lLoginID,"sirenNum");
    int cardReader=getMaxOf(lLoginID,"cardReaderNum");
    int transmitter=getMaxOf(lLoginID,"transmitterNum");
    int ipc=getMaxOf(lLoginID,"partitionNum");
    int output=getMaxOf(lLoginID,"partitionNum");
    int outputMod=getMaxOf(lLoginID,"outputModNum");
    int keypad=getMaxOf(lLoginID,"keypadNum");
    int remote=getMaxOf(lLoginID,"remoteCtrlNum");
    int repeater=getMaxOf(lLoginID,"wirelessRelayNum");

    int s=zone+siren+cardReader+transmitter+ipc+output+outputMod+keypad+remote+repeater;
    string input="{\"AlarmHostStatusCond\": {\
        \"zoneStatus\": true,\
        \"keypad\": true,\
        \"output\": true,\
        \"siren\": true,\
        \"cardReader\": true,\
        \"transmitter\": true,\
        \"IPCZoneStatus\": true,\
        \"outputMod\": true\
    }\
    }";
    string url="POST /ISAPI/SecurityCP/status/host?format=json";
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/hostStatus.json",s,&msg);
    if(msg){
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("AlarmHostStatus")) str=msg;
        }
    }
    return str;
}
int getPartitionStatus(const LONG lLoginID,DEV_PARTITION_STATUS *partition){
    if(getPartitionCap(lLoginID)){
        int maxPartition=getMaxOf(lLoginID,"partitionNum");
        char *msg=nullptr;
        char *url=nullptr;
        string str;
        str="GET /ISAPI/SecurityCP/status/subSystems?format=json";
        url =new char[str.size()+1];
        strcpy(url,str.c_str());
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_List_SubSys.txt",maxPartition,&msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(msg){
           // printf("msg\n%s\n",msg);
            if(root.isMember("SubSysList")){
                    const Json::Value values=root["SubSysList"];
                    int i=0;
                    int part_no=values.size();
                    if(part_no==0) return 0;
                   //printf("size %d\n",values.size());
                    while(i<part_no){
                        if(values[i].isMember("SubSys") && values[i]["SubSys"]["id"].asInt()==partition->id){                  
                            partition->id=values[i]["SubSys"]["id"].asInt();
                            partition->enabled=values[i]["SubSys"]["enabled"].asInt();
                            partition->alarm=values[i]["SubSys"]["alarm"].asInt();
                            partition->delayTime=values[i]["SubSys"]["delayTime"].asInt();
                            if(values[i]["SubSys"].isMember("name"))
                                strcpy(partition->name,values[i]["SubSys"]["name"].asCString());
                            if(values[i]["SubSys"].isMember("arming"))
                                strcpy(partition->arming,values[i]["SubSys"]["arming"].asCString());
                            return 1;
                        }                   

                        i++;
                    }
                    

                }
        }
        return 0;
    }
}
int setPartitionParam(const LONG lLoginID,DEV_PARTITION *partition, char *response){
    Json::Value root;
    //Json::Value values=root["Manage"];
    root["SubSys"]["id"]=partition->id;
    root["SubSys"]["name"]=string(partition->name);
    root["SubSys"]["enabled"]=intToBool(partition->enabled);
    int size=partition->linkageZones.size();
    if ( size== 0) {
    root["SubSys"]["linkageZones"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(j<size){
        root["SubSys"]["linkageZones"][j]=partition->linkageZones[j];
        j++;
    }
    }
    //////
    size=partition->linkageKeypads.size();
    root["SubSys"]["LinkageExDevList"][0]["linkageExDevType"]="keypad";
    if ( size== 0) {
    root["SubSys"]["LinkageExDevList"][0]["linkageExDevID"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(j<size){
        root["SubSys"]["LinkageExDevList"][0]["linkageExDevID"][j]=partition->linkageKeypads[j];
        j++;
    }
    }
    //////
    size=partition->linkageCardReaders.size();
    root["SubSys"]["LinkageExDevList"][1]["linkageExDevType"]="cardReader";
    if ( size== 0) {
    root["SubSys"]["LinkageExDevList"][1]["linkageExDevID"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(j<size){
        root["SubSys"]["LinkageExDevList"][1]["linkageExDevID"][j]=partition->linkageCardReaders[j];
        j++;
    }
    }
    //////
    size=partition->linkageSirens.size();
    root["SubSys"]["LinkageExDevList"][2]["linkageExDevType"]="siren";
    if ( size== 0) {
    root["SubSys"]["LinkageExDevList"][2]["linkageExDevID"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(j<size){
        root["SubSys"]["LinkageExDevList"][2]["linkageExDevID"][j]=partition->linkageSirens[j];
        j++;
    }
    }
    //////
    size=partition->linkageRelays.size();
    root["SubSys"]["LinkageExDevList"][3]["linkageExDevType"]="relay";
    if ( size== 0) {
    root["SubSys"]["LinkageExDevList"][3]["linkageExDevID"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(j<size){
        root["SubSys"]["LinkageExDevList"][3]["linkageExDevID"][j]=partition->linkageRelays[j];
        j++;
    }
    }
    //////
    size=partition->linkageTransmitters.size();
    root["SubSys"]["LinkageExDevList"][4]["linkageExDevType"]="transmitter";
    if ( size== 0) {
    root["SubSys"]["LinkageExDevList"][4]["linkageExDevID"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(j<size){
        root["SubSys"]["LinkageExDevList"][4]["linkageExDevID"][j]=partition->linkageTransmitters[j];
        j++;
    }
    }
    //////
    size=partition->linkageIPCs.size();
    root["SubSys"]["LinkageExDevList"][5]["linkageExDevType"]="IPC";
    if ( size== 0) {
    root["SubSys"]["LinkageExDevList"][5]["linkageExDevID"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(j<size){
        root["SubSys"]["LinkageExDevList"][5]["linkageExDevID"][j]=partition->linkageIPCs[j];
        j++;
    }
    }
    string input=root.toStyledString();
    //printf("ssstring %s\n",input.c_str());
    char *msg=nullptr;
    string url="PUT /ISAPI/SecurityCP/Configuration/subSys/"+to_string(partition->id)+"?format=json";
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    char *resp1=new char[128];
    int test1=getJsonResponse(msg,resp1);
    
    //timer
    Json::Value root1;
    //Json::Value values=root["Manage"];
    root1["SubSysTime"]["id"]=partition->id;
    root1["SubSysTime"]["autoArmingEnable"]=intToBool(partition->autoArmingEnable);
    root1["SubSysTime"]["autoArming"]=partition->autoArming;
    root1["SubSysTime"]["autoDisarmingEnable"]=intToBool(partition->autoDisarmingEnable);
    root1["SubSysTime"]["autoDisarming"]=partition->autoDisarming;
    root1["SubSysTime"]["lateWarningEnable"]=intToBool(partition->lateWarningEnable);
    root1["SubSysTime"]["lateWarning"]=partition->lateWarning;
    root1["SubSysTime"]["weekendsExceptEnable"]=intToBool(partition->weekendsExceptEnable);
    root1["SubSysTime"]["autoArmAndDisarmSoundPromotSingle"]=intToBool(partition->autoArmAndDisarmSoundPromotSingle);
    root1["SubSysTime"]["mandatoryArmEnabled"]=intToBool(partition->mandatoryArmEnabled);
    size=partition->WeekCfg.size();
    if ( size== 0) {
    root1["SubSysTime"]["WeekCfg"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(j<size){
        root1["SubSysTime"]["WeekCfg"][j]["dayOfWeek"]=partition->WeekCfg[j];
        j++;
    }
    }
    root1["SubSysTime"]["HolidayExceptionsCfg"]["enable"]=intToBool(partition->holidayEnable);
    
    if (!partition->HolidayCfg) {
    root1["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"] = Json::Value(Json::arrayValue);
    } else {
    int j=0;
    while(partition->HolidayCfg){
    
        root1["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j]["startDate"]=partition->HolidayCfg->start;
        root1["SubSysTime"]["HolidayExceptionsCfg"]["HolidayCfg"][j]["endDate"]=partition->HolidayCfg->end;
        j++;
        partition->HolidayCfg=partition->HolidayCfg->next;
    }
    }
    input=root1.toStyledString();
    //printf("ssstring %s\n",input.c_str());
    char *msg1=nullptr;
    url="PUT /ISAPI/SecurityCP/Configuration/subSysTime/"+to_string(partition->id)+"?format=json";
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg1);
    char *resp2=new char[128];
    int test2=getJsonResponse(msg1,resp2);
    if(!test1) strcpy(response,resp1);
    else strcpy(response,resp2);
    return test1 && test2;
}
bool DB_INSERT_ALL_PARTITIONS(const Device *device,DEV_PARTITION* partition){
    int test=0;
    if(getAllPartitionParam(device->LoginID, partition)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
       
            
            std::string name;
            std::string id;
            std::string enabled;
            std::string linkageZones="";
            std::string WeekCfg="";
            std::string HolidayCfg="";
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
            while(partition){
                name=partition->name;
                id= to_string(partition->id);
                linkageZones="";
                WeekCfg="";
                HolidayCfg="";
                if(partition->HolidayCfg) structToString(partition->HolidayCfg,&HolidayCfg);
                if(partition->WeekCfg.size()) vectorToString(partition->WeekCfg,&WeekCfg);
                if(partition->linkageZones.size()) vectorToString(partition->linkageZones,&linkageZones);
                //printf("%s\n",WeekCfg.c_str());
                //check if partition exist
                sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+id ;
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB_PARTITION=res->getInt(1);
                    break;
                }
                //insert new partition
                if(!test){
                    sqlQuery="INSERT INTO `partition_axpro` (ID_EQUIPEMENT,ID_partition, Enabled, Name, linkageZones,\
                    autoArmingEnable,autoArming,autoDisarmingEnable,autoDisarming,\
                    lateWarningEnable,lateWarning,WeekCfg,holidayEnable,\
                    weekendsExceptEnable,autoArmAndDisarmSoundPromotSingle,mandatoryArmEnabled,HolidayCfg)\
                    VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1, ID_Device_str);
                    pstmt->setInt(2,partition->id);
                    pstmt->setInt(3,partition->enabled);
                    pstmt->setString(4,name);
                    pstmt->setString(5,linkageZones);
                    pstmt->setInt(6,partition->autoArmingEnable);
                    pstmt->setString(7,partition->autoArming);
                    pstmt->setInt(8,partition->autoDisarmingEnable);
                    pstmt->setString(9,partition->autoDisarming);
                    pstmt->setInt(10,partition->lateWarningEnable);
                    pstmt->setString(11,partition->lateWarning);
                    pstmt->setString(12,WeekCfg);
                    pstmt->setInt(13,partition->holidayEnable);
                    pstmt->setInt(14,partition->weekendsExceptEnable);
                    pstmt->setInt(15,partition->autoArmAndDisarmSoundPromotSingle);
                    pstmt->setInt(16,partition->mandatoryArmEnabled);
                    pstmt->setString(17,HolidayCfg);
                    pstmt->execute();
                }
                //update partition
                else{
                    sqlQuery="UPDATE `partition_axpro` SET  Name=?, Enabled=?,linkageZones=?,\
                    mandatoryArmEnabled=?,autoArmingEnable=?,autoArming=?,autoDisarmingEnable=?,autoDisarming=?,\
                    lateWarningEnable=?,lateWarning=?,WeekCfg=?,holidayEnable=?,\
                    weekendsExceptEnable=?,autoArmAndDisarmSoundPromotSingle=?,HolidayCfg=?\
                    WHERE ID=?";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,name);
                    pstmt->setInt(2,partition->enabled);
                    pstmt->setString(3,linkageZones);
                    pstmt->setInt(4,partition->mandatoryArmEnabled);
                    pstmt->setInt(5,partition->autoArmingEnable);
                    pstmt->setString(6,partition->autoArming);
                    pstmt->setInt(7,partition->autoDisarmingEnable);
                    pstmt->setString(8,partition->autoDisarming);
                    pstmt->setInt(9,partition->lateWarningEnable);
                    pstmt->setString(10,partition->lateWarning);
                    pstmt->setString(11,WeekCfg);
                    pstmt->setInt(12,partition->holidayEnable);
                    pstmt->setInt(13,partition->weekendsExceptEnable);
                    pstmt->setInt(14,partition->autoArmAndDisarmSoundPromotSingle);
                    pstmt->setString(15,HolidayCfg);
                    pstmt->setInt(16,ID_DB_PARTITION);
                    pstmt->executeUpdate();
                }
                partition=partition->next;            

            }
                //return true;
            
            con->close();    
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
    }
    return true;   
    }
    return false;
}
// insert partition int othe database 
bool DB_INSERT_PARTITION(const Device *device,DEV_PARTITION* partition){
    int test=0;
    if(getPartitionParam(device->LoginID, partition)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            std::string name;
            std::string id;
            std::string enabled;
            std::string linkageZones="";
            std::string WeekCfg="";
            std::string HolidayCfg="";
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
          
            name=partition->name;

            id= to_string(partition->id);
            linkageZones="";
            WeekCfg="";
            HolidayCfg="";
            if(partition->HolidayCfg) structToString(partition->HolidayCfg,&HolidayCfg);
            if(partition->WeekCfg.size()) vectorToString(partition->WeekCfg,&WeekCfg);
            if(partition->linkageZones.size()) vectorToString(partition->linkageZones,&linkageZones);
            //check if partition exist
            sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+id ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_PARTITION=res->getInt(1);
                break;
            }
            //insert new partition
            if(!test){
                sqlQuery="INSERT INTO `partition_axpro` (ID_EQUIPEMENT,ID_partition, Enabled, Name, linkageZones,\
                autoArmingEnable,autoArming,autoDisarmingEnable,autoDisarming,\
                lateWarningEnable,lateWarning,WeekCfg,holidayEnable,\
                weekendsExceptEnable,autoArmAndDisarmSoundPromotSingle,mandatoryArmEnabled,HolidayCfg)\
                VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, ID_Device_str);
                pstmt->setInt(2,partition->id);
                pstmt->setInt(3,partition->enabled);
                pstmt->setString(4,name);
                pstmt->setString(5,linkageZones);
                pstmt->setInt(6,partition->autoArmingEnable);
                pstmt->setString(7,partition->autoArming);
                pstmt->setInt(8,partition->autoDisarmingEnable);
                pstmt->setString(9,partition->autoDisarming);
                pstmt->setInt(10,partition->lateWarningEnable);
                pstmt->setString(11,partition->lateWarning);
                pstmt->setString(12,WeekCfg);
                pstmt->setInt(13,partition->holidayEnable);
                pstmt->setInt(14,partition->weekendsExceptEnable);
                pstmt->setInt(15,partition->autoArmAndDisarmSoundPromotSingle);
                pstmt->setInt(16,partition->mandatoryArmEnabled);
                pstmt->setString(17,HolidayCfg);
                pstmt->execute();
            }
            //update partition
            else{
                sqlQuery="UPDATE `partition_axpro` SET  Name=?, Enabled=?,linkageZones=?,\
                mandatoryArmEnabled=?,autoArmingEnable=?,autoArming=?,autoDisarmingEnable=?,autoDisarming=?,\
                lateWarningEnable=?,lateWarning=?,WeekCfg=?,holidayEnable=?,\
                weekendsExceptEnable=?,autoArmAndDisarmSoundPromotSingle=?,HolidayCfg=?\
                WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,name);
                pstmt->setInt(2,partition->enabled);
                pstmt->setString(3,linkageZones);
                pstmt->setInt(4,partition->mandatoryArmEnabled);
                pstmt->setInt(5,partition->autoArmingEnable);
                pstmt->setString(6,partition->autoArming);
                pstmt->setInt(7,partition->autoDisarmingEnable);
                pstmt->setString(8,partition->autoDisarming);
                pstmt->setInt(9,partition->lateWarningEnable);
                pstmt->setString(10,partition->lateWarning);
                pstmt->setString(11,WeekCfg);
                pstmt->setInt(12,partition->holidayEnable);
                pstmt->setInt(13,partition->weekendsExceptEnable);
                pstmt->setInt(14,partition->autoArmAndDisarmSoundPromotSingle);
                pstmt->setString(15,HolidayCfg);
                pstmt->setInt(16,ID_DB_PARTITION);
                pstmt->executeUpdate();
            }
                
            //return true;
            
            con->close();   
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
    }
    return true;   
    }
    return false;
}
bool DB_UPDATE_PARTITON_PARAM(const Device *device,DEV_PARTITION *partition,char *resp){
    if(setPartitionParam(device->LoginID,partition,resp)){
            
            std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
            
            //check if partition exist
            sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+to_string(partition->id) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_PARTITION=res->getInt(1);
                break;
            }
            //update partition
            if(test){
                string WeekCfg="";
                string HolidayCfg="";
                if(partition->HolidayCfg) structToString(partition->HolidayCfg,&HolidayCfg);
                if(partition->WeekCfg.size()) vectorToString(partition->WeekCfg,&WeekCfg);
                sqlQuery="UPDATE `partition_axpro` SET  Name=?, Enabled=?,HolidayCfg=?,\
                mandatoryArmEnabled=?,autoArmingEnable=?,autoArming=?,autoDisarmingEnable=?,autoDisarming=?,\
                lateWarningEnable=?,lateWarning=?,WeekCfg=?,holidayEnable=?,\
                weekendsExceptEnable=?,autoArmAndDisarmSoundPromotSingle=?\
                WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,partition->name);
                pstmt->setInt(2,partition->enabled);
                pstmt->setString(3,HolidayCfg);
                pstmt->setInt(4,partition->mandatoryArmEnabled);
                pstmt->setInt(5,partition->autoArmingEnable);
                pstmt->setString(6,partition->autoArming);
                pstmt->setInt(7,partition->autoDisarmingEnable);
                pstmt->setString(8,partition->autoDisarming);
                pstmt->setInt(9,partition->lateWarningEnable);
                pstmt->setString(10,partition->lateWarning);
                pstmt->setString(11,WeekCfg);
                pstmt->setInt(12,partition->holidayEnable);
                pstmt->setInt(13,partition->weekendsExceptEnable);
                pstmt->setInt(14,partition->autoArmAndDisarmSoundPromotSingle);
                
                pstmt->setInt(15,ID_DB_PARTITION);
                pstmt->executeUpdate();
            }
            con->close();
            return true;
            
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          
        }

    }
    return false;
}
/*bool DB_UPDATE_PARTITON_NAME(const Device *device,const int id,const char *name,char *resp){
    if(setPartitionName(device->LoginID,id,name,resp)){
            
            std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
            
            //check if partition exist
            sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+to_string(id) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_PARTITION=res->getInt(1);
                break;
            }
            //update partition
            if(test){
                sqlQuery="UPDATE `partition_axpro` SET Name=? WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));

                pstmt->setString(1,name);
                pstmt->setInt(2,ID_DB_PARTITION);
                pstmt->executeUpdate();
            }
        
            return true;
            
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          
        }

    }
    return false;

}
bool DB_UPDATE_PARTITION_ENABLED(const Device *device,const int id, const int enabled,char *resp){
    if(setPartitionEnabled(device->LoginID,id,enabled,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
            
            //check if partition exist
            sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+to_string(id) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_PARTITION=res->getInt(1);
                break;
            }
            //update partition
            if(test){
                sqlQuery="UPDATE `partition_axpro` SET enabled=? WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));

                pstmt->setInt(1,enabled);
                pstmt->setInt(2,ID_DB_PARTITION);
                pstmt->executeUpdate();
            }
        
            return true;
            
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          
        }

    }
    return false;
}*/
bool DB_UPDATE_PARTITION_ARM(const Device *device,const int id, const int way,char *resp){
    if(armPartition(device->LoginID,id,way,resp)){
       std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
            
            //check if partition exist
            sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+to_string(id) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_PARTITION=res->getInt(1);
                break;
            }
            //update partition
            if(test){
                sqlQuery="UPDATE `partition_axpro` SET STATUS=? WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));

                if(way==0) pstmt->setString(1,"stay");
                if(way==1) pstmt->setString(1,"away");
                pstmt->setInt(2,ID_DB_PARTITION);
                pstmt->executeUpdate();
            }
            con->close();
            return true;
            
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          
        }

    }
    return false;
}
bool DB_UPDATE_PARTITION_DISARM(const Device *device,DEV_PARTITION_STATUS *partition,char *resp){
    if(disarmPartition(device->LoginID,partition->id,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
            
            //check if partition exist
            sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+to_string(partition->id) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_PARTITION=res->getInt(1);
                break;
            }
            //update partition
            if(test){
                sqlQuery="UPDATE `partition_axpro` SET STATUS=? WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,"disarm");
                pstmt->setInt(2,ID_DB_PARTITION);
                pstmt->executeUpdate();
            }
            con->close();
            return true;
            
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          
        }

    }
    return false;
}
bool DB_UPDATE_PARTITION_ALL_DISARM(const Device *device,char *resp){
    std::unique_ptr<sql::Connection> con;
    try {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        string sqlQuery;
        string ID_Device_str=device->ID_DB_EQUIPEMENT;
        //printf("size %d\n",arr.size());
        if(disarmAllPartition(device->LoginID,resp)){
            sqlQuery="UPDATE `partition_axpro` SET STATUS=? WHERE ID_EQUIPEMENT=?";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,"disarm");
            pstmt->setString(2,ID_Device_str);
            pstmt->executeUpdate();
        }
        con->close();
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        
    }
    
    return true;
}

int armPartition(const LONG lLoginID,const int id,int way,char *response){
    if(response) strcpy(response,failed);
    char *urlSz;
    string url="";
    switch (way)
    {
        case 0:{
            url="PUT /ISAPI/SecurityCP/control/arm/"+to_string(id)+"?ways=stay&format=json";
            break;
        }
        
        case 1:{
            url="PUT /ISAPI/SecurityCP/control/arm/"+to_string(id)+"?ways=away&format=json";
            break;
        }
        default:{
            strcpy(response,failed);
            return 0;
        }
            
    }
    char *msg=nullptr;
    char buffer[]="";
    urlSz=new char[url.length()+1];
    strcpy(urlSz,url.c_str());
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),buffer,"./json/JSON_ResponseStatus.txt",&msg);
    /*cerr<<"response: "<<msg<<endl;
    DEV_PARTITION_STATUS *partition=new DEV_PARTITION_STATUS();
    partition->id=id;
    if(getPartitionStatus(lLoginID,partition))
        cerr<<"status: "<<partition->arming<<endl;*/
    return getJsonResponse(msg,response);

}
int disarmPartition(const LONG lLoginID,const int id,char *response){
    if(response) strcpy(response,failed);
    string url="PUT /ISAPI/SecurityCP/control/disarm/"+to_string(id)+"?format=json";
    char *msg=nullptr;
    char buffer[]="";
    char *urlSz=new char[url.length()+1];
    strcpy(urlSz,url.c_str());
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),buffer,"./json/JSON_ResponseStatus.txt",&msg);
    printf("response \n%s\n",msg);
    
    return getJsonResponse(msg,response);

}
int disarmAllPartition(const LONG lLoginID,char *resp){
    vector<int> arr;
    if(getPartitionCap(lLoginID)){
        int maxPartition=getMaxOf(lLoginID,"partitionNum");
        char *msg=nullptr;
        char *url=nullptr;
        string str;
        str="GET /ISAPI/SecurityCP/Configuration/subSys?format=json";
        url =new char[str.size()+1];
        strcpy(url,str.c_str());
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_List_SubSys.txt",maxPartition,&msg);

        //printf("message\n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(msg){
            if(bIsParsed){
                if(root.isMember("List")){
                    const Json::Value values=root["List"];
                    int i=0;
                    int part_no=values.size();
                    if(part_no==0) return 0;
                    //printf("size %d\n",values.size());
                    while(i<part_no){
                        if(values[i].isMember("SubSys"))
                            arr.push_back(values[i]["SubSys"]["id"].asInt());                                

                        i++;
                    }
                }
            }
        }
    }
    if(resp) strcpy(resp,failed);
    string str="{\
    \"SubSysList\":[";
    FILE *p_file=fopen("./json/JSON_List_SubSys.txt","rb");
    fseek(p_file,0,SEEK_END);
    long size=ftell(p_file);
    fclose(p_file);
    char buffer[size];
    int i=0;
    int s=arr.size();
    while(i<s){
        //printf("id %d",arr[i]);
        sprintf(buffer, "{\"SubSys\":{\"id\": %d,\"arming\":\"disarm\"}},",arr[i]);
        str+=string(buffer);
        i++;
    }
    str+="]}";
    char url[]="PUT /ISAPI/SecurityCP/control/disarm?format=json";
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,url,(char*)str.c_str(),"./json/JSON_ResponseStatus.txt",&msg);
    //printf("response \n%s\n",msg);
    
    return getJsonResponse(msg,resp);
}
int disarmArmPartitionsBatch(const LONG lLoginID,DEV_PARTITION_STATUS *partition,char *resp){
    string url="";
    if(string(partition->arming)=="disarm")
        url="PUT /ISAPI/SecurityCP/control/disarm?format=json";
    else
        url="PUT /ISAPI/SecurityCP/control/arm?format=json";
    Json::Value root;
    int i=0;
    while(partition){
        root["SubSysList"][i]["SubSys"]["armType"]=partition->arming;
        root["SubSysList"][i]["SubSys"]["id"]=partition->id;
        i++;
        partition=partition->next;
    }
    string input=root.toStyledString();
    //printf("ssstring %s\n",input.c_str());
    char *msg=nullptr;   
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    return getJsonResponse(msg,resp);
}
//Clear alarms for a partition.
int clearPartitionAlarms(const LONG lLoginID,const int id,char *resp){
    string url="PUT /ISAPI/SecurityCP/control/clearAlarm/"+to_string(id)+"?format=json";
    char *msg=nullptr;
    char buffer[]="";
    char *urlSz=new char[url.length()+1];
    strcpy(urlSz,url.c_str());
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),buffer,"./json/JSON_ResponseStatus.txt",&msg);
    //printf("response \n%s\n",msg);
    
    return getJsonResponse(msg,resp);
}
string armingProgress(const LONG lLoginID,DEV_PARTITION_STATUS *partition,int size){
   /* int maxPartition=getMaxOf(lLoginID,"partitionNum");
    char *msg=nullptr;
    string status="arming";
    Json::Reader parser;
    Json::Value root;
    bool test=true;
    int count=0;
    vector<int> part;
    string str="GET /ISAPI/SecurityCP/status/subSystems?format=json";
    DEV_PARTITION_STATUS *current;
    int i;
    while(count<size){
        if(msg) delete[] msg;
        current=partition;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str.c_str(),"./json/JSON_List_SubSys.txt",maxPartition,&msg);
        if(msg && parser.parse(msg,root)){
            cerr<<"response: "<<msg<<endl;
            if(root.isMember("SubSysList")){
                const Json::Value values=root["SubSysList"];
                int part_no=values.size();
                while(current){
                    i=current->id-1;
                    if(values[i].isMember("SubSys") && values[i]["SubSys"]["id"].asInt()==partition->id){
                        if(values[i]["SubSys"].isMember("arming"))
                            status=values[i]["SubSys"]["arming"].asCString();
                    }
                    current=current->next;
                }
                
            }
        }
        if(status!="arming") test1=false;
        else sleep(5);
    }
    if(status=="stay"){
        strcpy(resp,succ);
        test=2;
    }
    else strcpy(resp,status.c_str());*/
}
//Clear alarms for partitions in a batch.
int clearPartitionsBatchAlarms(const LONG lLoginID,DEV_PARTITION_STATUS *partition,char *resp){
    string url="PUT /ISAPI/SecurityCP/control/clearAlarm?format=json";
    Json::Value root;
    int i=0;
    while(partition){
        //root["SubSysList"][i]["SubSys"]["armType"]=partition->arming;
        root["SubSysList"][i]["SubSys"]["id"]=partition->id;
        i++;
        partition=partition->next;
    }
    string input=root.toStyledString();
    //printf("ssstring %s\n",input.c_str());
    char *msg=nullptr;   
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    return getJsonResponse(msg,resp);
}
bool DB_INSERT_ARM_STATUS(const Device *device,string& status){
    if(getArmStatus(device->LoginID,status)){
        std::unique_ptr<sql::Connection> con;
    try {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        string ID_Device_str=device->ID_DB_EQUIPEMENT;
        //printf("size %d\n",arr.size());
        string sqlQuery = "UPDATE `EQUIPEMENT` SET arm_status=? WHERE ID_DB=?";
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
        pstmt->setString(1, status);
        pstmt->setString(2, device->ID_DB_EQUIPEMENT);
        pstmt->executeUpdate();
        con->close();
        return true;
    }
    catch (sql::SQLException &e) {
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        
    }
    }
    return false;
}
bool DB_INSERT_ALL_PARTITION_STATUS(const Device *device,DEV_PARTITION_STATUS *partition){
    if(getAllPartitionStatus(device->LoginID,partition)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
            while(partition){
                //check if partition exist
                sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+to_string(partition->id) ;
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB_PARTITION=res->getInt(1);
                    break;
                }
                //insert new partition
                if(!test){
                    sqlQuery="INSERT INTO `partition_axpro` (ID_EQUIPEMENT,ID_partition, STATUS,alarm, Enabled, Name,delayTime)\
                    VALUES(?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1, ID_Device_str);
                    pstmt->setInt(2,partition->id);
                    pstmt->setString(3,partition->arming);
                    pstmt->setInt(4,partition->alarm);
                    pstmt->setInt(5,partition->enabled);
                    pstmt->setString(6,partition->name);
              
                    pstmt->setInt(7,partition->delayTime);

                    pstmt->execute();
                }
                //update partition
                else{
                    sqlQuery="UPDATE `partition_axpro` SET STATUS=?, Name=?, alarm=?, Enabled=?,delayTime=? WHERE ID=?";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1,partition->arming);
                    pstmt->setString(2,partition->name);
                    pstmt->setInt(3,partition->alarm);
                    pstmt->setInt(4,partition->enabled);
                
                    pstmt->setInt(5,partition->delayTime);
                    pstmt->setInt(6,ID_DB_PARTITION);
                    pstmt->executeUpdate();
                }
                partition=partition->next;            

            }
                con->close();
                return true;
            
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_INSERT_PARTITION_STATUS(const Device *device,DEV_PARTITION_STATUS *partition){
    if(getPartitionStatus(device->LoginID,partition)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            int ID_DB_PARTITION;
            //check if partition exist
            sqlQuery = "SELECT ID FROM `partition_axpro` WHERE ID_EQUIPEMENT='"+ID_Device_str+"' AND ID_partition="+to_string(partition->id) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_PARTITION=res->getInt(1);
                break;
            }
            //insert new partition
            if(!test){
                sqlQuery="INSERT INTO `partition_axpro` (ID_EQUIPEMENT,ID_partition, STATUS,alarm, Enabled, Name,delayTime)\
                VALUES(?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, ID_Device_str);
                pstmt->setInt(2,partition->id);
                pstmt->setString(3,partition->arming);
                pstmt->setInt(4,partition->alarm);
                pstmt->setInt(5,partition->enabled);
                pstmt->setString(6,partition->name);
            
                pstmt->setInt(7,partition->delayTime);

                pstmt->execute();
            }
            //update partition
            else{
                sqlQuery="UPDATE `partition_axpro` SET STATUS=?, Name=?, alarm=?, Enabled=?,delayTime=? WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,partition->arming);
                pstmt->setString(2,partition->name);
                pstmt->setInt(3,partition->alarm);
                pstmt->setInt(4,partition->enabled);
            
                pstmt->setInt(5,partition->delayTime);
                pstmt->setInt(6,ID_DB_PARTITION);
                pstmt->executeUpdate();
            }
            con->close();
            return true;
            
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
///ISAPI/SecurityCP/Configuration/subSysTime/1?format=json
/*format: json
{"SubSysTime":{"id":1,"autoArmingEnable":true,"autoArming":"00:00","autoDisarmingEnable":true,"autoDisarming":"00:00","lateWarningEnable":true,"lateWarning":"01:00","WeekCfg":[{"dayOfWeek":"Sunday"},{"dayOfWeek":"Saturday"}],"HolidayExceptionsCfg":{"enable":true,"HolidayCfg":[]},"weekendsExceptEnable":true,"autoArmAndDisarmSoundPromotSingle":true,"mandatoryArmEnabled":true}}: */
bool verifieServiceTelepolice(const LONG lLoginID){
    if(getPartitionCap(lLoginID)){
        int maxPartition=getMaxOf(lLoginID,"partitionNum");
        char *msg=nullptr;
        char *url=nullptr;
        string str;
        str="GET /ISAPI/SecurityCP/Configuration/subSys?format=json";
        url=new char[str.size()+1];
        strcpy(url,str.c_str());
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_List_SubSys.txt",maxPartition,&msg);
        //printf("message\n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("List")){
                const Json::Value values=root["List"];
                int i=0;
                //printf("size %d\n",values.size());
                while(i<values.size()){
                    if(values[i].isMember("SubSys")){
                        if(values[i]["SubSys"]["id"].asInt()==16){
                            if(values[i]["SubSys"].isMember("name")){
                                if(values[i]["SubSys"]["enabled"].asInt()==1 && strcasecmp(values[i]["SubSys"]["name"].asCString(),"telepolice")==0)
                                    return true;
                            }

                            return false;                       
                        }                            
                    }                   
                    i++;
                }
            }
        }
    }
        
    
}