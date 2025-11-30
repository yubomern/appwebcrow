
#include "../include/models/zone.h"
#include "../include/models/module.h"
int ZONE_NUMBER=0;
int ZONE_NAME_LEN=0;
int PARTITION_NUMBER=0;
int ZONE_SEQ=0;
int ZONE_CHANNEL=0;
//Get  zone configuration capability
bool getZoneConfigCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/zones/capabilities?format=json";
    //NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ZonesCap.txt");
    char* msg=NET_CMS_ISAPI_GET_CAP_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt");
    //if(msg) //printf("message\n%s\n",msg);
    if(!msg) return false;
    PARTITION_NUMBER=getMaxOf(lLoginID,"partitionNum");
    ZONE_NUMBER=getMaxOf(lLoginID,"wirelessZoneNum");
    Json::Reader parser;
    Json::Value root;
    bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
    if(bIsParsed){
        if(root.isMember("ZonesCap")){
            const Json::Value values=root["ZonesCap"];
            if(values.isMember("zoneName"))
                ZONE_NAME_LEN=values["zoneName"]["@max"].asInt()+1;
            if(values.isMember("detectorSeq"))
                ZONE_SEQ=values["detectorSeq"]["@max"].asInt()+1;
            if(values["CrossZoneCfg"].isMember("detectorSeq"))
                ZONE_CHANNEL=values["CrossZoneCfg"]["supportLinkageChannelID"]["@max"].asInt();    
        }
    }
    return true;
    //
}
//Get multiple zones'parameters
int getAllZoneParam(const LONG lLoginID,DEV_ZONE *zone_list){
     if(getZoneConfigCap(lLoginID)){
        
        char url[]="GET /ISAPI/SecurityCP/Configuration/zones?format=json";
        char *msg=nullptr;
        int max_zone=getMaxOf(lLoginID,"wirelessZoneNum");
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt",2*max_zone,&msg);
        //printf("message\n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("List")){
                const Json::Value values=root["List"];
                int size=values.size();
                if(size==0) return 1;
               
                int i=0;
                //zone_list=new DEV_ZONE();
                DEV_ZONE *current,*previous;
                current=zone_list;
                previous=zone_list;
                //printf("size %d\n",values.size());
                current->chan=getChannels(lLoginID);
                while(i<values.size()){
                    if(!current){
                        DEV_ZONE *newZone = new DEV_ZONE();
                        current=newZone;
                        previous->next=current;
                        previous=current;
                     }
                    if(values[i].isMember("Zone")){
                        const Json::Value values1=values[i]["Zone"];
                        if(values1.isMember("zoneName"))
                            strcpy(current->zoneName,values1["zoneName"].asCString());
                        if(values1.isMember("detectorType"))
                            strcpy(current->detectorType,values1["detectorType"].asCString());
                        if(values1.isMember("zoneType"))
                            strcpy(current->zoneType,values1["zoneType"].asCString());
                        if(values1.isMember("chimeWarningType"))
                            strcpy(current->chimeWarningType,values1["chimeWarningType"].asCString());
                        if(values1.isMember("timeoutType"))
                            strcpy(current->timeoutType,values1["timeoutType"].asCString());
                        if(values1.isMember("detectorSeq"))
                            strcpy(current->detectorSeq,values1["detectorSeq"].asCString());
                        if(values1.isMember("newKeyZoneTriggerTypeCfg"))
                            strcpy(current->newKeyZoneTriggerTypeCfg,values1["newKeyZoneTriggerTypeCfg"].asCString());
                        if(values1.isMember("zoneStatusCfg"))
                            strcpy(current->zoneStatusCfg,values1["zoneStatusCfg"].asCString());
                        if(values1.isMember("armMode"))
                            strcpy(current->armMode,values1["armMode"].asCString());
                        if(values1.isMember("zoneAttrib"))
                            strcpy(current->zoneAttrib,values1["zoneAttrib"].asCString());
                        current->zoneID=values1["id"].asInt();
                        current->subSystemNo=values1["subSystemNo"].asInt();
                        current->enterDelay=values1["enterDelay"].asInt(); 
                        current->exitDelay=values1["exitDelay"].asInt(); 
                        current->stayArmDelayTime=values1["stayArmDelayTime"].asInt(); 
                        current->sirenDelayTime=values1["sirenDelayTime"].asInt(); 
                        current->stayAwayEnabled=values1["stayAwayEnabled"].asInt(); 
                        current->chimeEnabled=values1["chimeEnabled"].asInt(); 
                        current->silentEnabled=values1["silentEnabled"].asInt(); 
                        current->timeout=values1["timeout"].asInt(); 
                        current->relateDetector=values1["relateDetector"].asInt();   
                        current->doubleKnockEnabled=values1["doubleKnockEnabled"].asInt(); 
                        current->doubleKnockTime=values1["doubleKnockTime"].asInt(); 
                        current->armNoBypassEnabled=values1["armNoBypassEnabled"].asInt(); 
                        current->reportSendDelayTime=values1["reportSendDelayTime"].asInt(); 
                        current->reportSendDelayTimeEnabled=values1["reportSendDelayTimeEnabled"].asInt();
                        current->finalDoorExitEnabled=values1["finalDoorExitEnabled"].asInt(); 
                        current->timeRestartEnabled=values1["timeRestartEnabled"].asInt(); 
                        int size1;
                        if(values1.isMember("linkageSubSystem")){
                            size1=values1["linkageSubSystem"].size();
                            int j=0;
                            if(size1>0){

                                while(j<size1){
                                    current->linkageSubSystem.push_back(values1["linkageSubSystem"][j].asInt());
                                    //current->linkageSubSystem++;
                                    //printf("zone linkage %d\n",current->linkageSubSystem[j]);
                                    j++;
                                }
                            }
                           
                        }
                        if(values1.isMember("supportLinkageSubSystemList")){
                            size1=values1["supportLinkageSubSystemList"].size();
                            int j=0;

                            if(size1>0){
                                
                                while(j<size1){
                                    current->supportLinkageSubSystemList.push_back(values1["supportLinkageSubSystemList"][j].asInt());
                                    
                                    j++;

                                }
                                
                            }
                            
                        }
                        if(values1.isMember("RelatedChanList")){
                            size1=values1["RelatedChanList"].size();
                            if(size1==0) break;
                            current->relatedChan=new RelatedChan();
                            struct RelatedChan *ptr_curr=current->relatedChan;
                            struct RelatedChan *ptr_prev=current->relatedChan;
                            int j=0;
                            while(j<size1){
                                if(!ptr_curr){
                                    struct RelatedChan *ptr1=new RelatedChan();
                                    ptr_curr=ptr1;
                                    ptr_prev->next=ptr_curr;
                                    ptr_prev=ptr_curr;
                                    

                                }
                                ptr_curr->relatedChan=values1["RelatedChanList"][j]["RelatedChan"]["relatedChan"].asInt();
                                if(values1["RelatedChanList"][j]["RelatedChan"].isMember("relator"))
                                    strcpy(ptr_curr->relator,values1["RelatedChanList"][j]["RelatedChan"]["relator"].asCString());
                                if(values1["RelatedChanList"][j]["RelatedChan"].isMember("cameraSeq"))
                                    strcpy(ptr_curr->cameraSeq,values1["RelatedChanList"][j]["RelatedChan"]["cameraSeq"].asCString());
                                if(values1["RelatedChanList"][j]["RelatedChan"].isMember("linkageCameraName"))
                                    strcpy(ptr_curr->linkageCameraName,values1["RelatedChanList"][j]["RelatedChan"]["linkageCameraName"].asCString());
                                ptr_curr->relatedChan=values1["RelatedChanList"][j]["RelatedChan"]["relatedChan"].asInt();
                              //  printf("ptr_curr->linkageCameraName %s\n",ptr_curr->linkageCameraName);
                                j++;
                    
                                ptr_curr=ptr_curr->next;
                            }
                        }
                        if(values1.isMember("CrossZoneCfg")){
                            current->crossZone=new CrossZoneCfg();
                            current->crossZone->isAssociated=values1["CrossZoneCfg"]["isAssociated"].asInt();
                            current->crossZone->associateTime=values1["CrossZoneCfg"]["associateTime"].asInt();
                            size1=values1["CrossZoneCfg"]["linkageChannelID"].size();
                            if(size1!=0){
                       
                                int j=0;
                                while (j<size1){
                                    current->crossZone->linkageChannelID.push_back(values1["CrossZoneCfg"]["linkageChannelID"][j].asInt());
                                    j++;
                                }
                                
                                
                            }
                            size1=values1["CrossZoneCfg"]["associateZoneCfg"].size();
                            if(size1!=0){
                               
                                int j=0;
                                while (j<size1){
                                    current->crossZone->associateZoneCfg.push_back(values1["CrossZoneCfg"]["associateZoneCfg"][j].asInt());
                                    j++;
                                }
                              
                            }

                            size1=values1["CrossZoneCfg"]["supportLinkageChannelID"].size();
                            if(size1!=0){
                                
                                int j=0;
                                while(j<size1){
                                    current->crossZone->supportLinkageChannelID.push_back(values1["CrossZoneCfg"]["supportLinkageChannelID"][j].asInt());
                                
                                    j++;
                                }
                                
                            }
                            size1=values1["CrossZoneCfg"]["alreadyLinkageChannelID"].size();
                            if(size1!=0){
                               
                                int j=0;
                                while(j<size1){
                                    current->crossZone->alreadyLinkageChannelID.push_back(values1["CrossZoneCfg"]["alreadyLinkageChannelID"][j].asInt());
                                    j++;
                                }
                            }
                            size1=values1["CrossZoneCfg"]["alreadyAssociatedZone"].size();
                            if(size1!=0){
                               
                                int j=0;
                                while(j<size1){
                                    current->crossZone->alreadyAssociatedZone.push_back(values1["CrossZoneCfg"]["alreadyAssociatedZone"][j].asInt());
                                    j++;
                                }
                          
                            }
                            size1=values1["CrossZoneCfg"]["supportAssociatedZone"].size();
                            if(size1!=0){
                              
                                int j=0;
                                while(j<size1){
                                    current->crossZone->supportAssociatedZone.push_back(values1["CrossZoneCfg"]["supportAssociatedZone"][j].asInt());
                                    j++;
                                }
                                
                            }
                        }
                        if(values1.isMember("RelatedPIRCAM")){
                            current->relatedPIR=new RelatedPIRCAM();
                            if(values1["RelatedPIRCAM"].isMember("linkagePIRCAMName"))
                                strcpy(current->relatedPIR->linkagePIRCAMName,values1["RelatedPIRCAM"]["linkagePIRCAMName"].asCString());
                            size1=values1["RelatedPIRCAM"]["supportLinkageZones"].size();
                            if(size1!=0){
                               
                                int j=0;
                                while(j<size1){
                                    current->relatedPIR->supportLinkageZones.push_back(values1["RelatedPIRCAM"]["supportLinkageZones"][j].asInt());
                                    j++;
                                }
                                
                            }
                            size1=values1["RelatedPIRCAM"]["linkageZone"].size();
                            if(size1!=0){
                              
                                int j=0;
                                while(j<size1){
                                    current->relatedPIR->linkageZone.push_back(values1["RelatedPIRCAM"]["linkageZone"][j].asInt());     
                                    j++;
                                }
                               
                            }
                        }   
                        ///get detector info
                        /*current->detector=new DEV_DETECTOR();
                        DetectorType detectorType=stringToEnum(current->detectorType);
                        getDetectorParam(lLoginID,detectorType,current->zoneID,current->detector);*/

                    }
                    i++;
                    //printf("detector type: %s\n",current->detectorType);
                    //for (char c : current->zoneName) {std::cout << c;}
                    
                    
                    current=current->next;
                }
                return 1;
            }
        }
     }
     return 0;

}

//Set the parameters of a specific zone
/*void setZoneParam(const LONG lLoginID,const int id){
    if(getZoneConfigCap(lLoginID)){
        FILE *p_file=fopen("./json/JSON_Zone.txt","rb");
        fseek(p_file,0,SEEK_END);
        long size=ftell(p_file);
        fclose(p_file);
        char buffer[size];
         
        sprintf(buffer, "{\"Zone\":{\"id\": %d,\"zoneName\": \"zone radion test1\",\"zoneType\":\"Instant\",\
        \"detectorType\":\"magnetic_Contact\",\"stayAwayEnabled\":false,\"chimeEnabled\":false,\"silentEnabled\":false,\"chimeWarningType\":\"single\",\"timeout\":30,\"timeoutType\":\"tigger\",\"relateDetector\":true,\"RelatedChanList\":[{\"RelatedChan\":{\"relatedChan\":0,\"relator\":\"host\"}}],\"detectorSeq\":\"Q13885760\",\"linkageSubSystem\":[1],\"doubleKnockEnabled\":false,\"doubleKnockTime\":5,\"armNoBypassEnabled\":false,\"CrossZoneCfg\":{\"isAssociated\":false,\"associateTime\":1800},\"sirenDelayTime\":0,\"newKeyZoneTriggerTypeCfg\":\"zoneStatus\",\"zoneStatusCfg\":\"triggerArm\",\"RelatedPIRCAM\":{\"linkageZone\":[]}}}",id);
        printf("buff: %s\n",buffer); 
        string url="PUT /ISAPI/SecurityCP/Configuration/zones/"+to_string(id)+"?format=json";
        char *result=NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),buffer,"./json/JSON_ResponseStatus.txt");
         
    }

}*/

