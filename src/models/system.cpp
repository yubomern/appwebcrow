#include "../include/models/system.h"

/* System Configuration */
bool getSysCfgCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/systemManage/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ManageCap.txt")) return true;
    return false;
}
int getSysParam(const LONG lLoginID,DEV_SYS_PARAM* sysParam){
    if(getSysCfgCap(lLoginID)){
       // getDevInfo(lLoginID);
        string url="GET /ISAPI/SecurityCP/Configuration/systemManage?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_Manage.txt",1,&msg);
        //printf("messag: \n %s \n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            const Json::Value values=root["Manage"];
            sysParam->alarmPromot=values["voicePromotType"]["alarmPromot"].asInt();
            sysParam->armedPromot=values["voicePromotType"]["armedPromot"].asInt();
            sysParam->armIndicatorLightAlwaysOnEnabled=values["armIndicatorLightAlwaysOnEnabled"].asInt();
            //sysParam->armingPromot=values["voicePromotType"]["armingPromot"].asInt();
            //sysParam->ATPFaultSendDelayTime=values["ATPFaultSendDelayTime"].asInt();
            //sysParam->disArmAndClearAlarmVoicePrompt=values["disArmAndClearAlarmVoicePrompt"].asInt();
            sysParam->disarmedPromot=values["voicePromotType"]["disarmedPromot"].asInt();
            sysParam->energySavingMode=values["energySavingMode"].asInt();
            sysParam->ezvizIndicatorEnabled=values["ezvizIndicatorEnabled"].asInt();
            sysParam->faultIndicatorEnabled=values["faultIndicatorEnabled"].asInt();
            sysParam->faultMixedAutoArmEnabled=values["faultMixedAutoArmEnabled"].asInt();
            //sysParam->mandatoryArmEnabled=values["mandatoryArmEnabled"].asInt();
            //sysParam->zonesfaultArming=values["zonesfaultArming"].asInt();
            sysParam->wordVoiceEnabled=values["wordVoiceEnabled"].asInt();
            //sysParam->UKLocalCertificationEnabled=values["UKLocalCertificationEnabled"].asInt();
            sysParam->tamperLinkageAlarmEnabled=values["tamperLinkageAlarmEnabled"].asInt();
            sysParam->tamperDetectionEnabled=values["tamperDetectionEnabled"].asInt();
            sysParam->sysVolume=values["sysVolume"].asInt();
            //sysParam->systemfaultArming=values["systemfaultArming"].asInt();
            sysParam->systemIndicatorControl=values["systemIndicatorControl"].asInt();
            sysParam->oneKeyLockEnabled=values["oneKeyLockEnabled"].asInt();
            if(values.isMember("jammingSensitivity"))
                strcpy(sysParam->jammingSensitivity,values["jammingSensitivity"].asCString());
            if(values.isMember("motionDetectorRestore"))
                strcpy(sysParam->motionDetectorRestore,values["motionDetectorRestore"].asCString());
            //printf("bool test %d\n",sysParam->armingPromot);
            url="GET /ISAPI/SecurityCP/Configuration/deviceTime?format=json";
            char *msg1=nullptr;
            NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_Manage.txt",1,&msg1);
            //printf("messag: \n %s \n",msg1);
            Json::Reader parser1;
            Json::Value root1;
            bool bIsParsed1=false;
            if(msg1) bIsParsed1=parser1.parse(msg1,root1);
            if(bIsParsed1){
                const Json::Value values1=root1["DeviceTime"];
                sysParam->sounderTime=values1["sounderTime"].asInt();
            }
            ///
            url="GET /ISAPI/SecurityCP/Configuration/UKCertification?format=json";
            if(msg1) delete[] msg1;
            msg1=nullptr;
            NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_Manage.txt",1,&msg1);
            //printf("messag: \n %s \n",msg1);
            Json::Reader parser2;
            Json::Value root2;
            bIsParsed1=false;
            if(msg1) bIsParsed1=parser2.parse(msg1,root2);
            if(bIsParsed1){
                sysParam->UKLocalCertificationEnabled=root2["UKLocalCertificationEnabled"].asInt();
                sysParam->ATPFaultSendDelayTime=root2["ATPFaultSendDelayTime"].asInt();
            }
            return 1;

        }
    }
    return 0;
}
int setSysParam(const LONG lLoginID,DEV_SYS_PARAM* sysParam,char *resp){
    if(getSysCfgCap(lLoginID)){
        Json::Value root;
        //Json::Value values=root["Manage"];
        root["Manage"]["voicePromotType"]["alarmPromot"]=intToBool(sysParam->alarmPromot);
        root["Manage"]["voicePromotType"]["armedPromot"]=intToBool(sysParam->armedPromot);
        root["Manage"]["armIndicatorLightAlwaysOnEnabled"]=intToBool(sysParam->armIndicatorLightAlwaysOnEnabled);
        //root["Manage"]["voicePromotType"]["armingPromot"]=intToBool(sysParam->armingPromot);
        //root["Manage"]["ATPFaultSendDelayTime"]=sysParam->ATPFaultSendDelayTime;
       // root["Manage"]["disArmAndClearAlarmVoicePrompt"]=intToBool(sysParam->disArmAndClearAlarmVoicePrompt);
        root["Manage"]["voicePromotType"]["disarmedPromot"]=intToBool(sysParam->disarmedPromot);
        root["Manage"]["energySavingMode"]=intToBool(sysParam->energySavingMode);
        root["Manage"]["ezvizIndicatorEnabled"]=intToBool(sysParam->ezvizIndicatorEnabled);
        root["Manage"]["faultIndicatorEnabled"]=intToBool(sysParam->faultIndicatorEnabled);
        root["Manage"]["faultMixedAutoArmEnabled"]=intToBool(sysParam->faultMixedAutoArmEnabled);
        //root["Manage"]["mandatoryArmEnabled"]=intToBool(sysParam->mandatoryArmEnabled);
       // root["Manage"]["zonesfaultArming"]=intToBool(sysParam->zonesfaultArming);
        root["Manage"]["wordVoiceEnabled"]=intToBool(sysParam->wordVoiceEnabled);
        //root["Manage"]["UKLocalCertificationEnabled"]=intToBool(sysParam->UKLocalCertificationEnabled);
        root["Manage"]["tamperLinkageAlarmEnabled"]=intToBool(sysParam->tamperLinkageAlarmEnabled);
        root["Manage"]["tamperDetectionEnabled"]=intToBool(sysParam->tamperDetectionEnabled);
        root["Manage"]["sysVolume"]=sysParam->sysVolume;
        //root["Manage"]["systemfaultArming"]=intToBool(sysParam->systemfaultArming);
        root["Manage"]["oneKeyLockEnabled"]=intToBool(sysParam->oneKeyLockEnabled);      
         root["Manage"]["systemIndicatorControl"]=intToBool(sysParam->systemIndicatorControl); 
        root["Manage"]["jammingSensitivity"]=sysParam->jammingSensitivity;
        root["Manage"]["motionDetectorRestore"]=sysParam->motionDetectorRestore;
 
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/systemManage?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
         //
        Json::Value root2;
        root2["UKLocalCertificationEnabled"]=intToBool(sysParam->UKLocalCertificationEnabled);
        root2["ATPFaultSendDelayTime"]=sysParam->ATPFaultSendDelayTime;
        input=root2.toStyledString();
        char *msg2=nullptr;
        url="PUT /ISAPI/SecurityCP/Configuration/UKCertification?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg2);
 
        ////
        char *resp1=new char[128];
        int test1=getJsonResponse(msg,resp1);
        char *resp3=new char[128];
        int test3=getJsonResponse(msg2,resp3);
        
        if(!sysParam->oneKeyLockEnabled){
            Json::Value root1;
            root1["DeviceTime"]["sounderTime"]=sysParam->sounderTime;;
            input=root1.toStyledString();
            char *msg1=nullptr;
            url="PUT /ISAPI/SecurityCP/Configuration/deviceTime?format=json";
            NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg1);
            char *resp2=new char[128];
            int test2=getJsonResponse(msg1,resp2);
            if(!test1) strcpy(resp,resp1);
            else if(!test2) strcpy(resp,resp2);
            else strcpy(resp,resp3);
            return test1 &&  test2 && test3;
        }
       
        if(!test1) strcpy(resp,resp1);
        else strcpy(resp,resp3);
        return test1 && test3;
       
    }
    return 0;
}
/************************/
/* Device configuration*/
bool getDeviceCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_SecurityCPCap.txt")) return true;
    return false;
}
void getDeviceCfg(const LONG lLoginID){
    if(getDeviceCap(lLoginID)){
        char url[]="GET /ISAPI/SecurityCP/Configuration/capabilities?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_HostConfigCap.txt",1,&msg);
        //rintf("message \n %s \n",msg);

    }   
}
/***********************/
/*Device Information Settings*/
bool getDevInfoCap(const LONG lLoginID){
    char url[]="GET /ISAPI/System/deviceInfo/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_Cap_DeviceInfo.xml")) return true;
    return false;
}
///Get device information
int getDevInfo(const LONG lLoginID){
    if(getDeviceCap(lLoginID)){
        char url[]="GET /ISAPI/System/deviceInfo";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_DeviceInfo.xml",1,&msg);
        cerr<<msg<<endl;
    }
    return 1;
}
//Set device information
int setDevName(const LONG lLoginID,const char *name,char *resp){
    if(getDevInfoCap(lLoginID) && name){
        xml_document<> doc;
        xml_node<>* root = doc.allocate_node(node_element, "DeviceInfo ");
        root->append_attribute(doc.allocate_attribute("version", "2.0"));
        root->append_attribute(doc.allocate_attribute("xmlns", "http://www.hikvision.com/ver20/XMLSchema"));
        doc.append_node(root);
        xml_node<>* child = doc.allocate_node(node_element, "deviceName",name);
        root->append_node(child);
        std::string xml_as_string;
        rapidxml::print(std::back_inserter(xml_as_string), doc);
        char *msg=nullptr;
        string url="PUT /ISAPI/System/deviceInfo";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
        return getXmlResponse(msg,resp);
       
    }
    return 0;

}
//Shut down device
int  shutdownDevice(const LONG lLoginID,char *resp){
    char *msg=nullptr;
    string url="PUT /ISAPI/System/shutdown?format=json";
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),nullptr,"./xml/XML_ResponseStatus.xml",&msg);
    //printf("response \n%s\n",msg);
    return getJsonResponse(msg,resp);
}
//Reboot device 
int rebootDevice(const LONG lLoginID,char *resp){
    char *msg=nullptr;
    string url="PUT /ISAPI/System/reboot";
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),nullptr,"./xml/XML_ResponseStatus.xml",&msg);
    //printf("response \n%s\n",msg);
    return getXmlResponse(msg,resp);
}
//Restore device to defaultsettings
int resetDevice(const LONG lLoginID,char *resp){
    char *msg=nullptr;
    string url="PUT /ISAPI/System/factoryReset?mode=full";
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),nullptr,"./xml/XML_ResponseStatus.xml",&msg);
    //printf("response \n%s\n",msg);
    return getXmlResponse(msg,resp);
}
/*Upgrade*/
//Get upgrade capability of peripherals' firmwares
bool getDeviceUpgradeCap(const LONG lLoginID){
    char url[]="GET /ISAPI/System/AcsUpdate/capabilities";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_NetworkInterfaceList.xml",2,&msg);
   // //printf("message\n%s\n",msg);
}
//Upgrade device's firmware
int upgradeDevice(const LONG lLoginID,char *resp){
    /*FILE *req_file = nullptr;
    string filename_req="./ftp/digicap.dav";
    req_file = fopen(filename_req.c_str(),"rb");
    fseek(req_file,0,SEEK_END);
    int size_req = ftell(req_file);
    fseek(req_file, 0, SEEK_SET);
    char *req = (char *)malloc(size_req + 1);
    fread(req, size_req, 1, req_file);
    fclose(req_file);
    req[size_req] ='\0';
    char *msg=nullptr;*/
    std::ifstream firmwareFile("./ftp/digicap.dav", std::ios::binary | std::ios::ate);
    if (!firmwareFile.is_open())
    {
        cerr << "Failed to open firmware file." << std::endl;
        return 1;
    }
    
    int fileSize = (int)firmwareFile.tellg();
    char* firmwareData = new char[fileSize];
    firmwareFile.seekg(0, std::ios::beg);
    firmwareFile.read(firmwareData, fileSize);
    firmwareFile.close();
    char *msg=nullptr;
    string url="PUT /ISAPI/System/updateFirmware";
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),firmwareData,"./xml/XML_ResponseStatus.xml",&msg);
    //printf("response \n%s\n",msg);
    return getXmlResponse(msg,resp);

}
//Upgrade slave device's firmware
int upgradeDeviceSlave(const LONG lLoginID,char *res){

}
//Upgrade peripheral module's firmware
int upgradeDeviceModule(const LONG lLoginID,char *resp){

}
//Get device upgrading status 
int getDeviceUpgradeStatus(const LONG lLoginID,char *resp){

}
////
int exportDeviceCfg(const LONG lLoginID){
    char url[]="GET /ISAPI/Security/capabilities";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_NetworkInterfaceList.xml",2,&msg);
    //printf("message\n%s\n",msg);
    ////
    char url1[]="GET /ISAPI/System/configurationData";
    char *msg1=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url1,"./xml/XML_NetworkInterfaceList.xml",2,&msg1);
    //printf("message\n%s\n",msg1);
    /////
    char url2[]="GET /ISAPI/System/fileExport/capabilities?format=json";
    char *msg2=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url2,"./xml/XML_NetworkInterfaceList.xml",2,&msg2);
    //printf("message\n%s\n",msg2);

}
/* Status Monitoring*/
bool getDeviceStatusMonitorCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/status/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_HostStatusCap.txt")) return true;
    return false;
}
int getDeviceAllStatus(const LONG lLoginID,DEV_STATUS* sysStatus){
    if(getDeviceStatusMonitorCap(lLoginID)){
        char url[]="GET /ISAPI/SecurityCP/status/host?format=json";
        char *msg=nullptr;
        int max_zone=getMaxOf(lLoginID,"wirelessZoneNum");
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_AlarmHostStatus.txt",4*max_zone,&msg);
        Json::Reader parser;
        Json::Value root;
        //printf("msg %s\n",msg);
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            const Json::Value values=root["AlarmHostStatus"];
            sysStatus->ACConnect=values["HostStatus"]["ACConnect"].asInt();
            sysStatus->batteryPercent=values["BatteryList"][0]["Battery"]["percent"].asInt();
            if(values["BatteryList"][0]["Battery"].isMember("status"))
                strcpy(sysStatus->batteryStatus,values["BatteryList"][0]["Battery"]["status"].asCString());
            sysStatus->batteryVoltge=values["BatteryList"][0]["Battery"]["voltage"].asInt();
            if(values["CommuniStatus"].isMember("cloud"))
                strcpy(sysStatus->cloud,values["CommuniStatus"]["cloud"].asCString());
            if(values["CommuniStatus"].isMember("wifi"))
                strcpy(sysStatus->wifi,values["CommuniStatus"]["wifi"].asCString());
            if(values["CommuniStatus"].isMember("wired"))
                strcpy(sysStatus->wired,values["CommuniStatus"]["wired"].asCString());
            if(values["CommuniStatus"].isMember("wifiName"))
                strcpy(sysStatus->wifiName,values["CommuniStatus"]["wifiName"].asCString());
            if(values["CommuniStatus"].isMember("mobile"))
                strcpy(sysStatus->mobile,values["CommuniStatus"]["mobile"].asCString());
            if(values["HostStatus"].isMember("EzvizNetwork"))
                strcpy(sysStatus->EzvizNetwork,values["HostStatus"]["EzvizNetwork"].asCString());
            if(values["CommuniStatus"].isMember("ARCList")){
                int s=values["CommuniStatus"]["ARCList"].size();
                int i=0;
                while(i<s){
                    if(values["CommuniStatus"]["ARCList"][i].isMember("status"))
                        sysStatus->arc[values["CommuniStatus"]["ARCList"][i]["id"].asInt()]=values["CommuniStatus"]["ARCList"][i]["status"].asString();
                    i++;
                }
            }
            sysStatus->wifiSignal=values["CommuniStatus"]["wifiSignal"].asInt();
            sysStatus->mobileSignal=values["CommuniStatus"]["mobileSignal"].asInt();
            sysStatus->R3AverageNoise=values["CommuniStatus"]["R3AverageNoise"].asInt();
            sysStatus->RXAverageNoise=values["CommuniStatus"]["RXAverageNoise"].asInt();
            sysStatus->ACConnect=values["HostStatus"]["ACConnect"].asInt();
            sysStatus->tamperEvident=values["HostStatus"]["tamperEvident"].asInt();
            //printf("wifi %s battery %d \n",sysStatus->wifiName,sysStatus->batteryPercent);
            //printf("message\n%s\n",msg);
            return 1;
        }
        //printf("message\n%s\n",msg);
    }
    return 0;
}


