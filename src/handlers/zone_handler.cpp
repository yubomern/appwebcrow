#include "../include/handlers/zone_handler.h"
void ZONE_HANDLER::ZONE_ROUTES_HANDLER(crow::App<crow::CookieParser,CustomSession::Session,crow::CORSHandler>& app){
    CROW_ROUTE(app, "/zones")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        context["path"]="partition";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("zones.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/zone-status")([&](const crow::request& req){
        crow::mustache::context context;
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        context["path"]="zone-status";
        auto page1 = crow::mustache::load("401.html");
        return page1.render(context);
        }
        context["username"]=user_session->name;
        context["lastname"]=user_session->lastname;
        context["role"]=user_session->role;
        auto page = crow::mustache::load("zone-status.html");
        return page.render(context);
    });
    CROW_ROUTE(app, "/zones-status")//
        .methods("POST"_method)
        ([&](const crow::request& req) {
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        
        string serial = x["serial"].s();
        DEV_ZONE_STATUS *status=new DEV_ZONE_STATUS();
        int test=GET_ZONES_STATUS(serial,user_session,status);
        if(test==2){
            
            
            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            if(status->zoneID==-1){
                param["status"] = 3;
                return crow::response{crow::status::OK,param};
            }
            param["status"] = test;
            int i=0;
            int j;
            while(status){
                
            param[i]["subsys"]=status->zoneID;
            param[i]["name"]=status->zoneName;
            param[i]["status"]=status->status;
            param[i]["tamper"]=status->tamperEvident;
            param[i]["shield"]=status->shielded;
            param[i]["bypass"]=status->bypassed;
            param[i]["armed"]=status->armed;
            param[i]["isarming"]=status->isArming;
            param[i]["alarm"]=status->alarm;
            param[i]["charge"]=status->chargeValue;
            param[i]["signal"]=status->signal;
            param[i]["temp"]=status->temperature;
            param[i]["device"]=status->deviceNo;
            param[i]["ver"]=status->version;
            param[i]["charge1"]=status->charge;
            param[i]["model"]=status->model;
            status=status->next;
            i++;
            }
            
            return crow::response{crow::status::OK,param};
        }
        else if(test==-1) {
            
            crow::json::wvalue response;
            response["status"] = test;
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = test;
            return crow::response{crow::status::OK,response};
        }
        
    });
    CROW_ROUTE(app, "/zones")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        
        string serial = x["serial"].s();
        DEV_ZONE *zone=new DEV_ZONE();
        //DEV_DETECTOR *det=new DEV_DETECTOR();
        int test=GET_ZONES_PARAM(serial,user_session,zone);
        if(test==2){
            
            
            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            if(zone->zoneID==-1){
                param["status"] = 3;
                return crow::response{crow::status::OK,param};
            }
            param["status"] = test;
            int i=0;
            vector<int> max=zone->chan;
            while(zone){
                
            param[i]["id"]=zone->zoneID;
            param[i]["name"]=zone->zoneName;
            param[i]["detetype"]=zone->detectorType;
            param[i]["zonetype"]=zone->zoneType;
            param[i]["subsys"]=zone->subSystemNo;
            param[i]["serial"]=zone->detectorSeq;

            param[i]["linkedsys"]=zone->linkageSubSystem;
            param[i]["suppsys"]=zone->supportLinkageSubSystemList;
            param[i]["enter"]=zone->enterDelay;
            param[i]["exit"]=zone->exitDelay;
            param[i]["stay"]=zone->stayArmDelayTime;
            param[i]["siren"]=zone->sirenDelayTime;
            param[i]["stayaway"]=zone->stayAwayEnabled;
            param[i]["chime"]=zone->chimeEnabled;
            param[i]["silent"]=zone->silentEnabled;
            param[i]["warning"]=zone->chimeWarningType;
            param[i]["timeouttype"]=zone->timeoutType;
            param[i]["timeout"]=zone->timeout;
            param[i]["zoneAttrib"]=zone->zoneAttrib;
            /****/
            param[i]["relate"]=zone->relateDetector;
            vector<int> v;
            param[i]["relatedchan"]=v;
            param[i]["maxchan"]=max;
            if(zone->relatedChan){
            param[i]["relator"]=zone->relatedChan->relator;
            param[i]["cameraseq"]=zone->relatedChan->cameraSeq;
            param[i]["relatedchan"]=zone->relatedChan->relatedChan;
            param[i]["cameraname"]=zone->relatedChan->linkageCameraName;
           // param[i]["maxchan"]=max;
            }/****/
            param[i]["knock"]=zone->doubleKnockEnabled;
            param[i]["knocktime"]=zone->doubleKnockTime;
            /****/
            if(zone->crossZone){
            param[i]["asso"]=zone->crossZone->isAssociated;
            param[i]["assozone"]=zone->crossZone->associateZoneCfg;
            param[i]["assochan"]=zone->crossZone->linkageChannelID;
            param[i]["suppzone"]=zone->crossZone->supportAssociatedZone;
            param[i]["alreadyzone"]=zone->crossZone->alreadyAssociatedZone;
            param[i]["suppipc"]=zone->crossZone->supportLinkageChannelID;
            param[i]["alreadyipc"]=zone->crossZone->alreadyLinkageChannelID;
            param[i]["assotime"]=zone->crossZone->associateTime;
            }
            /*****/
            param[i]["pircamsupp"]=v;
            param[i]["pircamzone"]=v;
            if(zone->relatedPIR){
            param[i]["pircamsupp"]=zone->relatedPIR->supportLinkageZones;
            param[i]["pircamzone"]=zone->relatedPIR->linkageZone;
            }
            //
            /*****/
            param[i]["key"]=zone->newKeyZoneTriggerTypeCfg;
            param[i]["zone"]=zone->zoneStatusCfg;
            param[i]["armno"]=zone->armNoBypassEnabled;
            param[i]["report"]=zone->reportSendDelayTime;
            param[i]["reportenabled"]=zone->reportSendDelayTimeEnabled;
            param[i]["armmode"]=zone->armMode;
            param[i]["final"]=zone->finalDoorExitEnabled;
            param[i]["restart"]=zone->timeRestartEnabled;
            //detector param
            /*det->zoneID=zone->zoneID;
            det->detectorType=stringToEnum(string(zone->detectorType));
            DB_INSERT_DETECTOR_PARAM()*/
            zone=zone->next;
            i++;
            }
            
            return crow::response{crow::status::OK,param};
        }
        else if(test==-1) {
            
            crow::json::wvalue response;
            response["status"] = test;
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = test;
            return crow::response{crow::status::OK,response};
        }
        
    });
    CROW_ROUTE(app, "/detector")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        if (!GET_USER_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        
        string serial = x["serial"].s();
        int id=x["id"].i();
        string detector=x["detector"].s();
        DEV_DETECTOR *det=new DEV_DETECTOR();
        det->zoneID=id;
        det->detectorType=stringToEnum(detector);
        int test=GET_DETECTOR_PARAM(serial,user_session,det);
        if(test==2){
            std::vector<crow::json::wvalue> myJsonList;
            crow::json::wvalue param;
            param["status"] = test;
            int i=0;
            //vector<int> max=zone->chan;
            param["led"]=det->LEDEnabled;
            param["heart"]=det->heartBeatInterval;
            param["ex"]=det->exCommPacketLoss;
            if(detector=="panicButton"){
                param["panic"]=det->panicButtonType;
                param["polling"]=det->pollingOptionEnable;
                param["work"]=det->workMode;
                param["trigger"]=det->triggerMode;
                param["asso"]=det->associateRelayCfg;
                param["supp"]=det->supportAssociatedRelay;
            }
            else if(detector=="pircam"){
                param["trinum"]=det->triggerNum;
                param["picreso"]=det->picColorResolution;
                param["picnum"]=det->picNum;
                param["tritime"]=det->triggerTime;
                param["sens"]=det->sensitivityLevel;
            }
            else if(detector=="magnetShockDetector"){
                param["shock"]=det->shockDetectionEnabled;
                param["sens"]=det->sensitivityLevel;
                param["tiltdet"]=det->tiltDetectionEnabled;
                param["tiltang"]=det->tiltAngle;
                param["magnetic"]=det->magneticEnabled;
                param["alarm"]=det->alarmLogic;
                param["same"]=det->sameTriggeredTimeInterva;
                param["input"]=new vector<int>;
                int i=0;
                while(det->inputList){
                    param["input"][i]["enabled"]=det->inputList->enabled;
                    param["input"][i]["id"]=det->inputList->id;
                    param["input"][i]["mode"]=det->inputList->mode;
                    param["input"][i]["pulse"]=det->inputList->pulseNum;
                    param["input"][i]["time"]=det->inputList->timmeout;
                    param["input"][i]["zone"]=det->inputList->zoneID;
                    det->inputList=det->inputList->next;
                    i++;
                }
                }
            else if(detector=="magnetic_Contact"){
                param["magnetic"]=det->magneticEnabled;
                param["input"]=new vector<int>;
                int i=0;
                while(det->inputList){
                    param["input"][i]["enabled"]=det->inputList->enabled;
                    param["input"][i]["id"]=det->inputList->id;
                    param["input"][i]["mode"]=det->inputList->mode;
                    param["input"][i]["pulse"]=det->inputList->pulseNum;
                    param["input"][i]["time"]=det->inputList->timmeout;
                    param["input"][i]["zone"]=det->inputList->zoneID;
                    det->inputList=det->inputList->next;
                    i++;
                }
            }
            else if(detector=="passiveInfraredDetector"){
                param["trilimit"]=det->triggerNumLimited;
                param["sens"]=det->sensitivityLevel;
            }

            return crow::response{crow::status::OK,param};
        }
        else if(test==-1) {
            
            crow::json::wvalue response;
            response["status"] = test;
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = test;
            return crow::response{crow::status::OK,response};
        }
        
    });
    CROW_ROUTE(app, "/update-zone")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        int test=-1;
        string serial=x["serial"].s();
        char *resp=new char[128];
        DEV_ZONE *zone=new DEV_ZONE();
        string type=x["type"].s();
        zone->zoneID=x["id"].i();
        strcpy(zone->zoneName,string(x["name"].s()).c_str());
        strcpy(zone->zoneType,type.c_str());
        zone->sirenDelayTime=x["sirendelay"].i();
        strcpy(zone->detectorSeq,string(x["seq"].s()).c_str());
        zone->relateDetector=x["relate"].i();
        strcpy(zone->detectorType,string(x["detectortype"].s()).c_str());
        strcpy(zone->armMode,string(x["armmode"].s()).c_str());
        zone->relatedChan=new RelatedChan();
        strcpy(zone->relatedChan->relator,string(x["relator"].s()).c_str());
        zone->relatedChan->relatedChan=x["relatechan"].i();
        zone->relatedPIR=new RelatedPIRCAM();
        int s=x["relatepircam"].i();
        if(s>-1)
            zone->relatedPIR->linkageZone.push_back(s);
        int i=0;
        while(i<x["subsys"].size()){
            zone->linkageSubSystem.push_back(x["subsys"][i].i());
            i++;
        }
        if(type=="Instant"){
            zone->silentEnabled=x[type]["silent"].b();
            zone->chimeEnabled=x[type]["chime"].b();
            strcpy(zone->chimeWarningType,string(x[type]["chimetype"].s()).c_str());
            zone->stayAwayEnabled=x[type]["stayaway"].b();
            zone->doubleKnockEnabled=x[type]["knock"].b();
            zone->doubleKnockTime=x[type]["knocktime"].i();
            zone->crossZone=new CrossZoneCfg();
            zone->crossZone->isAssociated=x[type]["asso"].i();
            zone->crossZone->associateTime=x[type]["assotime"].i();
            if(x[type]["assochan"].size()==1)
            zone->crossZone->linkageChannelID.push_back(x[type]["assochan"][0].i());
            else if(x[type]["assozone"].size()==1)
            zone->crossZone->associateZoneCfg.push_back(x[type]["assozone"][0].i());
            zone->armNoBypassEnabled=x[type]["armno"].b();

        }
        else if(type=="Delay"){
            zone->silentEnabled=x[type]["silent"].b();
            zone->chimeEnabled=x[type]["chime"].b();
            strcpy(zone->chimeWarningType,string(x[type]["chimetype"].s()).c_str());
            zone->stayAwayEnabled=x[type]["stayaway"].b();
            zone->enterDelay=x[type]["enter"].i();
            zone->exitDelay=x[type]["exit"].i();
            zone->stayArmDelayTime=x[type]["stay"].i();
            zone->crossZone=new CrossZoneCfg();
            zone->crossZone->isAssociated=x[type]["asso"].i();
            zone->crossZone->associateTime=x[type]["assotime"].i();
            if(x[type]["assochan"].size()==1)
            zone->crossZone->linkageChannelID.push_back(x[type]["assochan"][0].i());
            else if(x[type]["assozone"].size()==1)
            zone->crossZone->associateZoneCfg.push_back(x[type]["assozone"][0].i());
            zone->finalDoorExitEnabled=x[type]["finaldoor"].b();
            zone->timeRestartEnabled=x[type]["timerestart"].b();
            zone->reportSendDelayTimeEnabled=x[type]["reportenabled"].b();
            zone->reportSendDelayTime=x[type]["report"].i();
        }
        else if(type=="Follow"){
            zone->silentEnabled=x[type]["silent"].b();
            zone->chimeEnabled=x[type]["chime"].b();
            strcpy(zone->chimeWarningType,string(x[type]["chimetype"].s()).c_str());
            zone->stayAwayEnabled=x[type]["stayaway"].b();
        }
        else if(type=="24h"){
            zone->silentEnabled=x[type]["silent"].b();
            zone->doubleKnockEnabled=x[type]["knock"].b();
            zone->doubleKnockTime=x[type]["knocktime"].i();
            zone->crossZone=new CrossZoneCfg();
            zone->crossZone->isAssociated=x[type]["asso"].i();
            zone->crossZone->associateTime=x[type]["assotime"].i();
            if(x[type]["assochan"].size()==1)
            zone->crossZone->linkageChannelID.push_back(x[type]["assochan"][0].i());
            else if(x[type]["assozone"].size()==1)
            zone->crossZone->associateZoneCfg.push_back(x[type]["assozone"][0].i());
        }
        else if(type=="Emergency" || type=="Fire" || type=="Gas" || type=="Medical"){
            zone->silentEnabled=x[type]["silent"].b();
        }
        else if(type=="Timeout"){
            zone->silentEnabled=x[type]["silent"].b();
            zone->timeout=x[type]["timeout"].i();
            strcpy(zone->timeoutType,string(x[type]["timeouttype"].s()).c_str());
            zone->crossZone=new CrossZoneCfg();
            zone->crossZone->isAssociated=x[type]["asso"].i();
            zone->crossZone->associateTime=x[type]["assotime"].i();
            if(x[type]["assochan"].size()==1)
            zone->crossZone->linkageChannelID.push_back(x[type]["assochan"][0].i());
            else if(x[type]["assozone"].size()==1)
            zone->crossZone->associateZoneCfg.push_back(x[type]["assozone"][0].i());
        }
        else if(type=="key"){
            zone->silentEnabled=x[type]["silent"].b();
            strcpy(zone->newKeyZoneTriggerTypeCfg,string(x[type]["newkey"].s()).c_str());
            strcpy(zone->zoneStatusCfg,string(x[type]["zonestatus"].s()).c_str());
        }
        else if(type=="Non-Alarm"){
            zone->chimeEnabled=x[type]["chime"].b();
            strcpy(zone->chimeWarningType,string(x[type]["chimetype"].s()).c_str());
        }
        test=UPDATE_ZONE_PARAM(serial,user_session,zone,resp);
        if(test>=0){
            
            crow::json::wvalue response;
            response["status"] = string(resp);
            response["output"] = test;
            return crow::response{crow::status::OK, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = string(resp);
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
            
    });
    CROW_ROUTE(app, "/update-detector")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        int test=-1;
        string serial=x["serial"].s();
        int id=x["id"].i();
        string detector=x["detector"].s();
        DEV_DETECTOR *det=new DEV_DETECTOR();
        det->zoneID=id;
        det->detectorType=stringToEnum(detector);
        det->exCommPacketLoss=x["ex"].i();
        det->LEDEnabled=x["led"].b();
        det->heartBeatInterval=x["heart"].i();
        if(detector=="panicButton"){
            strcpy(det->workMode,string(x["work"].s()).c_str());
            strcpy(det->triggerMode,string(x["trigger"].s()).c_str());
            det->pollingOptionEnable=x["polling"].b();
            if(x["asso"].i()>-1)
                det->associateRelayCfg.push_back(x["asso"].i());
        }
        else if(detector=="pircam"){
            det->triggerNum=x["trinum"].i();
            det->triggerTime=x["tritime"].i();
            strcpy(det->picColorResolution,string(x["picreso"].s()).c_str());
            det->picNum=x["picnum"].i();
            strcpy(det->sensitivityLevel,string(x["sens"].s()).c_str());
        }
        else if(detector=="magnetShockDetector"){
            det->shockDetectionEnabled=x["shock"].b();
            strcpy(det->sensitivityLevel,string(x["sens"].s()).c_str());
            det->tiltDetectionEnabled=x["tiltdet"].b();
            det->tiltAngle=x["tiltang"].i();
            det->magneticEnabled=x["magnetic"].b();
            det->sameTriggeredTimeInterva=x["same"].i();
            strcpy(det->alarmLogic,string(x["alarm"].s()).c_str());
            if(x["input"].size()>0){
                det->inputList=new Input();
                det->inputList->id=x["input"][0]["id"].i();
                det->inputList->enabled=x["input"][0]["enabled"].b();
                det->inputList->timmeout=x["input"][0]["time"].i();
                det->inputList->pulseNum=x["input"][0]["pulse"].i();
                strcpy(det->inputList->mode,string(x["input"][0]["mode"].s()).c_str());
            }
            }
        else if(detector=="magnetic_Contact"){
            det->magneticEnabled=x["magnetic"].b();
            //printf("ss %d\n",x["input"].size());
            if(x["input"].size()>0){
                det->inputList=new Input();
                det->inputList->id=x["input"][0]["id"].i();
                det->inputList->enabled=x["input"][0]["enabled"].b();
                det->inputList->timmeout=x["input"][0]["time"].i();
                det->inputList->pulseNum=x["input"][0]["pulse"].i();
                strcpy(det->inputList->mode,string(x["input"][0]["mode"].s()).c_str());
            }
        }
        else if(detector=="passiveInfraredDetector"){
            det->triggerNumLimited=x["trilimit"].i();
            strcpy(det->sensitivityLevel,string(x["sens"].s()).c_str());
        }
        char *resp=new char[128];
        test=UPDATE_DETECTOR_PARAM(serial,user_session,det,resp);
        if(test>=0){
            
            crow::json::wvalue response;
            response["status"] = string(resp);
            response["output"] = test;
            return crow::response{crow::status::OK, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = string(resp);
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
            
    });
    CROW_ROUTE(app, "/add-zone")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        int test=-1;
        DEV_ZONE *zone=new DEV_ZONE();
        strcpy(zone->detectorSeq,string(x["zoneSerial"].s()).c_str());
        strcpy(zone->detectorType,string(x["model"].s()).c_str());
        string serial=x["serial"].s();
        char *resp=new char[128];
        test=ADD_ZONE(serial,user_session,zone,resp);
        if(test==2){
        
        
        std::vector<crow::json::wvalue> myJsonList;
        crow::json::wvalue param;
        if(zone->zoneID==-1){
            param["status"] = 3;
            return crow::response{crow::status::OK,param};
        }
        param["status"] = test;
        vector<int> max=zone->chan;     
        param["id"]=zone->zoneID;
        param["name"]=zone->zoneName;
        param["detetype"]=zone->detectorType;
        param["zonetype"]=zone->zoneType;
        param["subsys"]=zone->subSystemNo;
        param["serial"]=zone->detectorSeq;

        param["linkedsys"]=zone->linkageSubSystem;
        param["suppsys"]=zone->supportLinkageSubSystemList;
        param["enter"]=zone->enterDelay;
        param["exit"]=zone->exitDelay;
        param["stay"]=zone->stayArmDelayTime;
        param["siren"]=zone->sirenDelayTime;
        param["stayaway"]=zone->stayAwayEnabled;
        param["chime"]=zone->chimeEnabled;
        param["silent"]=zone->silentEnabled;
        param["warning"]=zone->chimeWarningType;
        param["timeouttype"]=zone->timeoutType;
        param["timeout"]=zone->timeout;
        param["zoneAttrib"]=zone->zoneAttrib;
        /****/
        param["relate"]=zone->relateDetector;
        vector<int> v;
        param["relatedchan"]=v;
        param["maxchan"]=max;
        if(zone->relatedChan){
        param["relator"]=zone->relatedChan->relator;
        param["cameraseq"]=zone->relatedChan->cameraSeq;
        param["relatedchan"]=zone->relatedChan->relatedChan;
        param["cameraname"]=zone->relatedChan->linkageCameraName;
        // param["maxchan"]=max;
        }/****/
        param["knock"]=zone->doubleKnockEnabled;
        param["knocktime"]=zone->doubleKnockTime;
        /****/
        if(zone->crossZone){
        param["asso"]=zone->crossZone->isAssociated;
        param["assozone"]=zone->crossZone->associateZoneCfg;
        param["assochan"]=zone->crossZone->linkageChannelID;
        param["suppzone"]=zone->crossZone->supportAssociatedZone;
        param["alreadyzone"]=zone->crossZone->alreadyAssociatedZone;
        param["suppipc"]=zone->crossZone->supportLinkageChannelID;
        param["alreadyipc"]=zone->crossZone->alreadyLinkageChannelID;
        param["assotime"]=zone->crossZone->associateTime;
        }
        /*****/
        param["pircamsupp"]=v;
        param["pircamzone"]=v;
        if(zone->relatedPIR){
        param["pircamsupp"]=zone->relatedPIR->supportLinkageZones;
        param["pircamzone"]=zone->relatedPIR->linkageZone;
        }
        //
        /*****/
        param["key"]=zone->newKeyZoneTriggerTypeCfg;
        param["zone"]=zone->zoneStatusCfg;
        param["armno"]=zone->armNoBypassEnabled;
        param["report"]=zone->reportSendDelayTime;
        param["reportenabled"]=zone->reportSendDelayTimeEnabled;
        param["armmode"]=zone->armMode;
        param["final"]=zone->finalDoorExitEnabled;
        param["restart"]=zone->timeRestartEnabled;
        //detector param
        /*det->zoneID=zone->zoneID;
        det->detectorType=stringToEnum(string(zone->detectorType));
        DB_INSERT_DETECTOR_PARAM()*/
        param["output"]=test;
        return crow::response{crow::status::OK,param};
    }
    else if(test==-1) {
        
        crow::json::wvalue response;
        response["status"] = resp;
        return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
    }
    else {
        
        crow::json::wvalue response;
        response["status"] = test;
        response["output"]=test;
        return crow::response{crow::status::OK,response};
    }
            
    });
    CROW_ROUTE(app, "/bypass-zone")
        .methods("POST"_method)
        ([&](const crow::request& req) {
        
        if (!GET_LEVEL2_SESSION(req,app,user_session)) {
        // user is not authenticated
        return crow::response(crow::status::UNAUTHORIZED);
        }
        // Extract data from request body
        std::cout << "Received request body: " << req.body << std::endl;
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(crow::status::BAD_REQUEST); // same as crow::response(400)
        int test=-1;
        string serial=x["serial"].s();
        char *resp=new char[128];
        int cmd=x["cmd"].i();
        int zoneID=x["id"].i();
        test=ZONE_BYPASS(serial,user_session,zoneID,cmd,resp);
        if(test>=0){
            
            crow::json::wvalue response;
            response["status"] = string(resp);
            response["output"] = test;
            return crow::response{crow::status::OK, response};
        }
        else {
            
            crow::json::wvalue response;
            response["status"] = string(resp);
            return crow::response{crow::status::INTERNAL_SERVER_ERROR, response};
        }
            
    });
 
}