int getZoneParam(const LONG lLoginID,DEV_ZONE *zone_list){
    if(getZoneConfigCap(lLoginID)){
        
        string url="GET /ISAPI/SecurityCP/Configuration/zones/"+to_string(zone_list->zoneID)+"?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_ZonesCap.txt",ZONE_NUMBER,&msg);
        //printf("message\n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("Zone")){
                const Json::Value values1=root["Zone"];
                DEV_ZONE *current=zone_list;
                if(values1.isMember("zoneName"))
                    strcpy(current->zoneName,values1["zoneName"].asCString());
                if(values1.isMember("detectorType"))
                    strcpy(current->detectorType,values1["detectorType"].asCString());
                if(values1.isMember("zoneType"))
                    strcpy(current->zoneType,values1["zoneType"].asCString());
                if(values1.isMember("chimeWarningType"))
                    strcpy(current->chimeWarningType,values1["chimeWarningType"].asCString());
                if(values1.isMember("timeoutType"))
                    strcpy(current->timeoutType,values1["timeoutType"].asCString());
                if(values1.isMember("detectorSeq"))
                    strcpy(current->detectorSeq,values1["detectorSeq"].asCString());
                if(values1.isMember("newKeyZoneTriggerTypeCfg"))
                    strcpy(current->newKeyZoneTriggerTypeCfg,values1["newKeyZoneTriggerTypeCfg"].asCString());
                if(values1.isMember("zoneStatusCfg"))
                    strcpy(current->zoneStatusCfg,values1["zoneStatusCfg"].asCString());
                if(values1.isMember("armMode"))
                    strcpy(current->armMode,values1["armMode"].asCString());
                if(values1.isMember("zoneAttrib"))
                    strcpy(current->zoneAttrib,values1["zoneAttrib"].asCString());
                current->zoneID=values1["id"].asInt();
                current->subSystemNo=values1["subSystemNo"].asInt();
                current->enterDelay=values1["enterDelay"].asInt(); 
                current->exitDelay=values1["exitDelay"].asInt(); 
                current->stayArmDelayTime=values1["stayArmDelayTime"].asInt(); 
                current->sirenDelayTime=values1["sirenDelayTime"].asInt(); 
                current->stayAwayEnabled=values1["stayAwayEnabled"].asInt(); 
                current->chimeEnabled=values1["chimeEnabled"].asInt(); 
                current->silentEnabled=values1["silentEnabled"].asInt(); 
                current->timeout=values1["timeout"].asInt(); 
                current->relateDetector=values1["relateDetector"].asInt();   
                current->doubleKnockEnabled=values1["doubleKnockEnabled"].asInt(); 
                current->doubleKnockTime=values1["doubleKnockTime"].asInt(); 
                current->armNoBypassEnabled=values1["armNoBypassEnabled"].asInt(); 
                        current->reportSendDelayTime=values1["reportSendDelayTime"].asInt(); 
                        current->reportSendDelayTimeEnabled=values1["reportSendDelayTimeEnabled"].asInt();
                        current->finalDoorExitEnabled=values1["finalDoorExitEnabled"].asInt(); 
                        current->timeRestartEnabled=values1["timeRestartEnabled"].asInt(); 
                int size1;
                if(values1.isMember("linkageSubSystem")){
                size1=values1["linkageSubSystem"].size();
                int j=0;
                if(size1>0){

                    while(j<size1){
                        current->linkageSubSystem.push_back(values1["linkageSubSystem"][j].asInt());
                        //current->linkageSubSystem++;
                        //printf("zone linkage %d\n",current->linkageSubSystem[j]);
                        j++;
                    }
                }
                
            }
            if(values1.isMember("supportLinkageSubSystemList")){
                size1=values1["supportLinkageSubSystemList"].size();
                int j=0;

                if(size1>0){
                    
                    while(j<size1){
                        current->supportLinkageSubSystemList.push_back(values1["supportLinkageSubSystemList"][j].asInt());
                        
                        j++;

                    }
                    
                }
                
            }
            if(values1.isMember("RelatedChanList")){
                size1=values1["RelatedChanList"].size();
                
                current->relatedChan=new RelatedChan();
                struct RelatedChan *ptr_curr=current->relatedChan;
                struct RelatedChan *ptr_prev=current->relatedChan;
                int j=0;
                while(j<size1){
                    if(!ptr_curr){
                        struct RelatedChan *ptr1=new RelatedChan();
                        ptr_curr=ptr1;
                        ptr_prev->next=ptr_curr;
                        ptr_prev=ptr_curr;
                        

                    }
                    ptr_curr->relatedChan=values1["RelatedChanList"][j]["RelatedChan"]["relatedChan"].asInt();
                    if(values1["RelatedChanList"][j]["RelatedChan"].isMember("relator"))
                        strcpy(ptr_curr->relator,values1["RelatedChanList"][j]["RelatedChan"]["relator"].asCString());
                    if(values1["RelatedChanList"][j]["RelatedChan"].isMember("cameraSeq"))
                        strcpy(ptr_curr->cameraSeq,values1["RelatedChanList"][j]["RelatedChan"]["cameraSeq"].asCString());
                    if(values1["RelatedChanList"][j]["RelatedChan"].isMember("linkageCameraName"))
                        strcpy(ptr_curr->linkageCameraName,values1["RelatedChanList"][j]["RelatedChan"]["linkageCameraName"].asCString());
                    ptr_curr->relatedChan=values1["RelatedChanList"][j]["RelatedChan"]["relatedChan"].asInt();
                    j++;
                    ptr_curr=ptr_curr->next;
                }
            }
            if(values1.isMember("CrossZoneCfg")){
                current->crossZone=new CrossZoneCfg();
                current->crossZone->isAssociated=values1["CrossZoneCfg"]["isAssociated"].asInt();
                current->crossZone->associateTime=values1["CrossZoneCfg"]["associateTime"].asInt();
                size1=values1["CrossZoneCfg"]["linkageChannelID"].size();
                if(size1!=0){
            
                    int j=0;
                    while (j<size1){
                        current->crossZone->linkageChannelID.push_back(values1["CrossZoneCfg"]["linkageChannelID"][j].asInt());
                        j++;
                    }
                    
                    
                }
                size1=values1["CrossZoneCfg"]["associateZoneCfg"].size();
                if(size1!=0){
                    
                    int j=0;
                    while (j<size1){
                        current->crossZone->associateZoneCfg.push_back(values1["CrossZoneCfg"]["associateZoneCfg"][j].asInt());
                        j++;
                    }
                    
                }

                size1=values1["CrossZoneCfg"]["supportLinkageChannelID"].size();
                if(size1!=0){
                    
                    int j=0;
                    while(j<size1){
                        current->crossZone->supportLinkageChannelID.push_back(values1["CrossZoneCfg"]["supportLinkageChannelID"][j].asInt());
                    
                        j++;
                    }
                    
                }
                size1=values1["CrossZoneCfg"]["alreadyLinkageChannelID"].size();
                if(size1!=0){
                    
                    int j=0;
                    while(j<size1){
                        current->crossZone->alreadyLinkageChannelID.push_back(values1["CrossZoneCfg"]["alreadyLinkageChannelID"][j].asInt());
                        j++;
                    }
                }
                size1=values1["CrossZoneCfg"]["alreadyAssociatedZone"].size();
                if(size1!=0){
                    
                    int j=0;
                    while(j<size1){
                        current->crossZone->alreadyAssociatedZone.push_back(values1["CrossZoneCfg"]["alreadyAssociatedZone"][j].asInt());
                        j++;
                    }
                
                }
                size1=values1["CrossZoneCfg"]["supportAssociatedZone"].size();
                if(size1!=0){
                    
                    int j=0;
                    while(j<size1){
                        current->crossZone->supportAssociatedZone.push_back(values1["CrossZoneCfg"]["supportAssociatedZone"][j].asInt());
                        j++;
                    }
                    
                }
            }
            if(values1.isMember("RelatedPIRCAM")){
                current->relatedPIR=new RelatedPIRCAM();
                if(values1["RelatedPIRCAM"].isMember("linkagePIRCAMName"))
                    strcpy(current->relatedPIR->linkagePIRCAMName,values1["RelatedPIRCAM"]["linkagePIRCAMName"].asCString());
                size1=values1["RelatedPIRCAM"]["supportLinkageZones"].size();
                if(size1!=0){
                    
                    int j=0;
                    while(j<size1){
                        current->relatedPIR->supportLinkageZones.push_back(values1["RelatedPIRCAM"]["supportLinkageZones"][j].asInt());
                        j++;
                    }
                    
                }
                size1=values1["RelatedPIRCAM"]["linkageZone"].size();
                if(size1!=0){
                    
                    int j=0;
                    while(j<size1){
                        current->relatedPIR->linkageZone.push_back(values1["RelatedPIRCAM"]["linkageZone"][j].asInt());     
                        j++;
                    }
                    
                }
            }   
       
            return 1;
            }

        }
     

    }
    return 0;
}
int setZoneParam(const LONG lLoginID,DEV_ZONE *zone,char *resp){
    if(getZoneConfigCap(lLoginID)){
        string url="PUT /ISAPI/SecurityCP/Configuration/zones/"+to_string(zone->zoneID)+"?format=json";
        Json::Value root;
        //Json::Value values=root["Manage"];
        root["Zone"]["id"]=zone->zoneID;
        root["Zone"]["zoneName"]=zone->zoneName;
        root["Zone"]["zoneType"]=zone->zoneType;
        root["Zone"]["sirenDelayTime"]=zone->sirenDelayTime;
        root["Zone"]["detectorSeq"]=zone->detectorSeq;
        root["Zone"]["relateDetector"]=intToBool(zone->relateDetector);
        int size=zone->linkageSubSystem.size();
        if ( size== 0) {
        root["Zone"]["linkageSubSystem"] = Json::Value(Json::arrayValue);
        } else {
        int j=0;
        while(j<size){
            root["Zone"]["linkageSubSystem"][j]=zone->linkageSubSystem[j];
            j++;
        }
        }
        if(string(zone->zoneType)=="Instant"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
            root["Zone"]["chimeEnabled"]=intToBool(zone->chimeEnabled);
            root["Zone"]["chimeWarningType"]=zone->chimeWarningType;
            root["Zone"]["stayAwayEnabled"]=intToBool(zone->stayAwayEnabled);
            root["Zone"]["doubleKnockEnabled"]=intToBool(zone->doubleKnockEnabled);
            root["Zone"]["doubleKnockTime"]=zone->doubleKnockTime;
            if(zone->crossZone){
            root["Zone"]["CrossZoneCfg"]["isAssociated"]=intToBool(zone->crossZone->isAssociated);
            size=zone->crossZone->associateZoneCfg.size();
            if (size == 0) {
                root["Zone"]["CrossZoneCfg"]["associateZoneCfg"] = Json::Value(Json::arrayValue);
            } else {
            int j=0;
            while(j<size){
                root["Zone"]["CrossZoneCfg"]["associateZoneCfg"][j]=zone->crossZone->associateZoneCfg[j];
                j++;
            }
            }
            size=zone->crossZone->linkageChannelID.size();
            if (size == 0) {
                root["Zone"]["CrossZoneCfg"]["linkageChannelID"] = Json::Value(Json::arrayValue);
            } else {
            int j=0;
            while(j<size){
                root["Zone"]["CrossZoneCfg"]["linkageChannelID"][j]=zone->crossZone->linkageChannelID[j];
                j++;
            }
            }
            root["Zone"]["CrossZoneCfg"]["associateTime"]=zone->crossZone->associateTime;
            }
            root["Zone"]["armNoBypassEnabled"]=intToBool(zone->armNoBypassEnabled);
        }
        else if(string(zone->zoneType)=="Delay"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
            root["Zone"]["chimeEnabled"]=intToBool(zone->chimeEnabled);
            root["Zone"]["chimeWarningType"]=zone->chimeWarningType;
            root["Zone"]["stayAwayEnabled"]=intToBool(zone->stayAwayEnabled);
            root["Zone"]["enterDelay"]=zone->enterDelay;
            root["Zone"]["exitDelay"]=zone->exitDelay;
            root["Zone"]["stayArmDelayTime"]=zone->stayArmDelayTime;
            if(zone->crossZone){
            root["Zone"]["CrossZoneCfg"]["isAssociated"]=intToBool(zone->crossZone->isAssociated);
            size=zone->crossZone->associateZoneCfg.size();
            if (size == 0) {
                root["Zone"]["CrossZoneCfg"]["associateZoneCfg"] = Json::Value(Json::arrayValue);
            } else {
            int j=0;
            while(j<size){
                root["Zone"]["CrossZoneCfg"]["associateZoneCfg"][j]=zone->crossZone->associateZoneCfg[j];
                j++;
            }
            }
            size=zone->crossZone->linkageChannelID.size();
            if (size == 0) {
                root["Zone"]["CrossZoneCfg"]["linkageChannelID"] = Json::Value(Json::arrayValue);
            } else {
            int j=0;
            while(j<size){
                root["Zone"]["CrossZoneCfg"]["linkageChannelID"][j]=zone->crossZone->linkageChannelID[j];
                j++;
            }
            }
            root["Zone"]["CrossZoneCfg"]["associateTime"]=zone->crossZone->associateTime;
            }
            
            root["Zone"]["finalDoorExitEnabled"]=intToBool(zone->finalDoorExitEnabled);
            root["Zone"]["timeRestartEnabled"]=intToBool(zone->timeRestartEnabled);
            root["Zone"]["reportSendDelayTimeEnabled"]=intToBool(zone->reportSendDelayTimeEnabled);
            root["Zone"]["reportSendDelayTime"]=zone->reportSendDelayTime;

        }
        else if(string(zone->zoneType)=="Follow"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
            root["Zone"]["chimeEnabled"]=intToBool(zone->chimeEnabled);
            root["Zone"]["chimeWarningType"]=zone->chimeWarningType;
            root["Zone"]["stayAwayEnabled"]=intToBool(zone->stayAwayEnabled);
        }
        else if(string(zone->zoneType)=="24h"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
            root["Zone"]["doubleKnockEnabled"]=intToBool(zone->doubleKnockEnabled);
            root["Zone"]["doubleKnockTime"]=zone->doubleKnockTime;
            if(zone->crossZone){
            root["Zone"]["CrossZoneCfg"]["isAssociated"]=intToBool(zone->crossZone->isAssociated);
            size=zone->crossZone->associateZoneCfg.size();
            if (size == 0) {
                root["Zone"]["CrossZoneCfg"]["associateZoneCfg"] = Json::Value(Json::arrayValue);
            } else {
            int j=0;
            while(j<size){
                root["Zone"]["CrossZoneCfg"]["associateZoneCfg"][j]=zone->crossZone->associateZoneCfg[j];
                j++;
            }
            }
            size=zone->crossZone->linkageChannelID.size();
            if (size == 0) {
                root["Zone"]["CrossZoneCfg"]["linkageChannelID"] = Json::Value(Json::arrayValue);
            } else {
            int j=0;
            while(j<size){
                root["Zone"]["CrossZoneCfg"]["linkageChannelID"][j]=zone->crossZone->linkageChannelID[j];
                j++;
            }
            }
            root["Zone"]["CrossZoneCfg"]["associateTime"]=zone->crossZone->associateTime;
            }
        }
        else if(string(zone->zoneType)=="Emergency"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
        }
        else if(string(zone->zoneType)=="Fire"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
        }
        else if(string(zone->zoneType)=="Gas"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
        }
        else if(string(zone->zoneType)=="Medical"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
        }
        else if(string(zone->zoneType)=="Timeout"){
            root["Zone"]["timeoutType"]=zone->timeoutType;
            root["Zone"]["timeout"]=zone->timeout;
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
            if(zone->crossZone){
            root["Zone"]["CrossZoneCfg"]["isAssociated"]=intToBool(zone->crossZone->isAssociated);
            size=zone->crossZone->associateZoneCfg.size();
            if (size == 0) {
                root["Zone"]["CrossZoneCfg"]["associateZoneCfg"] = Json::Value(Json::arrayValue);
            } else {
            int j=0;
            while(j<size){
                root["Zone"]["CrossZoneCfg"]["associateZoneCfg"][j]=zone->crossZone->associateZoneCfg[j];
                j++;
            }
            }
            size=zone->crossZone->linkageChannelID.size();
            if (size == 0) {
                root["Zone"]["CrossZoneCfg"]["linkageChannelID"] = Json::Value(Json::arrayValue);
            } else {
            int j=0;
            while(j<size){
                root["Zone"]["CrossZoneCfg"]["linkageChannelID"][j]=zone->crossZone->linkageChannelID[j];
                j++;
            }
            }
            root["Zone"]["CrossZoneCfg"]["associateTime"]=zone->crossZone->associateTime;
            }
        }   
        else if(string(zone->zoneType)=="Key"){
            root["Zone"]["silentEnabled"]=intToBool(zone->silentEnabled);
            root["Zone"]["newKeyZoneTriggerTypeCfg"]=zone->newKeyZoneTriggerTypeCfg;
            root["Zone"]["zoneStatusCfg"]=zone->zoneStatusCfg;
        }
        else if(string(zone->zoneType)=="Non-Alarm"){
            root["Zone"]["chimeEnabled"]=intToBool(zone->chimeEnabled);
            root["Zone"]["chimeWarningType"]=zone->chimeWarningType;
        }
        root["Zone"]["armMode"]=zone->armMode;
       // root["Zone"]["zoneAttrib"]=zone->zoneAttrib;
        
        if(zone->relatedChan){
            root["Zone"]["RelatedChanList"][0]["RelatedChan"]["relatedChan"]=zone->relatedChan->relatedChan;
            root["Zone"]["RelatedChanList"][0]["RelatedChan"]["relator"]=zone->relatedChan->relator;
        }
        
        if(zone->relatedPIR){
            if(zone->relatedPIR->linkageZone.size()==0){
                root["Zone"]["RelatedPIRCAM"]["linkageZone"] = Json::Value(Json::arrayValue);
            }
            else{
                root["Zone"]["RelatedPIRCAM"]["linkageZone"][0]=zone->relatedPIR->linkageZone[0];
            }
        }
       string input=root.toStyledString();
       string input1="{\
    \"Zone\": {\
        \"id\": 0,\
        \"zoneName\": \"zone radio 1\",\
        \"zoneType\": \"Follow\",\
        \"stayAwayEnabled\": true,\
        \"chimeEnabled\": true,\
        \"silentEnabled\": false,\
        \"chimeWarningType\": \"single\",\
        \"timeout\": 30,\
        \"timeoutType\": \"recover\",\
        \"relateDetector\": true,\
        \"RelatedChanList\": [\
            {\
                \"RelatedChan\": {\
                    \"relatedChan\": 0,\
                    \"relator\": \"host\"\
                }\
            }\
        ],\
        \"detectorSeq\": \"Q15148942\",\
        \"linkageSubSystem\": [\
            1\
        ],\
        \"sirenDelayTime\": 0,\
        \"newKeyZoneTriggerTypeCfg\": \"zoneStatus\",\
        \"zoneStatusCfg\": \"triggerArm\"\
    }}";
    //input="{\"Zone\":{\"id\":0,\"zoneName\":\"zone radio 1\",\"zoneType\":\"Follow\",\"detectorType\":\"pircam\",\"stayAwayEnabled\":true,\"chimeEnabled\":true,\"silentEnabled\":false,\"chimeWarningType\":\"single\",\"timeout\":30,\"timeoutType\":\"recover\",\"relateDetector\":true,\"RelatedChanList\":[{\"RelatedChan\":{\"relatedChan\":0,\"relator\":\"host\"}}],\"detectorSeq\":\"Q15148942\",\"linkageSubSystem\":[1],\"sirenDelayTime\":0,\"newKeyZoneTriggerTypeCfg\":\"zoneStatus\",\"zoneStatusCfg\":\"triggerArm\"}} ";
        char *msg=nullptr;
        //printf("zone %s\n",input.c_str());
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        return getJsonResponse(msg,resp);
    }
    return 0;
}
//add zone and detector
int addZone(const LONG lLoginID,DEV_ZONE *zone,char *resp){
    if(getZoneConfigCap(lLoginID)){     
  /** string url="GET /ISAPI/SecurityCP/Configuration/zones/mode/capabilities?format=json";
    char *msg1=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_ZonesCap.txt",ZONE_NUMBER,&msg1);
    //printf("message\n%s\n",msg1);*/
    string url="PUT /ISAPI/SecurityCP/Configuration/zones/mode?format=json";
    Json::Value root;
    root["ZoneMode"]["mode"]="enter";  
    root["ZoneMode"]["sequence"]=zone->detectorSeq;
    root["ZoneMode"]["deviceType"]=zone->detectorType; 
    string input=root.toStyledString();
    //printf("ssstring %s\n",input.c_str());
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    if(getJsonResponse(msg,resp)){
        url="GET /ISAPI/SecurityCP/Configuration/zones/currentAddAsyn?format=json";
        int test=false;
        Json::Reader parser;
        Json::Value root1;
        bool bIsParsed;
        const Json::Value values;
        string status;
        while(!test){
            if(msg) delete[] msg;
            if(!NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_List_SubSys.txt",ZONE_NUMBER,&msg)) return 0;
            bIsParsed=parser.parse(msg,root1);
          //  printf("msgggggggg \n%s\n",msg);
            if(!bIsParsed) return 0;
            if(!root1.isMember("Zone")) return 0;
            const Json::Value values=root1["Zone"];
            status=values["status"].asCString();
            if(status!="processing"){
                zone->zoneID=values["id"].asInt();
                test=true;
            } 
            
  
        }
        
        if(status=="success"){
            
            return 1;
        }
        strcpy(resp,status.c_str());
    }

    }
    return 0;
}
int getZonCount(const LONG lLoginID){
    if(getZoneConfigCap(lLoginID)){ 
        char url[]="GET /ISAPI/SecurityCP/Configuration/zones?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt",ZONE_NUMBER,&msg);
        //printf("message\n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("List")){
                const Json::Value values=root["List"];
                return values.size();
            }
        }
    }
    return -1;
}
int zoneBypass(const LONG lLoginID,const int zoneID,const int cmd,char *resp){
    string url="";
    if(cmd==1)
        url="PUT /ISAPI/SecurityCP/control/bypassRecover/"+to_string(zoneID)+"?format=json";
    else    
        url="PUT /ISAPI/SecurityCP/control/bypass/"+to_string(zoneID)+"?format=json";
    char *msg=nullptr;
    char buffer[]="";
    //printf("zone %s\n",input.c_str());
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),buffer,"./json/JSON_ResponseStatus.txt",&msg);
    return getJsonResponse(msg,resp);
}
int getAllZoneStatus(const LONG lLoginID,DEV_ZONE_STATUS *zone_status){
    char url[]="GET /ISAPI/SecurityCP/status/zones?format=json";
    char *msg=nullptr;
    int max_zone=getMaxOf(lLoginID,"wirelessZoneNum");

    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt",2*max_zone,&msg);
    if(msg){
        //printf("msg \n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("ZoneList")){
                const Json::Value values=root["ZoneList"];
                int size=values.size();
                if(size==0) return 1;
                
                int i=0;
                
                DEV_ZONE_STATUS *current,*previous;
                current=zone_status;
                previous=zone_status;
                //printf("size %d\n",values.size());
                while(i<size){
                    if(!current){
                        DEV_ZONE_STATUS *newZone = new DEV_ZONE_STATUS();
                        current=newZone;
                        previous->next=current;
                        previous=current;
                     }
                    if(values[i].isMember("Zone")){
                        const Json::Value values1=values[i]["Zone"];
                        current->zoneID=values1["id"].asInt();
                        current->subSystemNo=values1["subSystemNo"].asInt();
                        current->magnetOpenStatus=values1["magnetOpenStatus"].asInt();
                        current->tamperEvident=values1["tamperEvident"].asInt();
                        current->shielded=values1["shielded"].asInt();
                        current->bypassed=values1["bypassed"].asInt();
                        current->armed=values1["armed"].asInt();
                        current->isArming=values1["isArming"].asInt();
                        current->alarm=values1["alarm"].asInt();
                        current->chargeValue=values1["chargeValue"].asInt();
                        current->signal=values1["signal"].asInt();
                        current->temperature=values1["temperature"].asInt();
                        current->stayAway=values1["stayAway"].asInt();
                        current->isViaRepeater=values1["isViaRepeater"].asInt();
                        current->isSupportAddType=values1["isSupportAddType"].asInt();
                        current->deviceNo=values1["deviceNo"].asInt();
                        current->abnormalOrNot=values1["abnormalOrNot"].asInt();
                        if(values1.isMember("status"))
                            strcpy(current->status,values1["status"].asCString());
                        if(values1.isMember("charge"))
                            strcpy(current->charge,values1["charge"].asCString());
                        if(values1.isMember("model"))
                            strcpy(current->model,values1["model"].asCString());
                        if(values1.isMember("version"))
                            strcpy(current->version,values1["version"].asCString());
                        if(values1.isMember("name"))
                            strcpy(current->zoneName,values1["name"].asCString());
                    }
                    current=current->next;
                    i++;
                }
                return 1;
            }
        }
    }
    return 0;
}
int getZoneStatus(const LONG lLoginID,DEV_ZONE_STATUS *zone_status){
    char url[]="GET /ISAPI/SecurityCP/status/zones?format=json";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_ZonesCap.txt",ZONE_NUMBER,&msg);

    if(msg){
        //printf("msg \n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            if(root.isMember("ZoneList")){
                const Json::Value values=root["ZoneList"];
                int size=values.size();
                if(size==0) return 1;
                
                int i=0;
                
                DEV_ZONE_STATUS *current;
                
                //printf("size %d\n",values.size());
                while(i<size){
                    if(values[i].isMember("Zone")){
                        const Json::Value values1=values[i]["Zone"];
                        if(values1["id"].asInt()==zone_status->zoneID){
                            
                           
                            current=zone_status;
                            current->zoneID=values1["id"].asInt();
                            current->magnetOpenStatus=values1["magnetOpenStatus"].asInt();
                            current->tamperEvident=values1["tamperEvident"].asInt();
                            current->shielded=values1["shielded"].asInt();
                            current->bypassed=values1["bypassed"].asInt();
                            current->armed=values1["armed"].asInt();
                            current->isArming=values1["isArming"].asInt();
                            current->alarm=values1["alarm"].asInt();
                            current->chargeValue=values1["chargeValue"].asInt();
                            current->signal=values1["signal"].asInt();
                            current->temperature=values1["temperature"].asInt();
                            current->stayAway=values1["stayAway"].asInt();
                            current->isViaRepeater=values1["isViaRepeater"].asInt();
                            current->isSupportAddType=values1["isSupportAddType"].asInt();
                            current->deviceNo=values1["deviceNo"].asInt();
                            current->abnormalOrNot=values1["abnormalOrNot"].asInt();
                            if(values1.isMember("status"))
                                strcpy(current->status,values1["status"].asCString());
                            if(values1.isMember("charge"))
                                strcpy(current->charge,values1["charge"].asCString());
                            if(values1.isMember("model"))
                                strcpy(current->model,values1["model"].asCString());
                            if(values1.isMember("version"))
                                strcpy(current->version,values1["version"].asCString());
                            
    
                            return 1;
                        }
                    }

                    i++;
                }
                
            }

        }
    }
    return 0;
}
/*{"Zone":{"id":0,"zoneName":"zone radio test","zoneType":"Instant","detectorType":"magnetic_Contact","stayAwayEnabled":false,"chimeEnabled":false,"silentEnabled":false,"chimeWarningType":"single","timeout":30,"timeoutType":"tigger","relateDetector":true,"RelatedChanList":[{"RelatedChan":{"relatedChan":0,"relator":"host"}}],"detectorSeq":"Q13885760","linkageSubSystem":[1],"doubleKnockEnabled":false,"doubleKnockTime":5,"armNoBypassEnabled":false,"CrossZoneCfg":{"isAssociated":false,"associateTime":1800},"sirenDelayTime":0,"newKeyZoneTriggerTypeCfg":"zoneStatus","zoneStatusCfg":"triggerArm","RelatedPIRCAM":{"linkageZone":[]}}}: */
//Get configuration capability of detector
bool getDetectorConfigCap(const LONG lLoginID, DetectorType det){
    switch (det)
    {
        case DetectorType::magnetic_Contact:{
            //Composite Magnetic Contact Detector
            char url[]="GET /ISAPI/SecurityCP/Configuration/magnetic_Contact/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ManageCap.txt")) return true;
            
        }
        case DetectorType::slimMagneticContact:{
            //Slim Magnetic Contact Detector
            char url[]="GET /ISAPI/SecurityCP/Configuration/slimMagneticContact/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ManageCap.txt")) return true;
            
        }
        case DetectorType::passiveInfraredDetector:{
            //PIR (Passive Infrared) Detector
            char url[]="GET /ISAPI/SecurityCP/Configuration/passiveInfraredDetector/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ManageCap.txt")) return true;
            break;
            
        }
        case DetectorType::curtainInfraredDetector:{
            //Curtain PIR (Passive Infrared) Detector
            char url[]="GET /ISAPI/SecurityCP/Configuration/curtainInfraredDetector/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ManageCap.txt")) return true;
            break;
            
        }
        case DetectorType::indoorDualTechnologyDetector:{
            //Indoor Dual-Technology Detector
            char url[]="GET /ISAPI/SecurityCP/Configuration/indoorDualTechnologyDetector/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ManageCap.txt")) return true;
            break;
            
        }
        case DetectorType::glassBreakDetector:{
            //Composite PIR (Passive Infrared) Glass-Break Detector
            char url[]="GET /ISAPI/SecurityCP/Configuration/glassBreakDetector/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ManageCap.txt")) return true;
            break;
            
        }
        case DetectorType::pircam:{
            //Pircam
            char url[]="GET /ISAPI/SecurityCP/Configuration/pircam/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ManageCap.txt")) return true;
            break;
        }
        case DetectorType::panicButton:{
            //panicButton
            char *msg;
            char url[]="GET /ISAPI/SecurityCP/Configuration/panicButton/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_ManageCap.txt",4,&msg)) return true;//printf("panic---------\n%s\n",msg);
            break;
        }
        case DetectorType::wirelessSmokeDetector:{
            //wirelessSmokeDetector
            char *msg;
            char url[]="GET /ISAPI/SecurityCP/Configuration/wirelessSmokeDetector/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_ManageCap.txt",4,&msg)) return true; //printf("smoke---------\n%s\n",msg);
            break;
        }
        case DetectorType::magnetShockDetector:{
            //magnetShockDetector
            char *msg;
            char url[]="GET /ISAPI/SecurityCP/Configuration/magnetShockDetector/capabilities?format=json";
            if(NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_ManageCap.txt",4,&msg)) return true; //printf("shock---------\n%s\n",msg);
            break;
        }
            
        
    }
    return false;

}