/*Fault detection*/
//Get Configuration Capability of Fault Detection
bool getDeviceFaultDetectionCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/faultCheckCfg/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_HostStatusCap.txt")) return true;
    return false;
}
//Get Fault Detection Parameters
int getDeviceFaultDetectionParam(const LONG lLoginID,DEV_FAULTS_PARAM *param){
    if(getDeviceFaultDetectionCap(lLoginID)){
        char url[]="GET /ISAPI/SecurityCP/Configuration/faultCheckCfg?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_FaultCheckParameter.txt",1,&msg);
        Json::Reader parser;
        Json::Value root;
        
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
           // printf("msg %s\n",msg);
            const Json::Value values=root["FaultCheckParameter"];
            param->ipcDetectEnabled=values["ipcDetectEnabled"].asInt();
            param->batteryLostDetectionEnabled=values["batteryLostDetectionEnabled"].asInt();
            param->batteryLowDetectionEnabled=values["batteryLowDetectionEnabled"].asInt();
            param->LANDetectionEnabled=values["LANDetectionEnabled"].asInt();
            param->LANDetectionDelayTime=values["LANDetectionDelayTime"].asInt();
            param->WIFIDetectionEnabled=values["WIFIDetectionEnabled"].asInt();
            param->WIFIDetectionDelayTime=values["WIFIDetectionDelayTime"].asInt();
            param->cellularDetectionEnabled=values["cellularDetectionEnabled"].asInt();
            param->cellularDetectionDelayTime=values["cellularDetectionDelayTime"].asInt();
            param->ACcheckTime=values["ACcheckTime"].asInt();
            param->mainPowerDetectionEnabled=values["mainPowerDetectionEnabled"].asInt();
            param->batteryLowDelayTime=values["batteryLowDelayTime"].asInt();
            param->batteryLostDelayTime=values["batteryLostDelayTime"].asInt();
            param->ipcDetectDelayTime=values["ipcDetectDelayTime"].asInt();
            return 1;
        }
    }
    return 0;
}
//Set Fault Detection Parameters
int setDeviceFaultDetectionParam(const LONG lLoginID,DEV_FAULTS_PARAM *param,char *resp){
    if(getDeviceFaultDetectionCap(lLoginID)){
        Json::Value root;
        root["FaultCheckParameter"]["ipcDetectEnabled"]=intToBool(param->ipcDetectEnabled);
        root["FaultCheckParameter"]["batteryLostDetectionEnabled"]=intToBool(param->batteryLostDetectionEnabled);
        root["FaultCheckParameter"]["batteryLowDetectionEnabled"]=intToBool(param->batteryLowDetectionEnabled);
        root["FaultCheckParameter"]["LANDetectionEnabled"]=intToBool(param->LANDetectionEnabled);
        root["FaultCheckParameter"]["LANDetectionDelayTime"]=param->LANDetectionDelayTime;
        root["FaultCheckParameter"]["WIFIDetectionEnabled"]=intToBool(param->WIFIDetectionEnabled);
        root["FaultCheckParameter"]["WIFIDetectionDelayTime"]=param->WIFIDetectionDelayTime;
        root["FaultCheckParameter"]["cellularDetectionEnabled"]=intToBool(param->cellularDetectionEnabled);
        root["FaultCheckParameter"]["cellularDetectionDelayTime"]=param->cellularDetectionDelayTime;
        root["FaultCheckParameter"]["ACcheckTime"]=param->ACcheckTime;
        root["FaultCheckParameter"]["batteryLowDelayTime"]=param->batteryLowDelayTime;
        root["FaultCheckParameter"]["batteryLostDelayTime"]=param->batteryLostDelayTime;
        root["FaultCheckParameter"]["ipcDetectDelayTime"]=param->ipcDetectDelayTime;
        root["FaultCheckParameter"]["mainPowerDetectionEnabled"]=intToBool(param->mainPowerDetectionEnabled);
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/faultCheckCfg?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        return getJsonResponse(msg,resp);
    }
    return 0;
}
/*Registration Mode********/
//Get Configuration Capability of Registration Mode
bool getDeviceRegModeCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/registerMode/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_HostStatusCap.txt")) return true;
    return false;
}
//Get Parameters of Registration Mode
int getDeviceRegModeParam(const LONG lLoginID, string& mode){
    if(getDeviceRegModeCap(lLoginID)){
        char url[]="GET /ISAPI/SecurityCP/Configuration/registerMode?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_AdvancedParameter.txt",1,&msg);
        Json::Reader parser;
        Json::Value root;
       // printf("msg %s\n",msg);
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            const Json::Value values=root["RegisterMode"];
            if(values.isMember("mode")) mode=values["mode"].asString();
            return 1;
        }
    }
    return 0;

}
//Set Parameters of Registration Mode
int setDeviceRegModeParam(const LONG lLoginID,const string mode,char *resp){
    if(getDeviceRegModeCap(lLoginID)){
        Json::Value root;
        root["RegisterMode"]["mode"]=mode;
        
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/registerMode?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        return getJsonResponse(msg,resp);
    }
    return 0;
}
/*Advanced Configuratio*///////////
//Get Advanced Configuration Capability
bool getDeviceAdvanceCfgCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/advanceCfg/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_HostStatusCap.txt")) return true;
    return false;
}
//Get Advanced Configuration Parameters
int getDeviceAdvanceCfgParam(const LONG lLoginID,DEV_ADVANCE_CFG*param){
    if(getDeviceAdvanceCfgCap(lLoginID)){
        char url[]="GET /ISAPI/SecurityCP/Configuration/advanceCfg?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_AdvancedParameter.txt",1,&msg);
        Json::Reader parser;
        Json::Value root;
        //printf("msg %s\n",msg);
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
            const Json::Value values=root["AdvancedParameter"];
            param->armProcessEnabled =values["armProcessEnabled"].asInt();
            param->delayTime =values["delayTime"].asInt();
            param->preAlarmEnabled =values["preAlarmEnabled"].asInt();
            param->disArmAndClearAlarmVoicePrompt =values["disArmAndClearAlarmVoicePrompt"].asInt();
            param->armFaultTipsEnabled =values["armFaultTipsEnabled"].asInt();
            if(values.isMember("preventionOfArm")){
                int s=values["preventionOfArm"].size();
                int i=0;
                while(i<s){
                    param->preventionOfArm.push_back(values["preventionOfArm"][i].asString());
                    i++;
                }
            }
            /*if(values.isMember("armWithFault")){
                int s=values["armWithFault"].size();
                int i=0;
                while(i<s){
                    param->armWithFault.push_back(values["armWithFault"][i].asString());
                    i++;
                }
            }*/
            return 1;
        }
    }
    return 0;
}
//Set Advanced Configuration Parameters
int setDeviceAdvanceCfgParam(const LONG lLoginID,DEV_ADVANCE_CFG *param,char *resp){
    if(getDeviceAdvanceCfgCap(lLoginID)){
        Json::Value root;
        string prev="";
        string fault="";
        root["AdvancedParameter"]["armProcessEnabled"]=intToBool(param->armProcessEnabled);
        root["AdvancedParameter"]["preAlarmEnabled"]=intToBool(param->preAlarmEnabled);
        root["AdvancedParameter"]["armFaultTipsEnabled"]=intToBool(param->armFaultTipsEnabled);
        root["AdvancedParameter"]["disArmAndClearAlarmVoicePrompt"]=intToBool(param->disArmAndClearAlarmVoicePrompt);
        root["AdvancedParameter"]["delayTime"]=param->delayTime;
        int i;
        for(i=0;i<param->armWithFault.size();i++)
            root["AdvancedParameter"]["armWithFault"][i]=param->armWithFault[i];
        for(i=0;i<param->preventionOfArm.size();i++)
            root["AdvancedParameter"]["preventionOfArm"][i]=param->preventionOfArm[i];
        
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/advanceCfg?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
        return getJsonResponse(msg,resp);
    }
    return 0;
}
bool getStorageMangeCap(const LONG lLoginID){
    char url[]="GET /ISAPI/ContentMgmt/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_HostStatusCap.txt")) return true;
    return false;
}
//Search for log files
int logSearch(const LONG lLoginID,DEV_LOG *log){
    if(getStorageMangeCap(lLoginID)){
        /*string str="POST /ISAPI/ContentMgmt/logSearch";
        xml_document<> doc;
        xml_node<>* root = doc.allocate_node(node_element, "CMSearchDescription");
        doc.append_node(root);
        xml_node<>* child = doc.allocate_node(node_element, "searchID",log->searchID.c_str());
        root->append_node(child);
        xml_node<>* child1 = doc.allocate_node(node_element, "metaId",log->metaID.c_str());
        root->append_node(child1);
        xml_node<>* child2 = doc.allocate_node(node_element, "timeSpanList");
        root->append_node(child2);
        xml_node<>* child21 = doc.allocate_node(node_element, "timeSpan");
        child2->append_node(child21);
        xml_node<>* child211 = doc.allocate_node(node_element, "startTime",log->startTime.c_str());
        child21->append_node(child211);
        xml_node<>* child212 = doc.allocate_node(node_element, "endTime",log->endTime.c_str());
        child21->append_node(child212);
        xml_node<>* child3 = doc.allocate_node(node_element, "searchResultPostion",to_string(log->postion).c_str());
        root->append_node(child3);
        xml_node<>* child4 = doc.allocate_node(node_element, "maxResults",to_string(log->max).c_str());
        root->append_node(child4);
        std::string xml_as_string;
        rapidxml::print(std::back_inserter(xml_as_string), doc);
        char *msg=nullptr;
        NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
        printf("response \n%s\n",msg);*/
        //Search for video files
        /*NET_EHOME_ALARM_HOST_LOG_COND struFindCond = {0};
        struFindCond.dwMajorType = 0xffff; //All Type
        
        //Start time of search
        struFindCond.struStartTime.wYear = (WORD)2023;
        struFindCond.struStartTime.byMonth = (BYTE)8;
        struFindCond.struStartTime.byDay = (BYTE)2;
        struFindCond.struStartTime.byHour = (BYTE)7;
        struFindCond.struStartTime.byMinute = (BYTE)0;
        struFindCond.struStartTime.bySecond = (BYTE)0;
        //End time of search
        struFindCond.struStopTime.wYear = (WORD)2023;
        struFindCond.struStopTime.byMonth = (BYTE)8;
        struFindCond.struStopTime.byDay = (BYTE)2;
        struFindCond.struStopTime.byHour = (BYTE)12;
        struFindCond.struStopTime.byMinute = (BYTE)59;
        struFindCond.struStopTime.bySecond = (BYTE)59;
        LONG lSearchType = 4; //Search for logs file
        LONG lFileHandle = NET_ECMS_StartFindFile_V11(lLoginID, lSearchType, &struFindCond, sizeof(struFindCond)); //Startfile search
        if (lFileHandle < 0)
        {
        printf("NET_ECMS_StartFindFile_V11 failed, error code: %d\n", NET_ECMS_GetLastError());
        NET_ECMS_Fini();
        return 0;
        }
        printf("NET_ECMS_StartFindFile_V11!\n");
        LONG lRet = -1;
        NET_EHOME_ALARM_HOST_LOG struFileInfo = {0};
        //You can also search for files in thread
        while(1){
            lRet = NET_ECMS_FindNextFile_V11(lFileHandle, &struFileInfo, sizeof(struFileInfo));//Get searched file one by one
            if (lRet == ENUM_GET_NEXT_STATUS_SUCCESS){
                printf("Done...\n");
            }
            else{
                if (lRet == ENUM_GET_NETX_STATUS_NEED_WAIT){
                sleep(5);
                continue;
                }
                if ((lRet == ENUM_GET_NETX_STATUS_NO_FILE) || (lRet == ENUM_GET_NEXT_STATUS_FINISH)){
                printf("No more file!\n");
                break;
                }
                else if(lRet == ENUM_GET_NEXT_STATUS_NOT_SUPPORT){
                printf("Device does not support!\n");
                break;
                }
                else{
                printf("Failed to find a file, for the server is busy or network failure!\n");
                break;
                }
            }
        }*/
        Json::Value root,root1;
        string fault="";
        bool bIsParsed;
        Json::Reader parser;
        char *msg=nullptr;
        Json::Value values,values1;
        string url="POST /ISAPI/SecurityCP/Log/search?format=json";
        string input;
        int size;
        string meta="log.hikvision.com";
        if(log->majorType!=""){
            meta+="\/"+log->majorType;
            if(log->minorType!="")
            meta+="\/"+log->minorType;
        }
        root["SearchDescription"]["searchID"]=log->searchID;
        root["SearchDescription"]["metaID"]=meta;
        root["SearchDescription"]["maxResults"]=log->max;
        root["SearchDescription"]["timeSpanList"][0]["timeSpan"]["startTime"]=log->startTime;
        root["SearchDescription"]["timeSpanList"][0]["timeSpan"]["endTIme"]=log->endTime;
        LOG_ITEM *current=log->items;
        LOG_ITEM *prev=log->items;
        while(true){
            root["SearchDescription"]["searchResultPostion"]=log->position;
            input=root.toStyledString();
            NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",log->max,&msg);
            if(msg){
            
            bIsParsed=parser.parse(msg,root1);
            if(bIsParsed && root1.isMember("SearchResult")){
                values=root1["SearchResult"];
                log->responseStatus=string(values["responseStatus"].asCString())=="true"?1:0;
                
                size=values["matchList"].size(); 
                if(values.isMember("responseStatusStrg"))
                strcpy(log->responseStatusStrg,values["responseStatusStrg"].asCString());
                log->totalMatches+=values["numOfMatches"].asInt();
                if(size==0) return 1; 
                values1=values["matchList"];
                //printf("size %d\n",size);    
                values1=values["matchList"];
                for(int i=0;i<size;i++){
                if(!current){
                    current=new LOG_ITEM();
                    prev->next=current;
                    prev=current;
                }
                if(values1[i]["searchMatchItem"]["logDescriptor"].isMember("metaId"))
                    current->metaID=values1[i]["searchMatchItem"]["logDescriptor"]["metaId"].asCString();
                if(values1[i]["searchMatchItem"]["logDescriptor"].isMember("startDateTime"))
                    current->startDateTime=values1[i]["searchMatchItem"]["logDescriptor"]["startDateTime"].asCString();
                if(values1[i]["searchMatchItem"]["logDescriptor"].isMember("userName"))
                    current->userName=values1[i]["searchMatchItem"]["logDescriptor"]["userName"].asCString();
                if(values1[i]["searchMatchItem"]["logDescriptor"].isMember("ipAddress"))
                    current->ipAddress=values1[i]["searchMatchItem"]["logDescriptor"]["ipAddress"].asCString();
                if(values1[i]["searchMatchItem"]["logDescriptor"].isMember("object"))
                    current->object=values1[i]["searchMatchItem"]["logDescriptor"]["object"].asCString();
                if(values1[i]["searchMatchItem"]["logDescriptor"].isMember("params"))
                    current->params=values1[i]["searchMatchItem"]["logDescriptor"]["params"].asCString();
                current=current->next;
                }
                if (string(log->responseStatusStrg)=="OK") return 1;
                else if(string(log->responseStatusStrg)=="MORE"){
                    log->position+=log->max;
                    continue;
                }
                    
                
            }
            }
            break;
        }

    }
    return 0;
}
/**********************************/