//Get parameters of the detector of a specific zone
int getDetectorParam(const LONG lLoginID,DEV_DETECTOR *detector){
    if(getZoneConfigCap(lLoginID) && getDetectorConfigCap(lLoginID,detector->detectorType)){
        Json::Reader parser;
        Json::Value root;
        char *msg=nullptr;
        string url="GET /ISAPI/SecurityCP/Configuration/"+enumeToString(detector->detectorType)+"/zone/"+to_string(detector->zoneID)+"?format=json";
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_ZonesCap.txt",4,&msg);
       // //printf("message\n%s\n",msg);
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
        switch (detector->detectorType){
            case DetectorType::magnetic_Contact:{
                if(root.isMember("MagneticContact")){
                const Json::Value values=root["MagneticContact"];
                detector->LEDEnabled=values["LEDEnabled"].asInt();
                detector->heartBeatInterval=values["heartBeatInterval"].asInt();
                detector->magneticEnabled=values["magneticEnabled"].asInt();
                detector->exCommPacketLoss=values["exCommPacketLoss"].asInt();
                if(values.isMember("magneticType")) strcpy(detector->magneticType,values["magneticType"].asCString());
                int size=values["InputList"].size();
                if(size>0){
                    detector->inputList=new Input();
                    Input *current=detector->inputList;
                    Input *prev=detector->inputList;
                    int i=0;
                    while(i<size){
                        if(!current){
                            Input *new_p=new Input();
                            current=new_p;
                            prev->next=current;
                            prev=new_p;
                        }
                        current->enabled=values["InputList"][i]["Input"]["enabled"].asInt();
                        current->id=values["InputList"][i]["Input"]["id"].asInt();
                        current->pulseNum=values["InputList"][i]["Input"]["pulseNum"].asInt();
                        current->timmeout=values["InputList"][i]["Input"]["timeout"].asInt();
                        if(values["InputList"][i]["Input"].isMember("inputZoneID")) current->zoneID=values["InputList"][i]["Input"]["inputZoneID"].asInt();
                        if(values["InputList"][i]["Input"].isMember("mode")) strcpy(current->mode,values["InputList"][i]["Input"]["mode"].asCString());
                        i++;
                        current=current->next;
                    }
                }
                return 1;
                }
                break;
            }
            case DetectorType::slimMagneticContact:{
                //Slim Magnetic Contact Detector
               
                break;
            }
            case DetectorType::passiveInfraredDetector:{
                //PIR (Passive Infrared) Detector
                if(root.isMember("PassiveInfraredDetector")){
                const Json::Value values=root["PassiveInfraredDetector"];
                detector->LEDEnabled=values["LEDEnabled"].asInt();
                detector->heartBeatInterval=values["heartBeatInterval"].asInt();
                detector->exCommPacketLoss=values["exCommPacketLoss"].asInt();
                detector->triggerNumLimited=values["triggerNumLimited"].asInt();
                if(values.isMember("sensitivityLevel")) 
                    strcpy(detector->sensitivityLevel,values["sensitivityLevel"].asCString());
                int size=values["supportAssociatedRelay"].size();
                int i=0;
                while(i<size){
                    detector->supportAssociatedRelay.push_back(values["supportAssociatedRelay"].asInt());
                    i++;
                }
                size=values["associateRelayCfg"].size();
                i=0;
                while(i<size){
                    detector->associateRelayCfg.push_back(values["associateRelayCfg"].asInt());
                    i++;
                }
                return 1;
                }
                break;
            }
            case DetectorType::curtainInfraredDetector:{
                //Curtain PIR (Passive Infrared) Detector
               
                break;
            }
            case DetectorType::indoorDualTechnologyDetector:{
                //Indoor Dual-Technology Detector
           
                break;
            }
            case DetectorType::glassBreakDetector:{
                //Composite PIR (Passive Infrared) Glass-Break Detector
               break;
                
            }
            case DetectorType::pircam:{
                //Pircam
                if(root.isMember("pircam")){
                const Json::Value values=root["pircam"];
                detector->LEDEnabled=values["LEDEnable"].asInt();
                detector->heartBeatInterval=values["heartBeatInterval"].asInt();
                detector->triggerNum=values["triggerNum"].asInt();
                detector->picNum=values["picNum"].asInt();
                detector->triggerTime=values["triggerTime"].asInt();
                if(values.isMember("picColorResolution")) 
                    strcpy(detector->picColorResolution,values["picColorResolution"].asCString());
                if(values.isMember("sensitivityLevel")) 
                    strcpy(detector->sensitivityLevel,values["sensitivityLevel"].asCString());
                return 1;
                }
                break;
            }
            case DetectorType::panicButton :{
                //panic buttin
                if(root.isMember("PanicButton")){
                const Json::Value values=root["PanicButton"];
                detector->LEDEnabled=values["LEDEnabled"].asInt();
                detector->pollingOptionEnable=values["pollingOptionEnable"].asInt();
                detector->heartBeatInterval=values["heartBeatInterval"].asInt();
                detector->exCommPacketLoss=values["exCommPacketLoss"].asInt();
                if(values.isMember("panicButtonType")) 
                    strcpy(detector->panicButtonType,values["panicButtonType"].asCString());
                if(values.isMember("workMode")) 
                    strcpy(detector->workMode,values["workMode"].asCString());
                if(values.isMember("triggerMode")) 
                    strcpy(detector->triggerMode,values["triggerMode"][0].asCString());
                int size1;
                if(values.isMember("associateRelayCfg")){
                size1=values["associateRelayCfg"].size();
                int j=0;
                if(size1>0){

                    while(j<size1){
                        detector->associateRelayCfg.push_back(values["associateRelayCfg"][j].asInt());
                        //current->linkageSubSystem++;
                        //printf("zone linkage %d\n",current->linkageSubSystem[j]);
                        j++;
                    }
                }
                
                }
                if(values.isMember("supportAssociatedRelay")){
                size1=values["supportAssociatedRelay"].size();
                int j=0;
                if(size1>0){

                    while(j<size1){
                        detector->supportAssociatedRelay.push_back(values["supportAssociatedRelay"][j].asInt());
                        //current->linkageSubSystem++;
                        //printf("zone linkage %d\n",current->linkageSubSystem[j]);
                        j++;
                    }
                }
                
                }
                return 1;
                }
                break;
                
            }
            case DetectorType::wirelessSmokeDetector :{
                //smoke detector
                break;
            }
            case DetectorType::magnetShockDetector :{
                //Composite PIR (Passive Infrared) Glass-Break Detector
                if(root.isMember("MagnetShockDetector")){
                const Json::Value values=root["MagnetShockDetector"];
                detector->LEDEnabled=values["LEDEnabled"].asInt();
                detector->heartBeatInterval=values["heartBeatInterval"].asInt();
                detector->magneticEnabled=values["magneticEnabled"].asInt();
                detector->shockDetectionEnabled=values["shockDetectionEnabled"].asInt();
                detector->tiltDetectionEnabled=values["tiltDetectionEnabled"].asInt();
                detector->tiltAngle=values["tiltAngle"].asInt();
                detector->exCommPacketLoss=values["exCommPacketLoss"].asInt();
                detector->sameTriggeredTimeInterva=values["sameTriggeredTimeInterval"].asInt();
                if(values.isMember("shockSensitivityLevel"))
                    strcpy(detector->sensitivityLevel,values["shockSensitivityLevel"].asCString());
                if(values.isMember("alarmLogic"))
                    strcpy(detector->alarmLogic,values["alarmLogic"].asCString());
                if(values.isMember("magneticType")) strcpy(detector->magneticType,values["magneticType"].asCString());
                int size=values["InputList"].size();
                if(size>0){
                    detector->inputList=new Input();
                    Input *current=detector->inputList;
                    Input *prev=detector->inputList;
                    int i=0;
                    while(i<size){
                        if(!current){
                            Input *new_p=new Input();
                            current=new_p;
                            prev->next=current;
                            prev=new_p;
                        }
                        current->enabled=values["InputList"][i]["Input"]["enabled"].asInt();
                        current->id=values["InputList"][i]["Input"]["id"].asInt();
                        current->pulseNum=values["InputList"][i]["Input"]["pulseNum"].asInt();
                        current->timmeout=values["InputList"][i]["Input"]["timeout"].asInt();
                        if(values["InputList"][i]["Input"].isMember("inputZoneID")) current->zoneID=values["InputList"][i]["Input"]["inputZoneID"].asInt();
                        if(values["InputList"][i]["Input"].isMember("mode")) strcpy(current->mode,values["InputList"][i]["Input"]["mode"].asCString());
                        i++;
                        current=current->next;
                    }
                }
                return 1;
                }
                break;
            }
                
            
        }
        }
    }
    return 0;
}
//Get parameters of the detector of a specific zone
int setDetectorParam(const LONG lLoginID,DEV_DETECTOR *det,char *resp){
    if(getZoneConfigCap(lLoginID) && getDetectorConfigCap(lLoginID,det->detectorType)){
        Json::Value root;
        string url="PUT /ISAPI/SecurityCP/Configuration/"+enumeToString(det->detectorType)+"/zone/"+to_string(det->zoneID)+"?format=json";
        switch (det->detectorType){
            case DetectorType::magnetic_Contact:{
                root["MagneticContact"]["LEDEnabled"]=intToBool(det->LEDEnabled);
                root["MagneticContact"]["heartBeatInterval"]=det->heartBeatInterval;
                root["MagneticContact"]["exCommPacketLoss"]=det->exCommPacketLoss;
                root["MagneticContact"]["magneticEnabled"]=intToBool(det->magneticEnabled);
                if(det->inputList){
                    root["MagneticContact"]["InputList"][0]["Input"]["id"]=det->inputList->id;
                    root["MagneticContact"]["InputList"][0]["Input"]["enabled"]=intToBool(det->inputList->enabled);
                    root["MagneticContact"]["InputList"][0]["Input"]["pulseNum"]=det->inputList->pulseNum;
                    root["MagneticContact"]["InputList"][0]["Input"]["timeout"]=det->inputList->timmeout;
                    root["MagneticContact"]["InputList"][0]["Input"]["mode"]=det->inputList->mode;
                }
                break;
            }
            case DetectorType::slimMagneticContact:{
                //Slim Magnetic Contact Detector
                
                //relay
                break;
            }
            case DetectorType::passiveInfraredDetector:{
                //PIR (Passive Infrared) Detector
                root["PassiveInfraredDetector"]["LEDEnabled"]=intToBool(det->LEDEnabled);
                root["PassiveInfraredDetector"]["heartBeatInterval"]=det->heartBeatInterval;
                root["PassiveInfraredDetector"]["exCommPacketLoss"]=det->exCommPacketLoss;
                root["PassiveInfraredDetector"]["triggerNumLimited"]=det->triggerNumLimited;
                root["PassiveInfraredDetector"]["sensitivityLevel"]=det->sensitivityLevel;
                break;
            }
            case DetectorType::curtainInfraredDetector:{
                //Curtain PIR (Passive Infrared) Detector
               
                break;
            }
            case DetectorType::indoorDualTechnologyDetector:{
                //Indoor Dual-Technology Detector
           
                break;
            }
            case DetectorType::glassBreakDetector:{
                //Composite PIR (Passive Infrared) Glass-Break Detector
               break;
                
            }
            case DetectorType::pircam:{
                //Pircam
                root["pircam"]["LEDEnable"]=intToBool(det->LEDEnabled);
                root["pircam"]["heartBeatInterval"]=det->heartBeatInterval;
                root["pircam"]["triggerNum"]=det->triggerNum;
                root["pircam"]["picNum"]=det->picNum;
                root["pircam"]["triggerTime"]=det->triggerTime;
                root["pircam"]["picColorResolution"]=det->picColorResolution;
                root["pircam"]["sensitivityLevel"]=det->sensitivityLevel;
                break;
            }
            case DetectorType::panicButton :{
               // root["PanicButton"]["LEDEnabled"]=intToBool(det->LEDEnabled);
                root["PanicButton"]["pollingOptionEnable"]=intToBool(det->pollingOptionEnable);
                root["PanicButton"]["heartBeatInterval"]=det->heartBeatInterval;
                root["PanicButton"]["exCommPacketLoss"]=det->exCommPacketLoss;
                root["PanicButton"]["panicButtonType"]=det->panicButtonType;
                root["PanicButton"]["workMode"]=det->workMode;
                root["PanicButton"]["triggerMode"][0]=det->triggerMode;
                int size=det->associateRelayCfg.size();
                if ( size== 0) {
                root["PanicButton"]["associateRelayCfg"] = Json::Value(Json::arrayValue);
                } else {
                int j=0;
                while(j<size){
                    root["PanicButton"]["associateRelayCfg"][j]=det->associateRelayCfg[j];
                    j++;
                }
                }
                break;
                
            }
            case DetectorType::wirelessSmokeDetector :{
                //smoke detector
                break;
            }
            case DetectorType::magnetShockDetector :{
                //Composite PIR (Passive Infrared) Glass-Break Detector
                root["MagnetShockDetector"]["LEDEnabled"]=intToBool(det->LEDEnabled);
                root["MagnetShockDetector"]["heartBeatInterval"]=det->heartBeatInterval;
                root["MagnetShockDetector"]["exCommPacketLoss"]=det->exCommPacketLoss;
                root["MagnetShockDetector"]["magneticEnabled"]=intToBool(det->magneticEnabled);
                root["MagnetShockDetector"]["shockDetectionEnabled"]=intToBool(det->shockDetectionEnabled);
                root["MagnetShockDetector"]["shockSensitivityLevel"]=det->sensitivityLevel;
                root["MagnetShockDetector"]["tiltDetectionEnabled"]=intToBool(det->tiltDetectionEnabled);
                root["MagnetShockDetector"]["tiltAngle"]=det->tiltAngle;
                root["MagnetShockDetector"]["alarmLogic"]=det->alarmLogic;
                root["MagnetShockDetector"]["sameTriggeredTimeInterval"]=det->sameTriggeredTimeInterva;
                if(det->inputList){
                    root["MagnetShockDetector"]["InputList"][0]["Input"]["id"]=det->inputList->id;
                    root["MagnetShockDetector"]["InputList"][0]["Input"]["enabled"]=intToBool(det->inputList->enabled);
                    root["MagnetShockDetector"]["InputList"][0]["Input"]["pulseNum"]=det->inputList->pulseNum;
                    root["MagnetShockDetector"]["InputList"][0]["Input"]["timeout"]=det->inputList->timmeout;
                    root["MagnetShockDetector"]["InputList"][0]["Input"]["mode"]=det->inputList->mode;
                }
                break;
            }
                
            
        }
        char *msg=nullptr;
        string input=root.toStyledString();
        printf("zone %s\n",input.c_str());
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        return getJsonResponse(msg,resp);
        
    }
    return 0;
}