/*Time Settings*/
// Get time configuration capability
bool getDeviceTimeCfgCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/Configuration/registerMode/capabilities?format=json";
    char url1[]="GET /ISAPI/System/time/ntpServers/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_HostStatusCap.txt") && NET_CMS_ISAPI_GET_CAP(lLoginID,url1,"./json/JSON_HostStatusCap.txt")) return true;
    return false;
}
// get device time
int getDeviceTimeParam(const LONG lLoginID,DEV_TIME *time){
    if(getDeviceTimeCfgCap(lLoginID)){
    string url="GET /ISAPI/System/time";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_Time.xml",2,&msg);
    //printf("msg %s\n",msg);
    if(msg!=nullptr){
        try{
            xml_node<> *time_node;
            xml_document<> doc;
            doc.parse<0>(&msg[0]);
            time_node=doc.first_node("Time");
            if(time_node){
                if(time_node->first_node("timeMode"))
                    strcpy(time->timeMode,time_node->first_node("timeMode")->value());
                if(time_node->first_node("localTime"))
                    strcpy(time->localTime,time_node->first_node("localTime")->value());
                if(time_node->first_node("timeZone"))
                    strcpy(time->timeZone,time_node->first_node("timeZone")->value());
            }   
        }
        catch (const rapidxml::parse_error& e)
        {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;
        }
        ///

        url="GET /ISAPI/System/time/ntpServers/1";
        if(msg) delete[] msg;
        msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_Time.xml",2,&msg);
        //printf("msg %s\n",msg);
        if(msg!=nullptr){
            try{
                xml_node<> *ntp_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                ntp_node=doc.first_node("NTPServer");
                if(ntp_node){
                    if(ntp_node->first_node("ipAddress"))
                        strcpy(time->ipAddress,ntp_node->first_node("ipAddress")->value());
                if(ntp_node->first_node("portNo")) 
                    time->portNo=atoi(ntp_node->first_node("portNo")->value());
                if(ntp_node->first_node("synchronizeInterval")) 
                    time->synchronizeInterval=atoi(ntp_node->first_node("synchronizeInterval")->value());
                }

            }
            catch (const rapidxml::parse_error& e)
            {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
                return 0;
            }
        }
        return 1;
    }
    }
    return 0;
}
//set device time
int setDeviceTimeParam(const LONG lLoginID,DEV_TIME *time,char *resp){
    if(getDeviceTimeCfgCap(lLoginID)){
        string url="PUT /ISAPI/System/time/timeZone";
        char *msg=nullptr;
        string input="";
        input=string(time->timeZone)+":";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./xml/XML_ResponseStatus.xml",&msg);
        ///
        if(msg) delete[] msg;
        msg=nullptr;
        url="PUT /ISAPI/System/time";
        xml_document<> doc,doc1;
        xml_node<>* root = doc.allocate_node(node_element, "Time");
        root->append_attribute(doc.allocate_attribute("version", "2.0"));
        root->append_attribute(doc.allocate_attribute("xmlns", "http://www.hikvision.com/ver20/XMLSchema"));
        doc.append_node(root);
        xml_node<>* child0 = doc.allocate_node(node_element, "timeMode",time->timeMode);
        root->append_node(child0);
        if(string(time->timeMode)!="NTP"){
        xml_node<>* child = doc.allocate_node(node_element, "localTime",time->localTime);
        root->append_node(child);
        }
        xml_node<>* child1 = doc.allocate_node(node_element, "timeZone",time->timeZone);
        root->append_node(child1);
        input="";
        rapidxml::print(std::back_inserter(input), doc);
        
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./xml/XML_ResponseStatus.xml",&msg);
        
        if(string(time->timeMode)!="NTP")
            return getXmlResponse(msg,resp);
        ////
        url="PUT /ISAPI/System/time/ntpServers/1";
        xml_node<>* root1 = doc1.allocate_node(node_element, "NTPServer");
        root1->append_attribute(doc1.allocate_attribute("version", "2.0"));
        root1->append_attribute(doc1.allocate_attribute("xmlns", "http://www.hikvision.com/ver20/XMLSchema"));
        doc1.append_node(root1);
        xml_node<>* child0a = doc.allocate_node(node_element, "id","1");
        root1->append_node(child0a);
        xml_node<>* childa = doc.allocate_node(node_element, "addressingFormatType","ipaddress");
        root1->append_node(childa);
        xml_node<>* child1a = doc.allocate_node(node_element, "ipAddress",time->ipAddress);
        root1->append_node(child1a);
        xml_node<>* child2a = doc.allocate_node(node_element, "portNo",to_string(time->portNo).c_str());
        root1->append_node(child2a);
        xml_node<>* child3a = doc.allocate_node(node_element, "synchronizeInterval",to_string(time->synchronizeInterval).c_str());
        root1->append_node(child3a);
        input="";
        rapidxml::print(std::back_inserter(input), doc1);
        char *msg1=nullptr;
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./xml/XML_ResponseStatus.xml",&msg1);
        char *resp1=new char[128];
        int test1=getXmlResponse(msg,resp1);
        char *resp2=new char[128];
        int test2=getXmlResponse(msg1,resp2);
        if(test1==0) strcpy(resp,resp1);
        else strcpy(resp,resp2);
        return test1 && test2;
    }
    return 0;
}