bool DB_INSERT_ALL_ZONES_PARAM(const Device *device,DEV_ZONE *zone_list){
    if(getAllZoneParam(device->LoginID,zone_list)){
       if(zone_list->zoneID==-1) return true;
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            //printf("db deb %s\n",ID_Device);
            string zoneID,zoneName,detectorType,zoneType,chimeWarningType,timeoutType,detectorSeq,newKeyZoneTriggerTypeCfg,zoneStatusCfg,armMode,zoneAttrib;
            string relator,cameraSeq,linkageCameraName;
            string linkagePIRCAMName;
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            string linkageSubSystem="";
            string supportLinkageSubSystemList="";
            int relatedChan=-1;
            string PIRlinkageZone="";
            string PIRsupportLinkageZones="";
            int Cross_isAssociated=-1;
            string Cross_supportAssociatedZone="";
            string Cross_alreadyAssociatedZone="";
            string Cross_associateZoneCfg="";
            int Cross_associateTime=-1;
            string Cross_supportLinkageChannelID="";
            string Cross_alreadyLinkageChannelID="";
            string Cross_linkageChannelID="";
            string status,charge,model,version;
            DEV_DETECTOR *detector=new DEV_DETECTOR();
            std::set<int> validZoneIDs;
            while(zone_list){
            validZoneIDs.insert(zone_list->zoneID);
            Cross_supportAssociatedZone="";
            Cross_alreadyAssociatedZone="";    
            Cross_supportLinkageChannelID="";
            Cross_alreadyLinkageChannelID="";  
            linkageSubSystem="";
            supportLinkageSubSystemList="";
            zoneID=to_string(zone_list->zoneID); 
            zoneName=zone_list->zoneName;
            detectorType=zone_list->detectorType;
            zoneType=zone_list->zoneType;
            chimeWarningType=zone_list->chimeWarningType;
            timeoutType=zone_list->timeoutType;
            detectorSeq=zone_list->detectorSeq;
            newKeyZoneTriggerTypeCfg=zone_list->newKeyZoneTriggerTypeCfg;
            zoneStatusCfg=zone_list->zoneStatusCfg;
            armMode=zone_list->armMode;
            zoneAttrib=zone_list->zoneAttrib;
            if(zone_list->relatedChan){
                relator=zone_list->relatedChan->relator;
                cameraSeq=zone_list->relatedChan->cameraSeq;
                linkageCameraName=zone_list->relatedChan->linkageCameraName;
                relatedChan=zone_list->relatedChan->relatedChan;
            }
            if(zone_list->crossZone){
                Cross_isAssociated=zone_list->crossZone->isAssociated;
                Cross_associateTime=zone_list->crossZone->associateTime;
                if(zone_list->crossZone->alreadyAssociatedZone.size()) vectorToString(zone_list->crossZone->alreadyAssociatedZone,&Cross_alreadyAssociatedZone);
                if(zone_list->crossZone->alreadyLinkageChannelID.size()) vectorToString(zone_list->crossZone->alreadyLinkageChannelID,&Cross_alreadyLinkageChannelID);
                if(zone_list->crossZone->associateZoneCfg.size()) vectorToString(zone_list->crossZone->associateZoneCfg,&Cross_associateZoneCfg);
                if(zone_list->crossZone->linkageChannelID.size()) vectorToString(zone_list->crossZone->linkageChannelID,&Cross_linkageChannelID);
                if(zone_list->crossZone->supportAssociatedZone.size()) vectorToString(zone_list->crossZone->supportAssociatedZone,&Cross_supportAssociatedZone);
                if(zone_list->crossZone->supportLinkageChannelID.size()) vectorToString(zone_list->crossZone->supportLinkageChannelID,&Cross_supportLinkageChannelID);
            }
            if(zone_list->relatedPIR){
                linkagePIRCAMName=zone_list->relatedPIR->linkagePIRCAMName;
                if(zone_list->relatedPIR->linkageZone.size()) vectorToString(zone_list->relatedPIR->linkageZone,&PIRlinkageZone);
                if(zone_list->relatedPIR->supportLinkageZones.size()) vectorToString(zone_list->relatedPIR->supportLinkageZones,&PIRsupportLinkageZones);
            }
            if(zone_list->linkageSubSystem.size()) vectorToString(zone_list->linkageSubSystem,&linkageSubSystem);
            if(zone_list->supportLinkageSubSystemList.size()) vectorToString(zone_list->supportLinkageSubSystemList,&supportLinkageSubSystemList);
            // check if zone exist 
            string ID_DB_Zone;
            sqlQuery = "SELECT ID FROM `Zone_axpro` WHERE ID_Equipement ='"+ID_Device_str+"' AND ZoneID="+zoneID ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_Zone=res->getString(1);
                break;
            }
            //printf("zone not exist\n");
            
            if(!test){
                /// insert new zone info in DB
                //printf("zone not exist %s\n",relator.c_str());
                sqlQuery = "INSERT INTO `Zone_axpro` (zoneName, zoneType, detectorType, chimeWarningType,timeoutType,\
                detectorSeq,newKeyZoneTriggerTypeCfg,zoneStatusCfg,zoneAttrib,armMode,linkagePIRCAMName,linkageCameraName,\
                cameraSeq,relator,subSystemNo,enterDelay,exitDelay,stayArmDelayTime,sirenDelayTime,stayAwayEnabled,chimeEnabled,\
                silentEnabled,timeout,relateDetector,doubleKnockEnabled,doubleKnockTime,armNoBypassEnabled,finalDoorExitEnabled,\
                timeRestartEnabled,linkageSubSystem,supportLinkageSubSystemList,ZoneID,ID_Equipement,relatedChan,PIRCAMsupportLinkageZones,PIRCAMlinkageZone,\
                CrossZone_isAssociated,CrossZone_associateTime,CrossZone_supportAssociatedZone,CrossZone_alreadyAssociatedZone,\
                CrossZone_supportLinkageChannelID,CrossZone_alreadyLinkageChannelID,CrossZone_linkageChannelID,CrossZone_associateZoneCfg) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, zoneName);
                pstmt->setString(2, zoneType);
                pstmt->setString(3, detectorType);
                pstmt->setString(4, chimeWarningType);
                pstmt->setString(5, timeoutType);
                pstmt->setString(6, detectorSeq);
                pstmt->setString(7, newKeyZoneTriggerTypeCfg);
                pstmt->setString(8, zoneStatusCfg);
                pstmt->setString(9, zoneAttrib);
                pstmt->setString(10, armMode);
                pstmt->setString(11, linkagePIRCAMName);
                pstmt->setString(12, linkageCameraName);
                pstmt->setString(13, cameraSeq);
                pstmt->setString(14, relator);
                pstmt->setInt(15, zone_list->subSystemNo);
                pstmt->setInt(16, zone_list->enterDelay);
                pstmt->setInt(17, zone_list->exitDelay);
                pstmt->setInt(18, zone_list->stayArmDelayTime);
                pstmt->setInt(19, zone_list->sirenDelayTime);
                pstmt->setInt(20, zone_list->stayAwayEnabled);
                pstmt->setInt(21, zone_list->chimeEnabled);
                pstmt->setInt(22, zone_list->silentEnabled);
                pstmt->setInt(23, zone_list->timeout);
                pstmt->setInt(24, zone_list->relateDetector);
                pstmt->setInt(25, zone_list->doubleKnockEnabled);
                pstmt->setInt(26, zone_list->doubleKnockTime);
                pstmt->setInt(27, zone_list->armNoBypassEnabled);
                pstmt->setInt(28, zone_list->finalDoorExitEnabled);
                pstmt->setInt(29, zone_list->timeRestartEnabled);
                pstmt->setString(30, linkageSubSystem);
                pstmt->setString(31, supportLinkageSubSystemList);
                pstmt->setInt(32, zone_list->zoneID);
                pstmt->setString(33, ID_Device_str);
                pstmt->setInt(34, relatedChan);
                pstmt->setString(35, PIRsupportLinkageZones);
                pstmt->setString(36, PIRlinkageZone);
                pstmt->setInt(37, Cross_isAssociated);
                pstmt->setInt(38, Cross_associateTime);
                pstmt->setString(39, Cross_supportAssociatedZone);
                pstmt->setString(40, Cross_alreadyAssociatedZone);
                pstmt->setString(41, Cross_supportLinkageChannelID);
                pstmt->setString(42, Cross_alreadyLinkageChannelID);
                pstmt->setString(43, Cross_linkageChannelID);
                pstmt->setString(44, Cross_associateZoneCfg);
                pstmt->execute();
            }
            else{
                //update zone
                sqlQuery = "UPDATE `Zone_axpro` SET zoneName=?, zoneType=?, detectorType=?, chimeWarningType=?,timeoutType=?,\
                detectorSeq=?,newKeyZoneTriggerTypeCfg=?,zoneStatusCfg=?,zoneAttrib=?,armMode=?,linkagePIRCAMName=?,linkageCameraName=?,\
                cameraSeq=?,relator=?,subSystemNo=?,enterDelay=?,exitDelay=?,stayArmDelayTime=?,sirenDelayTime=?,stayAwayEnabled=?,chimeEnabled=?,\
                silentEnabled=?,timeout=?,relateDetector=?,doubleKnockEnabled=?,doubleKnockTime=?,armNoBypassEnabled=?,finalDoorExitEnabled=?,\
                timeRestartEnabled=?,linkageSubSystem=?,supportLinkageSubSystemList=?,\
                relatedChan=?,PIRCAMsupportLinkageZones=?,PIRCAMlinkageZone=?,CrossZone_isAssociated=?,CrossZone_associateTime=?,\
                CrossZone_supportAssociatedZone=?,CrossZone_alreadyAssociatedZone=?,CrossZone_supportLinkageChannelID=?,\
                CrossZone_alreadyLinkageChannelID=?,CrossZone_linkageChannelID=?,CrossZone_associateZoneCfg=?\
                WHERE ID =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, zoneName);
                pstmt->setString(2, zoneType);
                pstmt->setString(3, detectorType);
                pstmt->setString(4, chimeWarningType);
                pstmt->setString(5, timeoutType);
                pstmt->setString(6, detectorSeq);
                pstmt->setString(7, newKeyZoneTriggerTypeCfg);
                pstmt->setString(8, zoneStatusCfg);
                pstmt->setString(9, zoneAttrib);
                pstmt->setString(10, armMode);
                pstmt->setString(11, linkagePIRCAMName);
                pstmt->setString(12, linkageCameraName);
                pstmt->setString(13, cameraSeq);
                pstmt->setString(14, relator);
                pstmt->setInt(15, zone_list->subSystemNo);
                pstmt->setInt(16, zone_list->enterDelay);
                pstmt->setInt(17, zone_list->exitDelay);
                pstmt->setInt(18, zone_list->stayArmDelayTime);
                pstmt->setInt(19, zone_list->sirenDelayTime);
                pstmt->setInt(20, zone_list->stayAwayEnabled);
                pstmt->setInt(21, zone_list->chimeEnabled);
                pstmt->setInt(22, zone_list->silentEnabled);
                pstmt->setInt(23, zone_list->timeout);
                pstmt->setInt(24, zone_list->relateDetector);
                pstmt->setInt(25, zone_list->doubleKnockEnabled);
                pstmt->setInt(26, zone_list->doubleKnockTime);
                pstmt->setInt(27, zone_list->armNoBypassEnabled);
                pstmt->setInt(28, zone_list->finalDoorExitEnabled);
                pstmt->setInt(29, zone_list->timeRestartEnabled);
                pstmt->setString(30, linkageSubSystem);
                pstmt->setString(31, supportLinkageSubSystemList);
                pstmt->setInt(32, relatedChan);
                pstmt->setString(33, PIRsupportLinkageZones);
                pstmt->setString(34, PIRlinkageZone);
                pstmt->setInt(35, Cross_isAssociated);
                pstmt->setInt(36, Cross_associateTime);
                pstmt->setString(37, Cross_supportAssociatedZone);
                pstmt->setString(38, Cross_alreadyAssociatedZone);
                pstmt->setString(39, Cross_supportLinkageChannelID);
                pstmt->setString(40, Cross_alreadyLinkageChannelID);
                pstmt->setString(41, Cross_linkageChannelID);
                pstmt->setString(42, Cross_associateZoneCfg);
                pstmt->setString(43,ID_DB_Zone);
                pstmt->executeUpdate();
                //if(!zone_list->detector) return 1;
            }
            
            detector->zoneID=zone_list->zoneID;
            detector->detectorType=stringToEnum(zone_list->detectorType);
            DB_INSERT_DETECTOR_PARAM(device,detector);
            zone_list=zone_list->next;
        }
        // Delete extra rows
        std::string validZoneIDList;
        for (const auto &id : validZoneIDs) {
            if (!validZoneIDList.empty()) validZoneIDList += ",";
            validZoneIDList += std::to_string(id);
        }

        std::string deleteQuery = "DELETE FROM `Zone_axpro` WHERE ID_Equipement ='"+ID_Device_str+"' AND ZoneID NOT IN (" + validZoneIDList + ")";
        std::unique_ptr<sql::Statement> deleteStmt(con->createStatement());
        deleteStmt->execute(deleteQuery);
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
bool DB_INSERT_ZONE_PARAM(const Device *device,DEV_ZONE *zone_list){

    //if(typeid(DEV_ZONE)==typeid(*zone_list)) printf("true type\n");
    if(getZoneParam(device->LoginID,zone_list)){
       
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            //printf("db deb %s\n",ID_Device);
            string zoneID,zoneName,detectorType,zoneType,chimeWarningType,timeoutType,detectorSeq,newKeyZoneTriggerTypeCfg,zoneStatusCfg,armMode,zoneAttrib;
            string relator,cameraSeq,linkageCameraName;
            string linkagePIRCAMName;
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            string linkageSubSystem="";
            string supportLinkageSubSystemList="";
            int relatedChan=-1;
            string PIRlinkageZone="";
            string PIRsupportLinkageZones="";
            int Cross_isAssociated=-1;
            string Cross_supportAssociatedZone="";
            string Cross_alreadyAssociatedZone="";
            string Cross_associateZoneCfg="";
            int Cross_associateTime=-1;
            string Cross_supportLinkageChannelID="";
            string Cross_alreadyLinkageChannelID="";
            string Cross_linkageChannelID="";
            string status,charge,model,version;
            if(zone_list){   
            zoneID=to_string(zone_list->zoneID); 
            zoneName=zone_list->zoneName;
            detectorType=zone_list->detectorType;
            zoneType=zone_list->zoneType;
            chimeWarningType=zone_list->chimeWarningType;
            timeoutType=zone_list->timeoutType;
            detectorSeq=zone_list->detectorSeq;
            newKeyZoneTriggerTypeCfg=zone_list->newKeyZoneTriggerTypeCfg;
            zoneStatusCfg=zone_list->zoneStatusCfg;
            armMode=zone_list->armMode;
            zoneAttrib=zone_list->zoneAttrib;
            if(zone_list->relatedChan){
                relator=zone_list->relatedChan->relator;
                cameraSeq=zone_list->relatedChan->cameraSeq;
                linkageCameraName=zone_list->relatedChan->linkageCameraName;
                relatedChan=zone_list->relatedChan->relatedChan;
            }
            if(zone_list->crossZone){
                Cross_isAssociated=zone_list->crossZone->isAssociated;
                Cross_associateTime=zone_list->crossZone->associateTime;
                if(zone_list->crossZone->alreadyAssociatedZone.size()) vectorToString(zone_list->crossZone->alreadyAssociatedZone,&Cross_alreadyAssociatedZone);
                if(zone_list->crossZone->alreadyLinkageChannelID.size()) vectorToString(zone_list->crossZone->alreadyLinkageChannelID,&Cross_alreadyLinkageChannelID);
                if(zone_list->crossZone->associateZoneCfg.size()) vectorToString(zone_list->crossZone->associateZoneCfg,&Cross_associateZoneCfg);
                if(zone_list->crossZone->linkageChannelID.size()) vectorToString(zone_list->crossZone->linkageChannelID,&Cross_linkageChannelID);
                if(zone_list->crossZone->supportAssociatedZone.size()) vectorToString(zone_list->crossZone->supportAssociatedZone,&Cross_supportAssociatedZone);
                if(zone_list->crossZone->supportLinkageChannelID.size()) vectorToString(zone_list->crossZone->supportLinkageChannelID,&Cross_supportLinkageChannelID);
            }
            if(zone_list->relatedPIR){
                linkagePIRCAMName=zone_list->relatedPIR->linkagePIRCAMName;
                if(zone_list->relatedPIR->linkageZone.size()) vectorToString(zone_list->relatedPIR->linkageZone,&PIRlinkageZone);
                if(zone_list->relatedPIR->supportLinkageZones.size()) vectorToString(zone_list->relatedPIR->supportLinkageZones,&PIRsupportLinkageZones);
            }
            if(zone_list->linkageSubSystem.size()) vectorToString(zone_list->linkageSubSystem,&linkageSubSystem);
            if(zone_list->supportLinkageSubSystemList.size()) vectorToString(zone_list->supportLinkageSubSystemList,&supportLinkageSubSystemList);
            // check if zone exist 
            string ID_DB_Zone;
            sqlQuery = "SELECT ID FROM `Zone_axpro` WHERE ID_Equipement ='"+ID_Device_str+"' AND ZoneID="+zoneID ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_Zone=res->getString(1);
                break;
            }
            //printf("zone not exist\n");
            if(!test){
                /// insert new zone info in DB
                //printf("zone not exist %s\n",relator.c_str());
                sqlQuery = "INSERT INTO `Zone_axpro` (zoneName, zoneType, detectorType, chimeWarningType,timeoutType,\
                detectorSeq,newKeyZoneTriggerTypeCfg,zoneStatusCfg,zoneAttrib,armMode,linkagePIRCAMName,linkageCameraName,\
                cameraSeq,relator,subSystemNo,enterDelay,exitDelay,stayArmDelayTime,sirenDelayTime,stayAwayEnabled,chimeEnabled,\
                silentEnabled,timeout,relateDetector,doubleKnockEnabled,doubleKnockTime,armNoBypassEnabled,finalDoorExitEnabled,\
                timeRestartEnabled,linkageSubSystem,supportLinkageSubSystemList,ZoneID,ID_Equipement,relatedChan,PIRCAMsupportLinkageZones,PIRCAMlinkageZone,\
                CrossZone_isAssociated,CrossZone_associateTime,CrossZone_supportAssociatedZone,CrossZone_alreadyAssociatedZone,\
                CrossZone_supportLinkageChannelID,CrossZone_alreadyLinkageChannelID,CrossZone_linkageChannelID,CrossZone_associateZoneCfg) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, zoneName);
                pstmt->setString(2, zoneType);
                pstmt->setString(3, detectorType);
                pstmt->setString(4, chimeWarningType);
                pstmt->setString(5, timeoutType);
                pstmt->setString(6, detectorSeq);
                pstmt->setString(7, newKeyZoneTriggerTypeCfg);
                pstmt->setString(8, zoneStatusCfg);
                pstmt->setString(9, zoneAttrib);
                pstmt->setString(10, armMode);
                pstmt->setString(11, linkagePIRCAMName);
                pstmt->setString(12, linkageCameraName);
                pstmt->setString(13, cameraSeq);
                pstmt->setString(14, relator);
                pstmt->setInt(15, zone_list->subSystemNo);
                pstmt->setInt(16, zone_list->enterDelay);
                pstmt->setInt(17, zone_list->exitDelay);
                pstmt->setInt(18, zone_list->stayArmDelayTime);
                pstmt->setInt(19, zone_list->sirenDelayTime);
                pstmt->setInt(20, zone_list->stayAwayEnabled);
                pstmt->setInt(21, zone_list->chimeEnabled);
                pstmt->setInt(22, zone_list->silentEnabled);
                pstmt->setInt(23, zone_list->timeout);
                pstmt->setInt(24, zone_list->relateDetector);
                pstmt->setInt(25, zone_list->doubleKnockEnabled);
                pstmt->setInt(26, zone_list->doubleKnockTime);
                pstmt->setInt(27, zone_list->armNoBypassEnabled);
                pstmt->setInt(28, zone_list->finalDoorExitEnabled);
                pstmt->setInt(29, zone_list->timeRestartEnabled);
                pstmt->setString(30, linkageSubSystem);
                pstmt->setString(31, supportLinkageSubSystemList);
                pstmt->setInt(32, zone_list->zoneID);
                pstmt->setString(33, ID_Device_str);
                pstmt->setInt(34, relatedChan);
                pstmt->setString(35, PIRsupportLinkageZones);
                pstmt->setString(36, PIRlinkageZone);
                pstmt->setInt(37, Cross_isAssociated);
                pstmt->setInt(38, Cross_associateTime);
                pstmt->setString(39, Cross_supportAssociatedZone);
                pstmt->setString(40, Cross_alreadyAssociatedZone);
                pstmt->setString(41, Cross_supportLinkageChannelID);
                pstmt->setString(42, Cross_alreadyLinkageChannelID);
                pstmt->setString(43, Cross_linkageChannelID);
                pstmt->setString(44, Cross_associateZoneCfg);
                pstmt->execute();
            }
            else{
                //update zone
                sqlQuery = "UPDATE `Zone_axpro` SET zoneName=?, zoneType=?, detectorType=?, chimeWarningType=?,timeoutType=?,\
                detectorSeq=?,newKeyZoneTriggerTypeCfg=?,zoneStatusCfg=?,zoneAttrib=?,armMode=?,linkagePIRCAMName=?,linkageCameraName=?,\
                cameraSeq=?,relator=?,subSystemNo=?,enterDelay=?,exitDelay=?,stayArmDelayTime=?,sirenDelayTime=?,stayAwayEnabled=?,chimeEnabled=?,\
                silentEnabled=?,timeout=?,relateDetector=?,doubleKnockEnabled=?,doubleKnockTime=?,armNoBypassEnabled=?,finalDoorExitEnabled=?,\
                timeRestartEnabled=?,linkageSubSystem=?,supportLinkageSubSystemList=?,\
                relatedChan=?,PIRCAMsupportLinkageZones=?,PIRCAMlinkageZone=?,CrossZone_isAssociated=?,CrossZone_associateTime=?,\
                CrossZone_supportAssociatedZone=?,CrossZone_alreadyAssociatedZone=?,CrossZone_supportLinkageChannelID=?,\
                CrossZone_alreadyLinkageChannelID=?,CrossZone_linkageChannelID=?,CrossZone_associateZoneCfg=?\
                WHERE ID =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, zoneName);
                pstmt->setString(2, zoneType);
                pstmt->setString(3, detectorType);
                pstmt->setString(4, chimeWarningType);
                pstmt->setString(5, timeoutType);
                pstmt->setString(6, detectorSeq);
                pstmt->setString(7, newKeyZoneTriggerTypeCfg);
                pstmt->setString(8, zoneStatusCfg);
                pstmt->setString(9, zoneAttrib);
                pstmt->setString(10, armMode);
                pstmt->setString(11, linkagePIRCAMName);
                pstmt->setString(12, linkageCameraName);
                pstmt->setString(13, cameraSeq);
                pstmt->setString(14, relator);
                pstmt->setInt(15, zone_list->subSystemNo);
                pstmt->setInt(16, zone_list->enterDelay);
                pstmt->setInt(17, zone_list->exitDelay);
                pstmt->setInt(18, zone_list->stayArmDelayTime);
                pstmt->setInt(19, zone_list->sirenDelayTime);
                pstmt->setInt(20, zone_list->stayAwayEnabled);
                pstmt->setInt(21, zone_list->chimeEnabled);
                pstmt->setInt(22, zone_list->silentEnabled);
                pstmt->setInt(23, zone_list->timeout);
                pstmt->setInt(24, zone_list->relateDetector);
                pstmt->setInt(25, zone_list->doubleKnockEnabled);
                pstmt->setInt(26, zone_list->doubleKnockTime);
                pstmt->setInt(27, zone_list->armNoBypassEnabled);
                pstmt->setInt(28, zone_list->finalDoorExitEnabled);
                pstmt->setInt(29, zone_list->timeRestartEnabled);
                pstmt->setString(30, linkageSubSystem);
                pstmt->setString(31, supportLinkageSubSystemList);
                pstmt->setInt(32, relatedChan);
                pstmt->setString(33, PIRsupportLinkageZones);
                pstmt->setString(34, PIRlinkageZone);
                pstmt->setInt(35, Cross_isAssociated);
                pstmt->setInt(36, Cross_associateTime);
                pstmt->setString(37, Cross_supportAssociatedZone);
                pstmt->setString(38, Cross_alreadyAssociatedZone);
                pstmt->setString(39, Cross_supportLinkageChannelID);
                pstmt->setString(40, Cross_alreadyLinkageChannelID);
                pstmt->setString(41, Cross_linkageChannelID);
                pstmt->setString(42, Cross_associateZoneCfg);
                pstmt->setString(43,ID_DB_Zone);
                pstmt->executeUpdate();
                //if(!zone_list->detector) return 1;
            }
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
bool DB_INSERT_ALL_ZONES_STATUS(const Device *device,DEV_ZONE_STATUS *zone_status){
    if(getAllZoneStatus(device->LoginID,zone_status) ){
        if(zone_status->zoneID==-1) return true;
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            string status,charge,model,version,zoneID;
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            while(zone_status){
                status=zone_status->status;
                charge=zone_status->charge;
                model=zone_status->model;
                version=zone_status->version;
                // insert zone status
                sqlQuery = "UPDATE `Zone_axpro` SET status=?,charge=?,model=?,version=?,\
                magnetOpenStatus=?,tamperEvident=?,shielded=?,bypassed=?,isArming=?,alarm=?,\
                chargeValue=?,signal_R=?,temperature=?,stayAway=?,deviceNo=?,abnormalOrNot=?,isViaRepeater=?,isSupportAddType=?,armed=?\
                WHERE ID_Equipement =? AND ZoneID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, status);
                pstmt->setString(2, charge);
                pstmt->setString(3, model);
                pstmt->setString(4, version);
                pstmt->setInt(5, zone_status->magnetOpenStatus);
                pstmt->setInt(6, zone_status->tamperEvident);
                pstmt->setInt(7, zone_status->shielded);
                pstmt->setInt(8, zone_status->bypassed);
                pstmt->setInt(9, zone_status->isArming);
                pstmt->setInt(10, zone_status->alarm);
                pstmt->setInt(11, zone_status->chargeValue);
                pstmt->setInt(12, zone_status->signal);
                pstmt->setInt(13, zone_status->temperature);
                pstmt->setInt(14, zone_status->stayAway);
                pstmt->setInt(15, zone_status->deviceNo);
                pstmt->setInt(16, zone_status->abnormalOrNot);
                pstmt->setInt(17, zone_status->isViaRepeater);
                pstmt->setInt(18, zone_status->isSupportAddType);
                pstmt->setInt(19, zone_status->armed);
                pstmt->setString(20, ID_Device_str);
                pstmt->setInt(21,zone_status->zoneID);
                pstmt->executeUpdate();
                
                zone_status=zone_status->next;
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
bool DB_INSERT_ZONE_STATUS(const Device *device,DEV_ZONE_STATUS *zone_status){
    if(getZoneStatus(device->LoginID,zone_status)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            string status,charge,model,version,zoneID;
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            if(zone_status){
                zoneID=zone_status->zoneID;
                status=zone_status->status;
                charge=zone_status->charge;
                model=zone_status->model;
                version=zone_status->version;
          
               
                    // insert zone status
                sqlQuery = "UPDATE `Zone_axpro` SET status=?,charge=?,model=?,version=?,\
                magnetOpenStatus=?,tamperEvident=?,shielded=?,bypassed=?,isArming=?,alarm=?,\
                chargeValue=?,signal_R=?,temperature=?,stayAway=?,deviceNo=?,abnormalOrNot=?,isViaRepeater=?,isSupportAddType=?,armed=?\
                WHERE ID_Equipement =? AND ZoneID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, status);
                pstmt->setString(2, charge);
                pstmt->setString(3, model);
                pstmt->setString(4, version);
                pstmt->setInt(5, zone_status->magnetOpenStatus);
                pstmt->setInt(6, zone_status->tamperEvident);
                pstmt->setInt(7, zone_status->shielded);
                pstmt->setInt(8, zone_status->bypassed);
                pstmt->setInt(9, zone_status->isArming);
                pstmt->setInt(10, zone_status->alarm);
                pstmt->setInt(11, zone_status->chargeValue);
                pstmt->setInt(12, zone_status->signal);
                pstmt->setInt(13, zone_status->temperature);
                pstmt->setInt(14, zone_status->stayAway);
                pstmt->setInt(15, zone_status->deviceNo);
                pstmt->setInt(16, zone_status->abnormalOrNot);
                pstmt->setInt(17, zone_status->isViaRepeater);
                pstmt->setInt(18, zone_status->isSupportAddType);
                pstmt->setInt(19, zone_status->armed);
                pstmt->setString(20, ID_Device_str);
                pstmt->setInt(21,zone_status->zoneID);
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
bool DB_INSERT_DETECTOR_PARAM(const Device *device,DEV_DETECTOR *detector){
    if(getDetectorParam(device->LoginID,detector)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            string ID_DB_Zone;
            int ID_DB_Detector;
            sqlQuery = "SELECT ID FROM `Zone_axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"' AND ZoneID="+to_string(detector->zoneID) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_Zone=res->getString(1);
                break;
            }
             //Detect info
            //check if detector info exist
            sqlQuery = "SELECT ID_DB FROM `Detector_axpro` WHERE ID_zone ='"+ID_DB_Zone+"'";
            test=false;
            stmt.reset(con->createStatement());
            res.reset(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_Detector=res->getInt(1);
                break;
            }
            
            if(!test){
            /// insert new
                sqlQuery = "INSERT INTO `Detector_axpro` (ID_zone,type_Detector,LEDEnabled,heartBeatInterval,magneticEnabled,magneticType,\
                xCommPacketLoss,sensitivityLevel,triggerNumLimited,panicButtonType,pollingOptionEnable,\
                workMode,triggerMode,supportAssociatedRelay,associateRelayCfg,shockDetectionEnabled,\
                tiltDetectionEnabled,tiltAngle,alarmLogic,sameTriggeredTimeInterval,\
                triggerNum,picColorResolution,picNum,triggerTime)\
                VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, ID_DB_Zone);
                pstmt->setString(2, enumeToString(detector->detectorType));
                pstmt->setInt(3, detector->LEDEnabled);
                pstmt->setInt(4,detector->heartBeatInterval);
                pstmt->setInt(5, detector->magneticEnabled);
                pstmt->setString(6, detector->magneticType);
                pstmt->setInt(7,detector->exCommPacketLoss);
                pstmt->setString(8,detector->sensitivityLevel);
                pstmt->setInt(9,detector->triggerNumLimited);
                pstmt->setString(10,detector->panicButtonType);
                pstmt->setInt(11,detector->pollingOptionEnable);
                pstmt->setString(12,detector->workMode);
                pstmt->setString(13,detector->triggerMode);
                string s="";
                if(detector->supportAssociatedRelay.size()) vectorToString( detector->supportAssociatedRelay,&s);
                pstmt->setString(14,s);
                s="";
                if(detector->associateRelayCfg.size()) vectorToString( detector->associateRelayCfg,&s);
                pstmt->setString(15,s);
                pstmt->setInt(16,detector->shockDetectionEnabled);
                pstmt->setInt(17,detector->tiltDetectionEnabled);
                pstmt->setInt(18,detector->tiltAngle);
                pstmt->setString(19,detector->alarmLogic);
                pstmt->setInt(20,detector->sameTriggeredTimeInterva);
                pstmt->setInt(21,detector->triggerNum);
                pstmt->setString(22,detector->picColorResolution);
                pstmt->setInt(23,detector->picNum);
                pstmt->setInt(24,detector->triggerNum);
                pstmt->execute();
                if(!detector->inputList) return 1;
                sqlQuery = "SELECT ID_DB FROM `Detector_axpro` WHERE ID_zone ='"+ID_DB_Zone+"'";
                stmt.reset(con->createStatement());
                res.reset(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    ID_DB_Detector=res->getInt(1);
                    break;
                }
            }
            else{
                sqlQuery = "UPDATE `Detector_axpro` SET type_Detector=?,\
                LEDEnabled=?,heartBeatInterval=?,magneticEnabled=?,magneticType=?,\
                triggerTime=?,xCommPacketLoss=?,sensitivityLevel=?,triggerNumLimited=?,panicButtonType=?,pollingOptionEnable=?,\
                workMode=?,triggerMode=?,supportAssociatedRelay=?,associateRelayCfg=?,shockDetectionEnabled=?,\
                tiltDetectionEnabled=?,tiltAngle=?,alarmLogic=?,sameTriggeredTimeInterval=?,\
                triggerNum=?,picColorResolution=?,picNum=? WHERE ID_zone=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, enumeToString(detector->detectorType));
                pstmt->setInt(2,detector->LEDEnabled);
                pstmt->setInt(3, detector->heartBeatInterval);
                pstmt->setInt(4,detector->magneticEnabled);
                pstmt->setString(5,detector->magneticType);
                pstmt->setInt(6,detector->triggerNum);
                pstmt->setInt(7,detector->exCommPacketLoss);
                pstmt->setString(8,detector->sensitivityLevel);
                pstmt->setInt(9,detector->triggerNumLimited);
                pstmt->setString(10,detector->panicButtonType);
                pstmt->setInt(11,detector->pollingOptionEnable);
                pstmt->setString(12,detector->workMode);
                pstmt->setString(13,detector->triggerMode);
                string s="";
                if(detector->supportAssociatedRelay.size()) vectorToString( detector->supportAssociatedRelay,&s);
                pstmt->setString(14,s);
                s="";
                if(detector->associateRelayCfg.size()) vectorToString( detector->associateRelayCfg,&s);
                pstmt->setString(15,s);
                pstmt->setInt(16,detector->shockDetectionEnabled);
                pstmt->setInt(17,detector->tiltDetectionEnabled);
                pstmt->setInt(18,detector->tiltAngle);
                pstmt->setString(19,detector->alarmLogic);
                pstmt->setInt(20,detector->sameTriggeredTimeInterva);
                pstmt->setInt(21,detector->triggerNum);
                pstmt->setString(22,detector->picColorResolution);
                pstmt->setInt(23,detector->picNum);
                pstmt->setString(24, ID_DB_Zone);
                pstmt->executeUpdate();
                if(!detector->inputList) return 1;
            }
            /// input lis for magnetic detector
            Input *current_input=detector->inputList;
            
            while(current_input){
               // printf("i %d\n",i);
                //check if detector info exist
                sqlQuery = "SELECT ID_DB FROM `InputList_MagneticContact_axpro` WHERE id_Detector_axpro ="+to_string(ID_DB_Detector)+" AND ID_liset="+to_string(current_input->id);
                test=false;
                int ID_DB_input;
                stmt.reset(con->createStatement());
                res.reset(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB_input=res->getInt(1);
                    break;
                }
                
                if(!test){
                /// insert new
                    sqlQuery = "INSERT INTO `InputList_MagneticContact_axpro` (id_Detector_axpro,ID_liset,enabled,\
                    mode,pulseNum,timeout)\
                    VALUES (?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setInt(1, ID_DB_Detector);
                    pstmt->setInt(2, current_input->id);
                    pstmt->setInt(3, current_input->enabled);
                    pstmt->setString(4, current_input->mode);
                    pstmt->setInt(5, current_input->pulseNum);
                    pstmt->setInt(6, current_input->timmeout);
                    pstmt->execute();

                }
                else{
                    sqlQuery = "UPDATE `InputList_MagneticContact_axpro` SET ID_liset=?,enabled=?,\
                    mode=?,pulseNum=?,timeout=? WHERE ID_DB=?";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    
                    pstmt->setInt(1, current_input->id);
                    pstmt->setInt(2, current_input->enabled);
                    pstmt->setString(3, current_input->mode);
                    pstmt->setInt(4, current_input->pulseNum);
                    pstmt->setInt(5, current_input->timmeout);
                    pstmt->setInt(6, ID_DB_input);
                    pstmt->executeUpdate();
                }
               
                current_input=current_input->next;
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
bool DB_UPDATE_DETECTOR_PARAM(const Device *device,DEV_DETECTOR *detector,char *resp){
    if(setDetectorParam(device->LoginID,detector,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            string ID_DB_Zone;
            int ID_DB_Detector;
            sqlQuery = "SELECT ID FROM `Zone_axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"' AND ZoneID="+to_string(detector->zoneID) ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_Zone=res->getString(1);
                break;
            }
             //Detect info
            //check if detector info exist
            sqlQuery = "SELECT ID_DB FROM `Detector_axpro` WHERE ID_zone ='"+ID_DB_Zone+"'";
            test=false;
            stmt.reset(con->createStatement());
            res.reset(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_Detector=res->getInt(1);
                break;
            }
            
            if(!test){
            /// insert new
                sqlQuery = "INSERT INTO `Detector_axpro` (ID_zone,type_Detector,LEDEnabled,heartBeatInterval,magneticEnabled,magneticType,\
                xCommPacketLoss,sensitivityLevel,triggerNumLimited,panicButtonType,pollingOptionEnable,\
                workMode,triggerMode,supportAssociatedRelay,associateRelayCfg,shockDetectionEnabled,\
                tiltDetectionEnabled,tiltAngle,alarmLogic,sameTriggeredTimeInterval,\
                triggerNum,picColorResolution,picNum,triggerTime)\
                VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, ID_DB_Zone);
                pstmt->setString(2, enumeToString(detector->detectorType));
                pstmt->setInt(3, detector->LEDEnabled);
                pstmt->setInt(4,detector->heartBeatInterval);
                pstmt->setInt(5, detector->magneticEnabled);
                pstmt->setString(6, detector->magneticType);
                pstmt->setInt(7,detector->exCommPacketLoss);
                pstmt->setString(8,detector->sensitivityLevel);
                pstmt->setInt(9,detector->triggerNumLimited);
                pstmt->setString(10,detector->panicButtonType);
                pstmt->setInt(11,detector->pollingOptionEnable);
                pstmt->setString(12,detector->workMode);
                pstmt->setString(13,detector->triggerMode);
                string s="";
                if(detector->supportAssociatedRelay.size()) vectorToString( detector->supportAssociatedRelay,&s);
                pstmt->setString(14,s);
                s="";
                if(detector->associateRelayCfg.size()) vectorToString( detector->associateRelayCfg,&s);
                pstmt->setString(15,s);
                pstmt->setInt(16,detector->shockDetectionEnabled);
                pstmt->setInt(17,detector->tiltDetectionEnabled);
                pstmt->setInt(18,detector->tiltAngle);
                pstmt->setString(19,detector->alarmLogic);
                pstmt->setInt(20,detector->sameTriggeredTimeInterva);
                pstmt->setInt(21,detector->triggerNum);
                pstmt->setString(22,detector->picColorResolution);
                pstmt->setInt(23,detector->picNum);
                pstmt->setInt(24,detector->triggerNum);
                pstmt->execute();
                if(!detector->inputList) return 1;
                sqlQuery = "SELECT ID_DB FROM `Detector_axpro` WHERE ID_zone ='"+ID_DB_Zone+"'";
                stmt.reset(con->createStatement());
                res.reset(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    ID_DB_Detector=res->getInt(1);
                    break;
                }
            }
            else{
                sqlQuery = "UPDATE `Detector_axpro` SET type_Detector=?,\
                LEDEnabled=?,heartBeatInterval=?,magneticEnabled=?,magneticType=?,\
                triggerTime=?,xCommPacketLoss=?,sensitivityLevel=?,triggerNumLimited=?,panicButtonType=?,pollingOptionEnable=?,\
                workMode=?,triggerMode=?,supportAssociatedRelay=?,associateRelayCfg=?,shockDetectionEnabled=?,\
                tiltDetectionEnabled=?,tiltAngle=?,alarmLogic=?,sameTriggeredTimeInterval=?,\
                triggerNum=?,picColorResolution=?,picNum=? WHERE ID_zone=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, enumeToString(detector->detectorType));
                pstmt->setInt(2,detector->LEDEnabled);
                pstmt->setInt(3, detector->heartBeatInterval);
                pstmt->setInt(4,detector->magneticEnabled);
                pstmt->setString(5,detector->magneticType);
                pstmt->setInt(6,detector->triggerNum);
                pstmt->setInt(7,detector->exCommPacketLoss);
                pstmt->setString(8,detector->sensitivityLevel);
                pstmt->setInt(9,detector->triggerNumLimited);
                pstmt->setString(10,detector->panicButtonType);
                pstmt->setInt(11,detector->pollingOptionEnable);
                pstmt->setString(12,detector->workMode);
                pstmt->setString(13,detector->triggerMode);
                string s="";
                if(detector->supportAssociatedRelay.size()) vectorToString( detector->supportAssociatedRelay,&s);
                pstmt->setString(14,s);
                s="";
                if(detector->associateRelayCfg.size()) vectorToString( detector->associateRelayCfg,&s);
                pstmt->setString(15,s);
                pstmt->setInt(16,detector->shockDetectionEnabled);
                pstmt->setInt(17,detector->tiltDetectionEnabled);
                pstmt->setInt(18,detector->tiltAngle);
                pstmt->setString(19,detector->alarmLogic);
                pstmt->setInt(20,detector->sameTriggeredTimeInterva);
                pstmt->setInt(21,detector->triggerNum);
                pstmt->setString(22,detector->picColorResolution);
                pstmt->setInt(23,detector->picNum);
                pstmt->setString(24, ID_DB_Zone);
                pstmt->executeUpdate();
                if(!detector->inputList) return 1;
            }
            /// input lis for magnetic detector
            Input *current_input=detector->inputList;
            
            while(current_input){
               // printf("i %d\n",i);
                //check if detector info exist
                sqlQuery = "SELECT ID_DB FROM `InputList_MagneticContact_axpro` WHERE id_Detector_axpro ="+to_string(ID_DB_Detector)+" AND ID_liset="+to_string(current_input->id);
                test=false;
                int ID_DB_input;
                stmt.reset(con->createStatement());
                res.reset(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB_input=res->getInt(1);
                    break;
                }
                
                if(!test){
                /// insert new
                    sqlQuery = "INSERT INTO `InputList_MagneticContact_axpro` (id_Detector_axpro,ID_liset,enabled,\
                    mode,pulseNum,timeout)\
                    VALUES (?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setInt(1, ID_DB_Detector);
                    pstmt->setInt(2, current_input->id);
                    pstmt->setInt(3, current_input->enabled);
                    pstmt->setString(4, current_input->mode);
                    pstmt->setInt(5, current_input->pulseNum);
                    pstmt->setInt(6, current_input->timmeout);
                    pstmt->execute();

                }
                else{
                    sqlQuery = "UPDATE `InputList_MagneticContact_axpro` SET ID_liset=?,enabled=?,\
                    mode=?,pulseNum=?,timeout=? WHERE ID_DB=?";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    
                    pstmt->setInt(1, current_input->id);
                    pstmt->setInt(2, current_input->enabled);
                    pstmt->setString(3, current_input->mode);
                    pstmt->setInt(4, current_input->pulseNum);
                    pstmt->setInt(5, current_input->timmeout);
                    pstmt->setInt(6, ID_DB_input);
                    pstmt->executeUpdate();
                }
               
                current_input=current_input->next;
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
DetectorType stringToEnum(const string &str)
{
    if(str=="magnetic_Contact") return magnetic_Contact;
    else if(str=="slimMagneticContact") return slimMagneticContact;
    else if(str=="passiveInfraredDetector") return passiveInfraredDetector;
    else if(str=="curtainInfraredDetector") return curtainInfraredDetector;
    else if(str=="indoorDualTechnologyDetector") return indoorDualTechnologyDetector;
    else if(str=="glassBreakDetector") return glassBreakDetector;
    else if(str=="pircam") return pircam;
    else if(str=="panicButton") return panicButton;
    else if(str=="wirelessSmokeDetector") return wirelessSmokeDetector;
    else if(str=="magnetShockDetector") return magnetShockDetector;
    else return none;
}
string enumeToString(DetectorType detectorType){
    if(detectorType==magnetic_Contact) return "magnetic_Contact";
    else if(detectorType==slimMagneticContact) return "slimMagneticContact";
    else if(detectorType==passiveInfraredDetector) return "passiveInfraredDetector";
    else if(detectorType==curtainInfraredDetector) return "curtainInfraredDetector";
    else if(detectorType==indoorDualTechnologyDetector) return "indoorDualTechnologyDetector";
    else if(detectorType==glassBreakDetector) return "glassBreakDetector";
    else if(detectorType==pircam) return "pircam";
    else if(detectorType==panicButton) return "panicButton";
    else if(detectorType==wirelessSmokeDetector) return "wirelessSmokeDetector";
    else if(detectorType==magnetShockDetector) return "magnetShockDetector";
    else return "";
}
int DB_INSERT_ZONE_COUNT(const Device* device)
{
    int count = getZonCount(device->LoginID);
    std::unique_ptr<sql::Connection> con;
    try
    {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        string ID_Device_str = device->ID_DB_EQUIPEMENT;
        //printf("size %d\n",arr.size());
        string sqlQuery = "UPDATE `EQUIPEMENT` SET device_number_detectors=? WHERE ID_DB=?";
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
        pstmt->setInt(1, count);
        pstmt->setString(2, device->ID_DB_EQUIPEMENT);
        pstmt->executeUpdate();
        con->close();
        return count;
    }
    catch (sql::SQLException& e)
    {
        cerr << std::string("[") + timestamp() + std::string("]") << "[ERR] SQL: " << e.what() << endl;
        if (con) con->close();
    }
    
    return count;
}
bool DB_UPDATE_ZONE_PARAM(const Device *device,DEV_ZONE *zone_list,char *resp){
    if(setZoneParam(device->LoginID,zone_list,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            //printf("db deb %s\n",ID_Device);
            string zoneID,zoneName,detectorType,zoneType,chimeWarningType,timeoutType,detectorSeq,newKeyZoneTriggerTypeCfg,zoneStatusCfg,armMode,zoneAttrib;
            string relator,cameraSeq,linkageCameraName;
            string linkagePIRCAMName;
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            string linkageSubSystem="";
            string supportLinkageSubSystemList="";
            int relatedChan=-1;
            string PIRlinkageZone="";
            string PIRsupportLinkageZones="";
            int Cross_isAssociated=-1;
            string Cross_supportAssociatedZone="";
            string Cross_alreadyAssociatedZone="";
            string Cross_associateZoneCfg="";
            int Cross_associateTime=-1;
            string Cross_supportLinkageChannelID="";
            string Cross_alreadyLinkageChannelID="";
            string Cross_linkageChannelID="";
            string status,charge,model,version;
            if(zone_list){   
            zoneID=to_string(zone_list->zoneID); 
            zoneName=zone_list->zoneName;
            detectorType=zone_list->detectorType;
            zoneType=zone_list->zoneType;
            chimeWarningType=zone_list->chimeWarningType;
            timeoutType=zone_list->timeoutType;
            detectorSeq=zone_list->detectorSeq;
            newKeyZoneTriggerTypeCfg=zone_list->newKeyZoneTriggerTypeCfg;
            zoneStatusCfg=zone_list->zoneStatusCfg;
            armMode=zone_list->armMode;
            zoneAttrib=zone_list->zoneAttrib;
            if(zone_list->relatedChan){
                relator=zone_list->relatedChan->relator;
                cameraSeq=zone_list->relatedChan->cameraSeq;
                linkageCameraName=zone_list->relatedChan->linkageCameraName;
                relatedChan=zone_list->relatedChan->relatedChan;
            }
            if(zone_list->crossZone){
                Cross_isAssociated=zone_list->crossZone->isAssociated;
                Cross_associateTime=zone_list->crossZone->associateTime;
                if(zone_list->crossZone->alreadyAssociatedZone.size()) vectorToString(zone_list->crossZone->alreadyAssociatedZone,&Cross_alreadyAssociatedZone);
                if(zone_list->crossZone->alreadyLinkageChannelID.size()) vectorToString(zone_list->crossZone->alreadyLinkageChannelID,&Cross_alreadyLinkageChannelID);
                if(zone_list->crossZone->associateZoneCfg.size()) vectorToString(zone_list->crossZone->associateZoneCfg,&Cross_associateZoneCfg);
                if(zone_list->crossZone->linkageChannelID.size()) vectorToString(zone_list->crossZone->linkageChannelID,&Cross_linkageChannelID);
                if(zone_list->crossZone->supportAssociatedZone.size()) vectorToString(zone_list->crossZone->supportAssociatedZone,&Cross_supportAssociatedZone);
                if(zone_list->crossZone->supportLinkageChannelID.size()) vectorToString(zone_list->crossZone->supportLinkageChannelID,&Cross_supportLinkageChannelID);
            }
            if(zone_list->relatedPIR){
                linkagePIRCAMName=zone_list->relatedPIR->linkagePIRCAMName;
                if(zone_list->relatedPIR->linkageZone.size()) vectorToString(zone_list->relatedPIR->linkageZone,&PIRlinkageZone);
                if(zone_list->relatedPIR->supportLinkageZones.size()) vectorToString(zone_list->relatedPIR->supportLinkageZones,&PIRsupportLinkageZones);
            }
            if(zone_list->linkageSubSystem.size()) vectorToString(zone_list->linkageSubSystem,&linkageSubSystem);
            if(zone_list->supportLinkageSubSystemList.size()) vectorToString(zone_list->supportLinkageSubSystemList,&supportLinkageSubSystemList);
            // check if zone exist 
            string ID_DB_Zone;
            sqlQuery = "SELECT ID FROM `Zone_axpro` WHERE ID_Equipement ='"+ID_Device_str+"' AND ZoneID="+zoneID ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_Zone=res->getString(1);
                break;
            }
            if(test){
                //update zone
                sqlQuery = "UPDATE `Zone_axpro` SET zoneName=?, zoneType=?, detectorType=?, chimeWarningType=?,timeoutType=?,\
                detectorSeq=?,newKeyZoneTriggerTypeCfg=?,zoneStatusCfg=?,zoneAttrib=?,armMode=?,linkagePIRCAMName=?,linkageCameraName=?,\
                cameraSeq=?,relator=?,subSystemNo=?,enterDelay=?,exitDelay=?,stayArmDelayTime=?,sirenDelayTime=?,stayAwayEnabled=?,chimeEnabled=?,\
                silentEnabled=?,timeout=?,relateDetector=?,doubleKnockEnabled=?,doubleKnockTime=?,armNoBypassEnabled=?,finalDoorExitEnabled=?,\
                timeRestartEnabled=?,linkageSubSystem=?,supportLinkageSubSystemList=?,\
                relatedChan=?,PIRCAMsupportLinkageZones=?,PIRCAMlinkageZone=?,CrossZone_isAssociated=?,CrossZone_associateTime=?,\
                CrossZone_supportAssociatedZone=?,CrossZone_alreadyAssociatedZone=?,CrossZone_supportLinkageChannelID=?,\
                CrossZone_alreadyLinkageChannelID=?,CrossZone_linkageChannelID=?,CrossZone_associateZoneCfg=?\
                WHERE ID =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, zoneName);
                pstmt->setString(2, zoneType);
                pstmt->setString(3, detectorType);
                pstmt->setString(4, chimeWarningType);
                pstmt->setString(5, timeoutType);
                pstmt->setString(6, detectorSeq);
                pstmt->setString(7, newKeyZoneTriggerTypeCfg);
                pstmt->setString(8, zoneStatusCfg);
                pstmt->setString(9, zoneAttrib);
                pstmt->setString(10, armMode);
                pstmt->setString(11, linkagePIRCAMName);
                pstmt->setString(12, linkageCameraName);
                pstmt->setString(13, cameraSeq);
                pstmt->setString(14, relator);
                pstmt->setInt(15, zone_list->subSystemNo);
                pstmt->setInt(16, zone_list->enterDelay);
                pstmt->setInt(17, zone_list->exitDelay);
                pstmt->setInt(18, zone_list->stayArmDelayTime);
                pstmt->setInt(19, zone_list->sirenDelayTime);
                pstmt->setInt(20, zone_list->stayAwayEnabled);
                pstmt->setInt(21, zone_list->chimeEnabled);
                pstmt->setInt(22, zone_list->silentEnabled);
                pstmt->setInt(23, zone_list->timeout);
                pstmt->setInt(24, zone_list->relateDetector);
                pstmt->setInt(25, zone_list->doubleKnockEnabled);
                pstmt->setInt(26, zone_list->doubleKnockTime);
                pstmt->setInt(27, zone_list->armNoBypassEnabled);
                pstmt->setInt(28, zone_list->finalDoorExitEnabled);
                pstmt->setInt(29, zone_list->timeRestartEnabled);
                pstmt->setString(30, linkageSubSystem);
                pstmt->setString(31, supportLinkageSubSystemList);
                pstmt->setInt(32, relatedChan);
                pstmt->setString(33, PIRsupportLinkageZones);
                pstmt->setString(34, PIRlinkageZone);
                pstmt->setInt(35, Cross_isAssociated);
                pstmt->setInt(36, Cross_associateTime);
                pstmt->setString(37, Cross_supportAssociatedZone);
                pstmt->setString(38, Cross_alreadyAssociatedZone);
                pstmt->setString(39, Cross_supportLinkageChannelID);
                pstmt->setString(40, Cross_alreadyLinkageChannelID);
                pstmt->setString(41, Cross_linkageChannelID);
                pstmt->setString(42, Cross_associateZoneCfg);
                pstmt->setString(43,ID_DB_Zone);
                pstmt->executeUpdate();
                //if(!zone_list->detector) return 1;
                con->close();
                return true;
            }
        }
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
        }
    }
    return false;
}
bool DB_UPDATE_ZONE_BYPASS(const Device *device,const int zoneID,const int cmd,char *resp){
    if(zoneBypass(device->LoginID,zoneID,cmd,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            string ID_Device_str=device->ID_DB_EQUIPEMENT;
            // insert zone status
            sqlQuery = "UPDATE `Zone_axpro` SET bypassed=? WHERE ID_Equipement =? AND ZoneID=?";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setInt(1,cmd?0:1);
            pstmt->setString(2, ID_Device_str);
            pstmt->setInt(3,zoneID);
            pstmt->executeUpdate();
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

/*format: json
{"ZoneMode":{"mode":"enter","sequence":"123456789","deviceType":"0x00001"}}*/
//PUT /ISAPI/SecurityCP/Configuration/zones/mode?format=json
///ISAPI/SecurityCP/Configuration/zones/5?format=json
/*format: json
{"Zone":{"id":5,"relateDetector":false}}: */