bool  DB_INSERT_DEV_STATUS(const Device *device, DEV_STATUS *devStatus){
    if(getDeviceAllStatus(device->LoginID,devStatus)){
       
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       
            string EzvizNetwork=devStatus->EzvizNetwork;
            string batteryStatus=devStatus->batteryStatus;
            string wired=devStatus->wired;
            string wifi=devStatus->wifi;
            string wifiName=devStatus->wifiName;
            string mobile=devStatus->mobile;
            string cloud=devStatus->cloud;
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (EzvizNetwork, Battery_status,wired, wifi,mobile,cloud,wifiName,\
                tamperEvident,ACConnect,Battery_percent,Battery_voltage,\
                wifiSignal,mobileSignal,R3AverageNoise,RXAverageNoise,ID_Equipement) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, EzvizNetwork);
                pstmt->setString(2, batteryStatus);
                pstmt->setString(3, wired);
                pstmt->setString(4, wifi);
                pstmt->setString(5, mobile);
                pstmt->setString(6, cloud);
                pstmt->setString(7, wifiName);
                pstmt->setInt(8, devStatus->tamperEvident);
                pstmt->setInt(9, devStatus->ACConnect);
                pstmt->setInt(10, devStatus->batteryPercent);
                pstmt->setInt(11, devStatus->batteryVoltge);
                pstmt->setInt(12, devStatus->wifiSignal);
                pstmt->setInt(13, devStatus->mobileSignal);
                pstmt->setInt(14, devStatus->R3AverageNoise);
                pstmt->setInt(15, devStatus->RXAverageNoise);
                pstmt->setString(16, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET EzvizNetwork=?, Battery_status=?,wired=?, wifi=?,mobile=?,cloud=?,wifiName=?,\
                tamperEvident=?,ACConnect=?,Battery_percent=?,Battery_voltage=?,\
                wifiSignal=?,mobileSignal=?,R3AverageNoise=?,RXAverageNoise=? WHERE ID_Equipement=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, EzvizNetwork);
                pstmt->setString(2, batteryStatus);
                pstmt->setString(3, wired);
                pstmt->setString(4, wifi);
                pstmt->setString(5, mobile);
                pstmt->setString(6, cloud);
                pstmt->setString(7, wifiName);
                pstmt->setInt(8, devStatus->tamperEvident);
                pstmt->setInt(9, devStatus->ACConnect);
                pstmt->setInt(10, devStatus->batteryPercent);
                pstmt->setInt(11, devStatus->batteryVoltge);
                pstmt->setInt(12, devStatus->wifiSignal);
                pstmt->setInt(13, devStatus->mobileSignal);
                pstmt->setInt(14, devStatus->R3AverageNoise);
                pstmt->setInt(15, devStatus->RXAverageNoise);
                pstmt->setString(16, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_INSERT_SYS_PARAM(const Device *device,DEV_SYS_PARAM *devSys){

    if(getSysParam(device->LoginID,devSys)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       
            string motionDetectorRestore;
            string  jammingSensitivity;
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (disArmAndClearAlarmVoicePrompt,armingPromot, armedPromot,disarmedPromot,Axpo_alarmPromot,sysVolume,\
                ezvizIndicatorEnabled,motionDetectorRestore,energySavingMode,jammingSensitivity,oneKeyLockEnabled,\
                mandatoryArmEnabled,armIndicatorLightAlwaysOnEnabled,tamperDetectionEnabled,tamperLinkageAlarmEnabled,faultMixedAutoArmEnabled,\
                UKLocalCertificationEnabled,ATPFaultSendDelayTime,faultIndicatorEnabled,zonesfaultArming,\
                systemfaultArming,wordVoiceEnabled,ID_Equipement) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,devSys->disArmAndClearAlarmVoicePrompt);
                pstmt->setInt(2,devSys->armingPromot);
                pstmt->setInt(3,devSys->armedPromot);
                pstmt->setInt(4,devSys->disarmedPromot);
                pstmt->setInt(5,devSys->alarmPromot);
                pstmt->setInt(6,devSys->sysVolume);
                pstmt->setInt(7,devSys->ezvizIndicatorEnabled);
                pstmt->setString(8,devSys->motionDetectorRestore);
                pstmt->setInt(9,devSys->energySavingMode);
                pstmt->setString(10,devSys->jammingSensitivity);
                pstmt->setInt(11,devSys->oneKeyLockEnabled);
                pstmt->setInt(12,devSys->mandatoryArmEnabled);
                pstmt->setInt(13,devSys->armIndicatorLightAlwaysOnEnabled);
                pstmt->setInt(14,devSys->tamperDetectionEnabled);
                pstmt->setInt(15,devSys->tamperLinkageAlarmEnabled);
                pstmt->setInt(16,devSys->faultMixedAutoArmEnabled);
                pstmt->setInt(17,devSys->UKLocalCertificationEnabled);
                pstmt->setInt(18,devSys->ATPFaultSendDelayTime);
                pstmt->setInt(19,devSys->faultIndicatorEnabled);
                pstmt->setInt(20,devSys->zonesfaultArming);
                pstmt->setInt(21,devSys->wordVoiceEnabled);
                pstmt->setInt(22,devSys->systemfaultArming);
                pstmt->setString(23, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET  disArmAndClearAlarmVoicePrompt=?,armingPromot=?, armedPromot=?,disarmedPromot=?,Axpo_alarmPromot=?,sysVolume=?,\
                ezvizIndicatorEnabled=?,motionDetectorRestore=?,energySavingMode=?,jammingSensitivity=?,oneKeyLockEnabled=?,\
                mandatoryArmEnabled=?,armIndicatorLightAlwaysOnEnabled=?,tamperDetectionEnabled=?,tamperLinkageAlarmEnabled=?,faultMixedAutoArmEnabled=?,\
                UKLocalCertificationEnabled=?,ATPFaultSendDelayTime=?,faultIndicatorEnabled=?,zonesfaultArming=?,\
                systemfaultArming=?,wordVoiceEnabled=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,devSys->disArmAndClearAlarmVoicePrompt);
                pstmt->setInt(2,devSys->armingPromot);
                pstmt->setInt(3,devSys->armedPromot);
                pstmt->setInt(4,devSys->disarmedPromot);
                pstmt->setInt(5,devSys->alarmPromot);
                pstmt->setInt(6,devSys->sysVolume);
                pstmt->setInt(7,devSys->ezvizIndicatorEnabled);
                pstmt->setString(8,devSys->motionDetectorRestore);
                pstmt->setInt(9,devSys->energySavingMode);
                pstmt->setString(10,devSys->jammingSensitivity);
                pstmt->setInt(11,devSys->oneKeyLockEnabled);
                pstmt->setInt(12,devSys->mandatoryArmEnabled);
                pstmt->setInt(13,devSys->armIndicatorLightAlwaysOnEnabled);
                pstmt->setInt(14,devSys->tamperDetectionEnabled);
                pstmt->setInt(15,devSys->tamperLinkageAlarmEnabled);
                pstmt->setInt(16,devSys->faultMixedAutoArmEnabled);
                pstmt->setInt(17,devSys->UKLocalCertificationEnabled);
                pstmt->setInt(18,devSys->ATPFaultSendDelayTime);
                pstmt->setInt(19,devSys->faultIndicatorEnabled);
                pstmt->setInt(20,devSys->zonesfaultArming);
                pstmt->setInt(21,devSys->wordVoiceEnabled);
                pstmt->setInt(22,devSys->systemfaultArming);
                pstmt->setString(23, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_UPDATE_SYS_PARAM(const Device *device,DEV_SYS_PARAM *devSys,char *resp){
    if(setSysParam(device->LoginID,devSys,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       
            string motionDetectorRestore;
            string  jammingSensitivity;
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (disArmAndClearAlarmVoicePrompt,armingPromot, armedPromot,disarmedPromot,Axpo_alarmPromot,sysVolume,\
                ezvizIndicatorEnabled,motionDetectorRestore,energySavingMode,jammingSensitivity,oneKeyLockEnabled,\
                mandatoryArmEnabled,armIndicatorLightAlwaysOnEnabled,tamperDetectionEnabled,tamperLinkageAlarmEnabled,faultMixedAutoArmEnabled,\
                UKLocalCertificationEnabled,ATPFaultSendDelayTime,faultIndicatorEnabled,zonesfaultArming,\
                systemfaultArming,wordVoiceEnabled,ID_Equipement) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,devSys->disArmAndClearAlarmVoicePrompt);
                pstmt->setInt(2,devSys->armingPromot);
                pstmt->setInt(3,devSys->armedPromot);
                pstmt->setInt(4,devSys->disarmedPromot);
                pstmt->setInt(5,devSys->alarmPromot);
                pstmt->setInt(6,devSys->sysVolume);
                pstmt->setInt(7,devSys->ezvizIndicatorEnabled);
                pstmt->setString(8,devSys->motionDetectorRestore);
                pstmt->setInt(9,devSys->energySavingMode);
                pstmt->setString(10,devSys->jammingSensitivity);
                pstmt->setInt(11,devSys->oneKeyLockEnabled);
                pstmt->setInt(12,devSys->mandatoryArmEnabled);
                pstmt->setInt(13,devSys->armIndicatorLightAlwaysOnEnabled);
                pstmt->setInt(14,devSys->tamperDetectionEnabled);
                pstmt->setInt(15,devSys->tamperLinkageAlarmEnabled);
                pstmt->setInt(16,devSys->faultMixedAutoArmEnabled);
                pstmt->setInt(17,devSys->UKLocalCertificationEnabled);
                pstmt->setInt(18,devSys->ATPFaultSendDelayTime);
                pstmt->setInt(19,devSys->faultIndicatorEnabled);
                pstmt->setInt(20,devSys->zonesfaultArming);
                pstmt->setInt(21,devSys->wordVoiceEnabled);
                pstmt->setInt(22,devSys->systemfaultArming);
                pstmt->setString(23, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET  disArmAndClearAlarmVoicePrompt=?,armingPromot=?, armedPromot=?,disarmedPromot=?,Axpo_alarmPromot=?,sysVolume=?,\
                ezvizIndicatorEnabled=?,motionDetectorRestore=?,energySavingMode=?,jammingSensitivity=?,oneKeyLockEnabled=?,\
                mandatoryArmEnabled=?,armIndicatorLightAlwaysOnEnabled=?,tamperDetectionEnabled=?,tamperLinkageAlarmEnabled=?,faultMixedAutoArmEnabled=?,\
                UKLocalCertificationEnabled=?,ATPFaultSendDelayTime=?,faultIndicatorEnabled=?,zonesfaultArming=?,\
                systemfaultArming=?,wordVoiceEnabled=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,devSys->disArmAndClearAlarmVoicePrompt);
                pstmt->setInt(2,devSys->armingPromot);
                pstmt->setInt(3,devSys->armedPromot);
                pstmt->setInt(4,devSys->disarmedPromot);
                pstmt->setInt(5,devSys->alarmPromot);
                pstmt->setInt(6,devSys->sysVolume);
                pstmt->setInt(7,devSys->ezvizIndicatorEnabled);
                pstmt->setString(8,devSys->motionDetectorRestore);
                pstmt->setInt(9,devSys->energySavingMode);
                pstmt->setString(10,devSys->jammingSensitivity);
                pstmt->setInt(11,devSys->oneKeyLockEnabled);
                pstmt->setInt(12,devSys->mandatoryArmEnabled);
                pstmt->setInt(13,devSys->armIndicatorLightAlwaysOnEnabled);
                pstmt->setInt(14,devSys->tamperDetectionEnabled);
                pstmt->setInt(15,devSys->tamperLinkageAlarmEnabled);
                pstmt->setInt(16,devSys->faultMixedAutoArmEnabled);
                pstmt->setInt(17,devSys->UKLocalCertificationEnabled);
                pstmt->setInt(18,devSys->ATPFaultSendDelayTime);
                pstmt->setInt(19,devSys->faultIndicatorEnabled);
                pstmt->setInt(20,devSys->zonesfaultArming);
                pstmt->setInt(21,devSys->wordVoiceEnabled);
                pstmt->setInt(22,devSys->systemfaultArming);
                pstmt->setString(23, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_UPDATE_DEV_NAME(const Device *device ,const char *name,char *resp){
    if(setDevName(device->LoginID,name,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       
            sqlQuery = "UPDATE `EQUIPEMENT` SET `Nam_Live-Guarding`=? WHERE ID_DB='"+string(device->ID_DB_EQUIPEMENT)+"'";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1, name);
            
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
/*bool DB_UPDATE_DEV_SHUTDOWN(const Device *device,char *resp){
    if(shutdownDevice(device->LoginID,resp)) 
        return UPDATE_DEV_OFF(device);
    return false;
}
bool DB_UPDATE_DEV_REBOOT(const Device *device,char *resp){
    if(rebootDevice(device->LoginID,resp)) 
        return UPDATE_DEV_OFF(device);
    return false;
}
bool DB_UPDATE_DEV_RESET(const Device *device,char *resp){
    if(resetDevice(device->LoginID,resp)) 
        return UPDATE_DEV_OFF(device);
    return false;
}*/
/*Fault detection*/
//
void deviceFaultDetection(const LONG lLoginID){
    string str;
    char *msg,*url;
    str="GET /ISAPI/SecurityCP/Configuration/faultCheckCfg/capabilities?format=json";
    url=new char[str.length()];
    strcpy(url,str.c_str());
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_NetworkInterfaceList.xml",2,&msg);
    //printf("message\n%s\n",msg);
    delete[] url;
    delete[] msg;
    ///////////
    str="GET /ISAPI/SecurityCP/Configuration/faultCheckCfg?format=json";
    url=new char[str.length()];
    strcpy(url,str.c_str());
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_NetworkInterfaceList.xml",2,&msg);
    //printf("message\n%s\n",msg);
    delete[] url;
    delete[] msg;
    //////////////
  
    ////
    str="GET /ISAPI/SecurityCP/Configuration/advanceCfg/capabilities?format=json";
    url=new char[str.length()];
    strcpy(url,str.c_str());
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_NetworkInterfaceList.xml",2,&msg);
    //printf("message\n%s\n",msg);
    delete[] url;
    if(msg) delete[] msg;
    ////
    str="GET /ISAPI/SecurityCP/Configuration/advanceCfg?format=json";
    url=new char[str.length()];
    strcpy(url,str.c_str());
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_NetworkInterfaceList.xml",2,&msg);
    //printf("message\n%s\n",msg);
    delete[] url;
    if(msg) delete[] msg;
    ////
    str="GET /ISAPI/SecurityCP/Configuration/registerMode/capabilities?format=json";
    url=new char[str.length()];
    strcpy(url,str.c_str());
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_NetworkInterfaceList.xml",2,&msg);
    //printf("message\n%s\n",msg);
    delete[] url;
    if(msg) delete[] msg;
    ////
    str="GET /ISAPI/SecurityCP/Configuration/registerMode?format=json";
    url=new char[str.length()];
    strcpy(url,str.c_str());
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_NetworkInterfaceList.xml",2,&msg);
    //printf("message\n%s\n",msg);
    delete[] url;
    if(msg) delete[] msg;

}
bool DB_INSERT_DEV_FAULTS_PARAM(const Device *device,DEV_FAULTS_PARAM *param){
    if(getDeviceFaultDetectionParam(device->LoginID,param)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       
            string motionDetectorRestore;
            string  jammingSensitivity;
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (ipcDetectEnabled,batteryLostDetectionEnabled,batteryLowDetectionEnabled,LANDetectionEnabled,\
                LANDetectionDelayTime,WIFIDetectionEnabled,WIFIDetectionDelayTime,cellularDetectionEnabled,cellularDetectionDelayTime,\
                ACcheckTime,mainPowerDetectionEnabled,ID_Equipement) VALUES (?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,param->ipcDetectEnabled);
                pstmt->setInt(2,param->batteryLostDetectionEnabled);
                pstmt->setInt(3,param->batteryLowDetectionEnabled);
                pstmt->setInt(4,param->LANDetectionEnabled);
                pstmt->setInt(5,param->LANDetectionDelayTime);
                pstmt->setInt(6,param->WIFIDetectionEnabled);
                pstmt->setInt(7,param->WIFIDetectionDelayTime);
                pstmt->setInt(8,param->cellularDetectionEnabled);
                pstmt->setInt(9,param->cellularDetectionDelayTime);
                pstmt->setInt(10,param->ACcheckTime);
                pstmt->setInt(11,param->mainPowerDetectionEnabled);
                pstmt->setString(12, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET ipcDetectEnabled=?,batteryLostDetectionEnabled=?,batteryLowDetectionEnabled=?,LANDetectionEnabled=?,\
                LANDetectionDelayTime=?,WIFIDetectionEnabled=?,WIFIDetectionDelayTime=?,cellularDetectionEnabled=?,cellularDetectionDelayTime=?,\
                ACcheckTime=?,mainPowerDetectionEnabled=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,param->ipcDetectEnabled);
                pstmt->setInt(2,param->batteryLostDetectionEnabled);
                pstmt->setInt(3,param->batteryLowDetectionEnabled);
                pstmt->setInt(4,param->LANDetectionEnabled);
                pstmt->setInt(5,param->LANDetectionDelayTime);
                pstmt->setInt(6,param->WIFIDetectionEnabled);
                pstmt->setInt(7,param->WIFIDetectionDelayTime);
                pstmt->setInt(8,param->cellularDetectionEnabled);
                pstmt->setInt(9,param->cellularDetectionDelayTime);
                pstmt->setInt(10,param->ACcheckTime);
                pstmt->setInt(11,param->mainPowerDetectionEnabled);
                pstmt->setString(12, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}

bool DB_INSERT_DEV_REG_MODE_PARAM(const Device *device,string& mode){
    if(getDeviceRegModeParam(device->LoginID,mode)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       
            string motionDetectorRestore;
            string  jammingSensitivity;
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (Reg_mode,ID_Equipement) VALUES (?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,mode);
                pstmt->setString(2, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET Reg_mode=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,mode);
                pstmt->setString(2, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}

bool DB_INSERT_DEV_ADVANCE_CFG_PARAM(const Device *device,DEV_ADVANCE_CFG *param){
    if(getDeviceAdvanceCfgParam(device->LoginID,param)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       string armWithFault="";
            string preventionOfArm="";
            if(param->armWithFault.size()>0) vectorToString(param->armWithFault,&armWithFault);
            if(param->preventionOfArm.size()>0) vectorToString(param->preventionOfArm,&preventionOfArm);
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (armProcessEnabled,delayTime,preAlarmEnabled,armWithFault,preventionOfArm,ID_Equipement) VALUES (?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,param->armProcessEnabled);
                pstmt->setInt(2,param->delayTime);
                pstmt->setInt(3,param->preAlarmEnabled);
                pstmt->setString(4,armWithFault);
                pstmt->setString(5,preventionOfArm);
                pstmt->setString(6, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET armProcessEnabled=?,delayTime=?,preAlarmEnabled=?,armWithFault=?,preventionOfArm=? WHERE ID_Equipement =?";
                
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,param->armProcessEnabled);
                pstmt->setInt(2,param->delayTime);
                pstmt->setInt(3,param->preAlarmEnabled);
                pstmt->setString(4,armWithFault);
                pstmt->setString(5,preventionOfArm);
                pstmt->setString(6, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_UPDATE_DEV_FAULTS_PARAM(const Device *device,DEV_FAULTS_PARAM *param,char*  resp){
    if(setDeviceFaultDetectionParam(device->LoginID,param,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       
            string motionDetectorRestore;
            string  jammingSensitivity;
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (ipcDetectEnabled,batteryLostDetectionEnabled,batteryLowDetectionEnabled,LANDetectionEnabled,\
                LANDetectionDelayTime,WIFIDetectionEnabled,WIFIDetectionDelayTime,cellularDetectionEnabled,cellularDetectionDelayTime,\
                ACcheckTime,mainPowerDetectionEnabled,ID_Equipement) VALUES (?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,param->ipcDetectEnabled);
                pstmt->setInt(2,param->batteryLostDetectionEnabled);
                pstmt->setInt(3,param->batteryLowDetectionEnabled);
                pstmt->setInt(4,param->LANDetectionEnabled);
                pstmt->setInt(5,param->LANDetectionDelayTime);
                pstmt->setInt(6,param->WIFIDetectionEnabled);
                pstmt->setInt(7,param->WIFIDetectionDelayTime);
                pstmt->setInt(8,param->cellularDetectionEnabled);
                pstmt->setInt(9,param->cellularDetectionDelayTime);
                pstmt->setInt(10,param->ACcheckTime);
                pstmt->setInt(11,param->mainPowerDetectionEnabled);
                pstmt->setString(12, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET ipcDetectEnabled=?,batteryLostDetectionEnabled=?,batteryLowDetectionEnabled=?,LANDetectionEnabled=?,\
                LANDetectionDelayTime=?,WIFIDetectionEnabled=?,WIFIDetectionDelayTime=?,cellularDetectionEnabled=?,cellularDetectionDelayTime=?,\
                ACcheckTime=?,mainPowerDetectionEnabled=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,param->ipcDetectEnabled);
                pstmt->setInt(2,param->batteryLostDetectionEnabled);
                pstmt->setInt(3,param->batteryLowDetectionEnabled);
                pstmt->setInt(4,param->LANDetectionEnabled);
                pstmt->setInt(5,param->LANDetectionDelayTime);
                pstmt->setInt(6,param->WIFIDetectionEnabled);
                pstmt->setInt(7,param->WIFIDetectionDelayTime);
                pstmt->setInt(8,param->cellularDetectionEnabled);
                pstmt->setInt(9,param->cellularDetectionDelayTime);
                pstmt->setInt(10,param->ACcheckTime);
                pstmt->setInt(11,param->mainPowerDetectionEnabled);
                pstmt->setString(12, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_UPDATE_DEV_ADVANCE_CFG_PARAM(const Device *device,DEV_ADVANCE_CFG *param,char *resp){
    if(setDeviceAdvanceCfgParam(device->LoginID,param,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       string armWithFault="";
            string preventionOfArm="";
            if(param->armWithFault.size()>0) vectorToString(param->armWithFault,&armWithFault);
            if(param->preventionOfArm.size()>0) vectorToString(param->preventionOfArm,&preventionOfArm);
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (armProcessEnabled,delayTime,preAlarmEnabled,armWithFault,preventionOfArm,ID_Equipement) VALUES (?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,param->armProcessEnabled);
                pstmt->setInt(2,param->delayTime);
                pstmt->setInt(3,param->preAlarmEnabled);
                pstmt->setString(4,armWithFault);
                pstmt->setString(5,preventionOfArm);
                pstmt->setString(6, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET armProcessEnabled=?,delayTime=?,preAlarmEnabled=?,armWithFault=?,preventionOfArm=? WHERE ID_Equipement =?";
                
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,param->armProcessEnabled);
                pstmt->setInt(2,param->delayTime);
                pstmt->setInt(3,param->preAlarmEnabled);
                pstmt->setString(4,armWithFault);
                pstmt->setString(5,preventionOfArm);
                pstmt->setString(6, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_UPDATE_DEV_REG_MODE_PARAM(const Device *device,const string mode,char *resp){
    if(setDeviceRegModeParam(device->LoginID,mode,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
                       
            string motionDetectorRestore;
            string  jammingSensitivity;
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (Reg_mode,ID_Equipement) VALUES (?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,mode);
                pstmt->setString(2, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET Reg_mode=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,mode);
                pstmt->setString(2, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }
    }
    return false;
}
bool DB_INSERT_LOGS(const Device *device,DEV_LOG *log){
    if(logSearch(device->LoginID,log)){
        /*std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (Reg_mode,ID_Equipement) VALUES (?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,mode);
                pstmt->setString(2, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET Reg_mode=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,mode);
                pstmt->setString(2, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                
                return true;
            }
            
        }
        catch (sql::SQLException &e) {
          cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
          return false;
        }*/
        return true;
    }
    return false;
}
/*
// operation r = ["guard", "unguard", "bypass", "duressAccess", "localReboot", "remoteReboot", "localUpgrade", "recoveryDefultParam", "outpulAlarm", "sirenOpen", "sirenClose", "modZoneConfig", "modAlarmoutConfig", "modAnalogConfig", "RS485Config", "phoneConfig", "addAdmin", "modAdminParam", "delAdmin", "addNetUser", "modNetUserParam", "delNetUser", "addOperator", "modOperatorPw", "delOperator", "addKeyPadUser", "delKeyPadUser", "remoteUserLogin", "remoteUserLogout", "remoteGuard", "remoteUnguard", "restoreBypass", "alarmOutOpen", "alarmOutClose", "modSubsystemParam", "groupBypass", "groupBypassRestore", "modGprsParam", "modNetReportParam", "modReportMode", "modGatewayParam", "transChanStart", "transChanStop", "remotePTZCtrl", "stayArm", "quickArm", "keyswitchArm", "keyswitckDisarm", "clearAlarm", "modFaultConfig", "modAlarmOutConfig", "searchExternalModule", "registerExternalModule", "closeKeypadAlarm", "mod3GConfig", "modPrintConfig", "SDCardFormat", "upgradeSubsystem", "planArmConfig", "phoneArm", "phoneStayArm", "phoneQuickArm", "phoneDisarm", "phoneClearAlarm", "whiteConfig", "timeTriggerConfig", "pictureConfig", "tamperConfig", "remoteKeypadUpgrade", "singlePartionArmORDisarm", "cardConfiguration", "cardAramORDisarm", "expendNetCenterConfig", "netCardConfig", "DDNSConfig", "RS485BusConfig", "RS485BusReRegistration", "remoteOpenElectricLock", "remoteCloseElectricLock", "localOpenElectricLock", "localCloseElectricLock", "openAlarmLamp", "closeAlarmLamp", "temporaryPassword", "oneKeyAwayArm", "oneKeyStayArm", "singleZoneArm", "singleZoneDisarm", "HIDDNSConfig", "remoteKeypadUpdata", "zoneAddDetector", "zoneDelDetector", "qureyDetectorSignal", "qureyDetectorBattery", "setDetectorGuard", "setDetectorUnguard", "setWifiParm", "voiceOpen", "voiceClose", "functionKeyEnable", "functionKeyDisable", "readCard", "localDeviceActive", "localFactoryDefault", "remoteFactoryDefault", "addWirelessOutputMod", "delWirelessOutputMod", "addWirelessRepeater", "delWirelessRepeater", "telListConfig", "searchRFSignal", "addWirelessSiren", "delWirelessSiren", "flowConfig", "addRemoter", "delRemoter", "addCard", "delCard", "enterProgramMode", "existProgramMode", "armWithFault", "entryDelay", "modArmConfig", "modCertificateStandard", "entryPaceTest", "exitPaceTest", "addNetOperator", "modNetOperator", "delNetOperator", "addNetInstaller", "modeNetInstaller", "delNetInstaller", "addManufacturer", "modManufacturer", "delManufacturer", "upgradeSuccessed", "upgradeFailed", "zoneDisabled", "modDetectorParam", "enterZoneTest", "exitZoneTest", "enterRfSigalTest", "exitRfSigalTest", "cardNoNotRegistered", "remoteStartRec", "remoteStopRec", "startVoiceTalk", "stopVoiceTalk", "remotePlayByFile", "remotePlayByTime", "remoteLockFile", "remoteUnlockFile", "remoteFormatHd", "remoteDownloadCfgFile", "remoteUploadCfgFile", "remoteDownloadRecFile", "remoteAddIpc", "remoteDelIpc", "remoteSetIpc", "remoteUpgrade", "addRelayModule", "delRelayModule", "addWallSwitch", "delWallSwitch", "addSmartPlug", "delSmartPlug", "modRelayModuleConfig", "modWallSwitchConfig", "modSmartPlugConfig", "sirenCfg", "repeaterCfg", "keypadCfg", "ezvizParamCfg", "emailCfg", "FTPCfg", "unlockUser", "cardReaderCfg", "remoteCfg", "UPNPCfg", "logExport", "debugLogEnabled", "debugLogExport", "securityLogAuditCfg", "addTransmitter", "delTransmitter", "transmitterCfg", "smokeDetectorReset", "addWiredZone", "delWiredZone", "entryWalkTest", "exitWalkTest", "repeaterForwardingRuleCfg", "debugLogDisabled", "modifyCustomMessage", "modifyCustomAudio", "addWiredRelay", "delWiredRelay", "addWiredSiren", "delWiredSiren", "enableInstaller", "disenableInstaller", "voiceTalkCfg", "delRS-485InputModule", "enrollRS-485InputModule", "RS-485AlarmInputModuleCfg", "RS-485AlarmInputModulelUpgrade", "pircamUpgrade", "modHostConfig-AHP", "qureyDetectorSignal-AHP", "qureyDetectorBattery-AHP", "modifyIPCCompress", "wifiSwitchStationMode", "wifiSwitchAPMode", "R3ReceiverRemoteUpgrade", "RXReceiverRemoteUpgrade", "wiredOutputModuleRemoteUpgrade", "wiredOutputModuleCfg", "R3ReceiverModuleCfg", "RXReceiverCfg", "enrollRS485OutputModule", "delRS485OutputModule", "enrollR3Receiver", "delR3Receiver", "enrollRXReceiver", "delRXReceiver", "RS485ModuleScanStart"],
// operation r = ["guard", "unguard", "bypass", "duressAccess", "localReboot", "remoteReboot", "localUpgrade", "recoveryDefultParam", "outpulAlarm", "sirenOpen", "sirenClose", "modZoneConfig", "modAlarmoutConfig", "modAnalogConfig", "RS485Config", "phoneConfig", "addAdmin", "modAdminParam", "delAdmin", "addNetUser", "modNetUserParam", "delNetUser", "addOperator", "modOperatorPw", "delOperator", "addKeyPadUser", "delKeyPadUser", "remoteUserLogin", "remoteUserLogout", "remoteGuard", "remoteUnguard", "modHostConfig", "restoreBypass", "alarmOutOpen", "alarmOutClose", "modSubsystemParam", "groupBypass", "groupBypassRestore", "modGprsParam", "modNetReportParam", "modReportMode", "modGatewayParam", "transChanStart", "transChanStop", "remotePTZCtrl", "stayArm", "quickArm", "keyswitchArm", "keyswitckDisarm", "clearAlarm", "modFaultConfig", "modAlarmOutConfig", "searchExternalModule", "registerExternalModule", "closeKeypadAlarm", "mod3GConfig", "modPrintConfig", "SDCardFormat", "upgradeSubsystem", "planArmConfig", "phoneArm", "phoneStayArm", "phoneQuickArm", "phoneDisarm", "phoneClearAlarm", "whiteConfig", "timeTriggerConfig", "pictureConfig", "tamperConfig", "remoteKeypadUpgrade", "singlePartionArmORDisarm", "cardConfiguration", "cardAramORDisarm", "expendNetCenterConfig", "netCardConfig", "DDNSConfig", "RS485BusConfig", "RS485BusReRegistration", "remoteOpenElectricLock", "remoteCloseElectricLock", "localOpenElectricLock", "localCloseElectricLock", "openAlarmLamp", "closeAlarmLamp", "temporaryPassword", "oneKeyAwayArm", "oneKeyStayArm", "singleZoneArm", "singleZoneDisarm", "HIDDNSConfig", "remoteKeypadUpdata", "zoneAddDetector", "zoneDelDetector", "qureyDetectorSignal", "qureyDetectorBattery", "setDetectorGuard", "setDetectorUnguard", "setWifiParm", "voiceOpen", "voiceClose", "functionKeyEnable", "functionKeyDisable", "readCard", "localDeviceActive", "localFactoryDefault", "remoteFactoryDefault", "addWirelessOutputMod", "delWirelessOutputMod", "addWirelessRepeater", "delWirelessRepeater", "telListConfig", "searchRFSignal", "addWirelessSiren", "delWirelessSiren", "flowConfig", "addRemoter", "delRemoter", "addCard", "delCard", "enterProgramMode", "existProgramMode", "armWithFault", "entryDelay", "modArmConfig", "modCertificateStandard", "entryPaceTest", "exitPaceTest", "addNetOperator", "modNetOperator", "delNetOperator", "addNetInstaller", "modeNetInstaller", "delNetInstaller", "addManufacturer", "modManufacturer", "delManufacturer", "upgradeSuccessed", "upgradeFailed", "zoneDisabled", "modDetectorParam", "enterZoneTest", "exitZoneTest", "enterRfSigalTest", "exitRfSigalTest", "cardNoNotRegistered", "remoteStartRec", "remoteStopRec", "startVoiceTalk", "stopVoiceTalk", "remotePlayByFile", "remotePlayByTime", "remoteLockFile", "remoteUnlockFile", "remoteFormatHd", "remoteDownloadCfgFile", "remoteUploadCfgFile", "remoteDownloadRecFile", "remoteAddIpc", "remoteDelIpc", "remoteSetIpc", "remoteUpgrade", "addRelayModule", "delRelayModule", "addWallSwitch", "delWallSwitch", "addSmartPlug", "delSmartPlug", "modRelayModuleConfig", "modWallSwitchConfig", "modSmartPlugConfig", "sirenCfg", "repeaterCfg", "keypadCfg", "ezvizParamCfg", "emailCfg", "FTPCfg", "unlockUser", "cardReaderCfg", "remoteCfg", "UPNPCfg", "logExport", "debugLogEnabled", "debugLogExport", "securityLogAuditCfg", "addTransmitter", "delTransmitter", "transmitterCfg", "smokeDetectorReset", "addWiredZone", "delWiredZone", "entryWalkTest", "exitWalkTest", "repeaterForwardingRuleCfg", "debugLogDisabled", "modifyCustomMessage", "modifyCustomAudio", "addWiredRelay", "delWiredRelay", "addWiredSiren", "delWiredSiren", "enableInstaller", "disenableInstaller", "voiceTalkCfg", "delRS-485InputModule", "enrollRS-485InputModule", "RS-485AlarmInputModuleCfg", "RS-485AlarmInputModulelUpgrade", "pircamUpgrade", "qureyDetectorSignal-AHP", "qureyDetectorBattery-AHP", "modifyIPCCompress", "wifiSwitchStationMode", "wifiSwitchAPMode", "wiredOutputModuleRemoteUpgrade", "wiredOutputModuleCfg", "enrollRS485OutputModule", "delRS485OutputModule", "RS485ModuleScanStart"],

// event n = ["SDKSchool", "selfTimeSchool", "insertSubsystem", "pullOutSubsystem", "autoArm", "autoDisarm", "triggerOn", "triggerOff", "autoArmFailed", "autoDisarmFailed", "triggerOnFailed", "triggerOffFailed", "mandatoryAlarm", "insetUSB", "pulloutUSB", "keyPADlocked", "lateRemind", "keyPADunlocked", "timeSynchronization", "armFailed", "ARCStart", "localCardReaderLock", "localCardReaderUnLock", "wirelessCardReaderLock", "wirelessCardReaderUnlock", "devLoginEzviz", "devLogoutEzviz", "externalProbeConnected", "externalProbeDisconnected", "appUserEnterArea", "appUserExitArea"])
// event n = ["SDKSchool", "selfTimeSchool", "insertSubsystem", "pullOutSubsystem", "autoArm", "autoDisarm", "triggerOn", "triggerOff", "autoArmFailed", "autoDisarmFailed", "triggerOnFailed", "triggerOffFailed", "mandatoryAlarm", "insetUSB", "pulloutUSB", "keyPADlocked", "lateRemind", "keyPADunlocked", "timeSynchronization", "armFailed", "ARCStart", "localCardReaderLock", "localCardReaderUnLock", "wirelessCardReaderLock", "wirelessCardReaderUnlock", "devLoginEzviz", "devLogoutEzviz", "externalProbeConnected", "externalProbeDisconnected", "appUserEnterArea", "appUserExitArea"]),


// error o = ["powerOn", "powerOff", "WDTReset", "lowBatteryVoltage", "ACLoss", "ACRestore", "RTCException", "netFailure", "netRestore", "telLineBroken", "telLineRestore", "expanderBusLoss", "expanderBusRestore", "keypadBusLoss", "keypadBusRestore", "sensorFailure", "sensorRestore", "RS485DisConnect", "RS485Connect", "batteryVoltageRestore", "GPRSAbnormal", "GPRSRestore", "3GRestore", "3GAbnormal", "SIMCardAbnormal", "SIMCardRestore", "illegalAccess", "DCDLost", "IPConflict", "IPCIPconflict", "MCURestart", "GprsMouleFault", "telephoneFault", "wifiAbnormal", "wifiRestore", "RFAbornal", "RFRestore", "detectorOnline", "detectorOffline", "detectorBatteryNormal", "detectorBatteryLow", "dataTrafficOverflow", "wirelessOutputModOffline", "wirelessOutputModOnline", "wirelessRepeaterOffline", "wirelessRepeaterOnline", "triggerOffline", "triggerOnline", "wirelessSirenOffline", "wirelessSirenOnline", "sirenLowPower", "sirenPowerRecovery", "ipcConnectRecovery", "ipcDisconnect", "sendMailFailed", "keyfobLowPower", "keyfobPowerRecovery", "detectorOvertime", "detectorOvertimeRecovery", "wSirenOvertime", "wSirenOvertimeRecovery", "wOutputOvertime", "wOutputOvertimeRecovery", "wRepeaterOvertime", "wRepeaterOvertimeRecovery", "rfJamming", "rfJammingRecovery", "batteryMiss", "batteryMissRecovery", "wiredNetAbnormal", "wiredNetRestore", "ARCUploadFailed", "ARCUploadRecovery", "wirelessKeypadOffline", "wirelessKeypadOnline", "wirelessCardReaderOffline", "wirelessCardReaderOnline", "keypadLowPower", "keypadLowPowerRecovery", "cardReaderLowPower", "cardReaderLowPowerRecovery", "wKeypadOvertime", "wKeypadOvertimeRecovery", "wCardReaderOvertime", "wCardReaderOvertimeRecovery", "ATSFailed", "ATSRecovery", "LANPathFailed", "LANPathRecovery", "mobileNetPathFailed", "mobileNetPathRecovery", "ARCUploadSuccessed", "repeaterLowPower", "repeaterLowPowerRecovery", "repeaterBatteryMiss", "repeaterBatteryMissRecovery", "repeaterACLoss", "repeaterACRestore", "relayModOffline", "relayModOnline", "wallSwitchOffline", "wallSwitchOnline", "smartPlugOffline", "smartPlugOnline", "relayModOvertime", "relayModOvertimeRecovery", "wallSwitchOvertime", "wallSwitchOvertimeRecovery", "smartPlugOvertime", "smartPlugOvertimeRecovery", "relayModOvervoltage", "relayModOvervoltageRecovery", "wallSwitchOvervoltage", "wallSwitchOvervoltageRecovery", "wallSwitchOvercurrent", "wallSwitchOvercurrentRecovery", "smartPlugOvervoltage", "smartPlugOvervoltageRecovery", "smartPlugOvercurrent", "smartPlugOvercurrentRecovery", "transmitterOffline", "transmitterOnline", "transmitterLowPower", "transmitterPowerRecovery", "transmitterOvertime", "transmitterOvertimeRecovery", "accelerometerFault", "accelerometerRecovery", "transmitterACLoss", "transmitterBatteryMiss", "networkChange", "powerDepletion", "keypadDisconnected", "keypadConnected", "transmitterOutputShortCircuit", "transmitterOutputShortCircuitRestored", "RS-485AlarmInputModuleConnected", "RS-485AlarmInputModuleDisconnected", "createSocketFailure", "transferDataFailure", "domainNameParseFailure", "mobileNetInitializeAbnormal", "mobileNetOperatingAbnormal", "mobileNetDialAbnormal", "mobileNetCallAbnormal", "mobileNetSMSAbnormal", "wifiInitializeAbnormal", "wifiConnectAbnormal", "wifiSwitchModeAbnormal", "detectorReportExceptionStatus", "wiredOutputModuleDisconnected", "wiredOutputModuleConnected", "netBroken"],
// error o = ["powerOn", "powerOff", "WDTReset", "lowBatteryVoltage", "ACLoss", "ACRestore", "RTCException", "netFailure", "netRestore", "telLineBroken", "telLineRestore", "expanderBusLoss", "expanderBusRestore", "keypadBusLoss", "keypadBusRestore", "sensorFailure", "sensorRestore", "RS485DisConnect", "RS485Connect", "batteryVoltageRestore", "GPRSAbnormal", "GPRSRestore", "3GRestore", "3GAbnormal", "SIMCardAbnormal", "SIMCardRestore", "illegalAccess", "DCDLost", "IPConflict", "IPCIPconflict", "MCURestart", "GprsMouleFault", "telephoneFault", "wifiAbnormal", "wifiRestore", "RFAbornal", "RFRestore", "detectorOnline", "detectorOffline", "detectorBatteryNormal", "detectorBatteryLow", "dataTrafficOverflow", "wirelessOutputModOffline", "wirelessOutputModOnline", "wirelessRepeaterOffline", "wirelessRepeaterOnline", "triggerOffline", "triggerOnline", "wirelessSirenOffline", "wirelessSirenOnline", "sirenLowPower", "sirenPowerRecovery", "ipcConnectRecovery", "ipcDisconnect", "sendMailFailed", "keyfobLowPower", "keyfobPowerRecovery", "detectorOvertime", "detectorOvertimeRecovery", "wSirenOvertime", "wSirenOvertimeRecovery", "wOutputOvertime", "wOutputOvertimeRecovery", "wRepeaterOvertime", "wRepeaterOvertimeRecovery", "rfJamming", "rfJammingRecovery", "batteryMiss", "batteryMissRecovery", "wiredNetAbnormal", "wiredNetRestore", "ARCUploadFailed", "ARCUploadRecovery", "wirelessKeypadOffline", "wirelessKeypadOnline", "wirelessCardReaderOffline", "wirelessCardReaderOnline", "keypadLowPower", "keypadLowPowerRecovery", "cardReaderLowPower", "cardReaderLowPowerRecovery", "wKeypadOvertime", "wKeypadOvertimeRecovery", "wCardReaderOvertime", "wCardReaderOvertimeRecovery", "ATSFailed", "ATSRecovery", "LANPathFailed", "LANPathRecovery", "mobileNetPathFailed", "mobileNetPathRecovery", "ARCUploadSuccessed", "repeaterLowPower", "repeaterLowPowerRecovery", "repeaterBatteryMiss", "repeaterBatteryMissRecovery", "repeaterACLoss", "repeaterACRestore", "relayModOffline", "relayModOnline", "wallSwitchOffline", "wallSwitchOnline", "smartPlugOffline", "smartPlugOnline", "relayModOvertime", "relayModOvertimeRecovery", "wallSwitchOvertime", "wallSwitchOvertimeRecovery", "smartPlugOvertime", "smartPlugOvertimeRecovery", "relayModOvervoltage", "relayModOvervoltageRecovery", "wallSwitchOvervoltage", "wallSwitchOvervoltageRecovery", "wallSwitchOvercurrent", "wallSwitchOvercurrentRecovery", "smartPlugOvervoltage", "smartPlugOvervoltageRecovery", "smartPlugOvercurrent", "smartPlugOvercurrentRecovery", "transmitterOffline", "transmitterOnline", "transmitterLowPower", "transmitterPowerRecovery", "transmitterOvertime", "transmitterOvertimeRecovery", "accelerometerFault", "accelerometerRecovery", "transmitterACLoss", "transmitterBatteryMiss", "networkChange", "powerDepletion", "keypadDisconnected", "keypadConnected", "transmitterOutputShortCircuit", "transmitterOutputShortCircuitRestored", "RS-485AlarmInputModuleConnected", "RS-485AlarmInputModuleDisconnected", "createSocketFailure", "transferDataFailure", "domainNameParseFailure", "mobileNetInitializeAbnormal", "mobileNetOperatingAbnormal", "mobileNetDialAbnormal", "mobileNetCallAbnormal", "mobileNetSMSAbnormal", "wifiInitializeAbnormal", "wifiConnectAbnormal", "wifiSwitchModeAbnormal", "detectorReportExceptionStatus", "R3ReceiverConnected", "R3ReceiverDisconnected", "RXReceiverConnected", "RXReceiverDisconnected", "wiredOutputModuleDisconnected", "wiredOutputModuleConnected", "netBroken"],

// alarm t = ["shortCircuit", "brokenCircuit", "alarmReset", "alarmNormal", "passwordError", "idCardIllegally", "keyPADRemove", "keyPADRemoveRestore", "UrgencyBtnON", "UrgencyBtnOFF", "virtualDefenceBandit", "virtualDefenceFire", "virtualDefenceUrgent", "motDetStart", "motDetStop", "hideAlarmStart", "hideAlarmStop", "UPSAlarm", "UPSAlarmRestore", "electricityMeterAlarm", "electricityMeterAlarmRestore", "switchPowerAlarm", "switchPowerAlarmRestore", "transformerTempAlarm", "transformerTempAlarmRestore", "tempHumiAlarm", "tempHumiAlarmRestore", "GasDetectSys", "GasDetectSysRestore", "waterLevelSensorAlarm", "waterLevelSensorAlarmRestore", "dustNoiseAlarm", "dustNoiseAlarmRestore", "environmentalLogger", "environmentalLoggerAlarm", "triggerTemper", "triggerTemperRestore", "consult", "consultRestore", "wirelessOutputModTamperEvident", "wirelessOutputModTamperEvidentReset", "wirelessRepeaterTamperEvident", "wirelessRepeaterTamperEvidentReset", "wirelessSirenTamperEvident", "wirelessSirenTamperEvidentReset", "wirelessKeypadTamperEvident", "wirelessKeypadTamperEvidentReset", "wirelessCardReaderTamperEvident", "wirelessCardReaderTamperEvidentReset", "medicalAlarm", "medicalAlarmRestored", "instantAlarm", "instantAlarmRestored", "fireAlarm", "fireAlarmRestored", "silentPanicAlarm", "audiblePanicAlarm", "audiblePanicAlarmRestored", "timeoutAlarm", "timeoutAlarmRestored", "panicAlarm", "burglaryAlarm", "burglaryAlarmRestored", "perimeterAlarm", "perimeterAlarmRestored", "delayAlarm", "delayAlarmRestored", "gasLeakageAlarm", "gasLeakageAlarmRestored", "interiorBurglaryAlarm", "interiorBurglaryRestored", "24HAlarm", "24HAlarmRestored", "virtualDefenceMedicineAlarm", "mcInput1Alarm", "mcInput2Alarm", "mcInput1Tamper", "mcInput2Tamper", "mcInput1AlarmRestored", "mcInput2AlarmRestored", "mcInput1TamperRestored", "mcInput2TamperRestored", "devRemove", "devRemoveRestore", "24HZoneAlarm", "24HZoneRestored", "relayModTamperInputAlarm", "relayModTamperInputRestored", "TransmitterTamperEvident", "TransmitterTamperEvidentReset", "displacementAlarm", "displacementAlarmRestored", "ShelterAlarm", "ShelterAlarmRestored", "ConfirmedAlarm", "ConfirmedAlarmRestored", "fieldDetectionStart", "fieldDetectionStop", "lineCrossingAlarm", "lineCrossingAlarmRestored", "regionEntranceStart", "regionExitingStart", "fireSourceAlarm", "fireSourceAlarmRestored", "highTemperaturePreAlarm", "highTemperaturePreAlarmRestored", "highTemperatureAlarm", "highTemperatureAlarmRestored", "lowTemperaturePreAlarm", "lowTemperaturePreAlarmRestored", "lowTemperatureAlarm", "lowTemperatureAlarmRestored", "RS-485AlarmInputModuleEvident", "RS-485AlarmInputModuleTamperReset", "wiredSirenTamperEvident", "wiredSirenTamperEvidentReset", "wiredOutputModuleTamperEvident", "wiredOutputModuleTamperEvidentReset", "ZoneFaultAlarm", "ZoneFaultAlarmRestore", "panicAlarmRestored", "silentPanicAlarmRestored"]
*/
bool DB_INSERT_TIME_PARAM(const Device *device,DEV_TIME *time){
    if(getDeviceTimeParam(device->LoginID,time)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
   
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
           // printf("%s\n",time->localTime);
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (timeMode,`localTime`,\
                timeZone,ntp_ipAddress,ntp_port,ntp_synchronizeInterval,ID_Equipement) VALUES (?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,time->timeMode);
                pstmt->setString(2,time->localTime);
                pstmt->setString(3,time->timeZone);
                pstmt->setString(4,time->ipAddress);
                pstmt->setInt(5,time->portNo);
                pstmt->setInt(6,time->synchronizeInterval);
                pstmt->setString(7, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET timeMode=?,`localTime`=?,timeZone=?,ntp_ipAddress=?,ntp_port=?,ntp_synchronizeInterval=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,time->timeMode);
                pstmt->setString(2,time->localTime);
                pstmt->setString(3,time->timeZone);
                pstmt->setString(4,time->ipAddress);
                pstmt->setInt(5,time->portNo);
                pstmt->setInt(6,time->synchronizeInterval);
                pstmt->setString(7, device->ID_DB_EQUIPEMENT);
               // printf("%s\n",sqlQuery.c_str());
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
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
bool DB_UPDATE_TIME_PARAM(const Device *device,DEV_TIME *time,char *resp){
    if(setDeviceTimeParam(device->LoginID,time,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
  
            // check if hik info exist exist 
            sqlQuery = "SELECT 1 FROM `Hik_info_Axpro` WHERE ID_Equipement ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                
                break;
            }
            //insert hik info
            sql::SQLString sqlDatetimeValue = sql::SQLString(time->localTime);
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (timeMode,`localTime`,\
                timeZone,ntp_ipAddress,ntp_port,ntp_synchronizeInterval,ID_Equipement) VALUES (?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,time->timeMode);
                pstmt->setString(2,time->localTime);
                pstmt->setString(3,time->timeZone);
                pstmt->setString(4,time->ipAddress);
                pstmt->setInt(5,time->portNo);
                pstmt->setInt(6,time->synchronizeInterval);
                pstmt->setString(7, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET timeMode=?,`localTime`=?,\
                timeZone=?,ntp_ipAddress=?,ntp_port=?,ntp_synchronizeInterval=? WHERE ID_Equipement =?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,time->timeMode);
                pstmt->setString(2,time->localTime);
                pstmt->setString(3,time->timeZone);
                pstmt->setString(4,time->ipAddress);
                pstmt->setInt(5,time->portNo);
                pstmt->setInt(6,time->synchronizeInterval);
                pstmt->setString(7, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                con->close();
                return true;
            }
            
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