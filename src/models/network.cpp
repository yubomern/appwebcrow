
#include "../include/models/network.h"
using namespace rapidxml;
/**********************************/
/*Network Interface*/
bool getDeviceNetworkCfgCap(const LONG lLoginID){
    char url[]="GET /ISAPI/System/Network/interfaces/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_Cap_NetworkInterfaceList.xml")) return true;
    return false;
}
int getDeviceAllNetworkParam(const LONG lLoginID,DEV_NETWORK* network){
    if(getDeviceNetworkCfgCap(lLoginID)){
        string url="GET /ISAPI/System/Network/interfaces";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_NetworkInterfaceList.xml",2,&msg);
        DEV_NETWORK *network_p;
        //printf("message\n%s\n",msg);
        network_p=network;
        if(msg){
            try{
                xml_node<> *root_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                root_node=doc.first_node("NetworkInterfaceList");
                if(root_node){
                    for(xml_node<> *network_node=root_node->first_node("NetworkInterface");network_node;network_node=network_node->next_sibling()){
                    if(network_p==nullptr){
                        DEV_NETWORK newNetwork={};
                        network_p=&newNetwork;
                        network->next=network_p;
                    }
                    if(network_node->first_node("id")) 
                        network_p->id=atoi(network_node->first_node("id")->value());
                    //addesses
                    xml_node<> *addr=network_node->first_node("IPAddress");
                    if(addr){
                        if(addr->first_node("ipVersion"))
                            strcpy(network_p->ipVer,addr->first_node("ipVersion")->value());
                        if(addr->first_node("addressingType"))
                            strcpy(network_p->type,addr->first_node("addressingType")->value());
                        if(addr->first_node("ipAddress"))
                            strcpy(network_p->ip,addr->first_node("ipAddress")->value());
                        if(addr->first_node("subnetMask"))
                            strcpy(network_p->mask,addr->first_node("subnetMask")->value());
                        /// gateway
                        xml_node<> * gate_node=addr->first_node("DefaultGateway");
                        if(gate_node){
                            if(gate_node->first_node("ipAddress"))
                                strcpy(network_p->gateway,gate_node->first_node("ipAddress")->value());
                        }
                        /// dns1
                        xml_node<> * dns1_node=addr->first_node("PrimaryDNS");
                        if(dns1_node){
                            if(dns1_node->first_node("ipAddress"))
                                strcpy(network_p->dns1,dns1_node->first_node("ipAddress")->value());
                        }
                        /// dns2
                        xml_node<> * dns2_node=addr->first_node("SecondaryDNS");
                        if(dns2_node){
                            if(dns2_node->first_node("ipAddress"))
                                strcpy(network_p->dns2,dns2_node->first_node("ipAddress")->value());
                        }
                    }
                    //link
                    xml_node<> * link_node=network_node->first_node("Link");
                    if(link_node){
                        if(link_node->first_node("MACAddress"))
                            strcpy(network_p->MAC,link_node->first_node("MACAddress")->value());
                    }
                    network_p=network_p->next;
                }
                getAllProtocolParam(lLoginID,network);
                return 1;
                }
            }
            catch (const rapidxml::parse_error& e){
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
                //return 0;
            }
            }
        
    /*char url1[]="GET /ISAPI/Security/adminAccesses";
    char *msg1=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url1,"./xml/XML_NetworkInterfaceList.xml",2,&msg1);
    //printf("message\n%s\n",msg1);    
    ////
    char url2[]="GET /ISAPI/System/Network/interfaces/1/ieee802.1x";
    char *msg2=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url2,"./xml/XML_NetworkInterfaceList.xml",2,&msg2);
    //printf("message\n%s\n",msg2); 
    ////
    char url3[]="GET /ISAPI/System/Network/interfaces/2/ieee802.1x";
    char *msg3=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url3,"./xml/XML_NetworkInterfaceList.xml",2,&msg3);
    //printf("message\n%s\n",msg3);
    //////
    char url4[]="GET /ISAPI/System/Network/EZVIZ";
    char *msg4=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url4,"./xml/XML_NetworkInterfaceList.xml",2,&msg4);
    //printf("message\n%s\n",msg4);
    //////
    char url5[]="GET /ISAPI/System/Network/interfaces/1/wireless";
    char *msg5=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url5,"./xml/XML_NetworkInterfaceList.xml",2,&msg5);
    //printf("message\n%s\n",msg5);
    //////
    char url6[]="GET /ISAPI/System/Network/interfaces/2/wireless";
    char *msg6=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url6,"./xml/XML_NetworkInterfaceList.xml",2,&msg6);
    //printf("message\n%s\n",msg6);
    /////
    char url7[]="GET /ISAPI/System/Software/channels/1";
    char *msg7=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url7,"./xml/XML_NetworkInterfaceList.xml",2,&msg7);
    //printf("message\n%s\n",msg7);
    /////
    char url8[]="GET /ISAPI/System/Software/channels/2";
    char *msg8=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url8,"./xml/XML_NetworkInterfaceList.xml",2,&msg8);
    //printf("message\n%s\n",msg8);
    /////////////
    char url9[]="GET /ISAPI/System/Network/SIP";
    char *msg9=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url9,"./xml/XML_NetworkInterfaceList.xml",2,&msg9);
    //printf("message\n%s\n",msg9);*/
    }
    return 0;
}
int  getDeviceNetworkParam(const LONG lLoginID, const int id,DEV_NETWORK* network){
    if(getDeviceNetworkCfgCap(lLoginID)){
        string str="GET /ISAPI/System/Network/interfaces/"+to_string(id)+"?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str.c_str(),"./xml/XML_NetworkInterfaceList.xml",2,&msg);
        //printf("message\n%s\n",msg);
        if(msg!=nullptr){
            try{
                xml_node<> *network_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                network_node=doc.first_node("NetworkInterface");
                if(network_node){
                
                    if(network_node->first_node("id")) 
                        network->id=atoi(network_node->first_node("id")->value());
                     //addesses
                    xml_node<> *addr=network_node->first_node("IPAddress");
                    if(addr){
                        if(addr->first_node("ipVersion"))
                            strcpy(network->ipVer,addr->first_node("ipVersion")->value());
                        if(addr->first_node("addressingType"))
                            strcpy(network->type,addr->first_node("addressingType")->value());
                        if(addr->first_node("ipAddress"))
                            strcpy(network->ip,addr->first_node("ipAddress")->value());
                        if(addr->first_node("subnetMask"))
                            strcpy(network->mask,addr->first_node("subnetMask")->value());
                        /// gateway
                        xml_node<> * gate_node=addr->first_node("DefaultGateway");
                        if(gate_node){
                            if(gate_node->first_node("ipAddress"))
                                strcpy(network->gateway,gate_node->first_node("ipAddress")->value());
                        }
                        /// dns1
                        xml_node<> * dns1_node=addr->first_node("PrimaryDNS");
                        if(dns1_node){
                            if(dns1_node->first_node("ipAddress"))
                                strcpy(network->dns1,dns1_node->first_node("ipAddress")->value());
                        }
                        /// dns2
                        xml_node<> * dns2_node=addr->first_node("SecondaryDNS");
                        if(dns2_node){
                            if(dns2_node->first_node("ipAddress"))
                                strcpy(network->dns2,dns2_node->first_node("ipAddress")->value());
                        }
                    }
                    //link
                    xml_node<> * link_node=network_node->first_node("Link");
                    if(link_node){
                        if(link_node->first_node("MACAddress"))
                            strcpy(network->MAC,link_node->first_node("MACAddress")->value());
                    }
                    return 1;
                }
            }
            catch (const rapidxml::parse_error& e)
            {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
                return 0;
            }
            
        }
        
    }
    return 0;

}
int setDeviceNetworkParam(const LONG lLoginID,const DEV_NETWORK *net,char *resp){
    if(getDeviceNetworkCfgCap(lLoginID)){
        string str="PUT /ISAPI/System/Network/interfaces/"+to_string(net->id)+"/ipAddress";
        //printf("message\n%s\n",msg);
        /*FILE *p_file=fopen("./xml/XML_NetworkInterfaceList.xml","rb");
        fseek(p_file,0,SEEK_END);
        long size=ftell(p_file);
        fclose(p_file);
        char buffer[size];
        sprintf(buffer,"<IPAddress><ipVersion>%s</ipVersion>\
        <addressingType>%s</addressingType>\
        <ipAddress>%s</ipAddress>\
        <subnetMask>%s</subnetMask>\
        <DefaultGateway><ipAddress>%s</ipAddress></DefaultGateway>\
        <PrimaryDNS><ipAddress>%s</ipAddress></PrimaryDNS>\
        <SecondaryDNS><ipAddress>%s</ipAddress></SecondaryDNS></IPAddress>",
        net->ipVer,net->type,net->ip,net->mask,net->gateway,net->dns1,net->dns2);*/
        xml_document<> doc;
        xml_node<>* root = doc.allocate_node(node_element, "IPAddress");
        doc.append_node(root);
        xml_node<>* child = doc.allocate_node(node_element, "ipVersion",net->ipVer);
        root->append_node(child);
        xml_node<>* child1 = doc.allocate_node(node_element, "addressingType",net->type);
        root->append_node(child1);
        xml_node<>* child2 = doc.allocate_node(node_element, "ipAddress",net->ip);
        root->append_node(child2);
        xml_node<>* child3 = doc.allocate_node(node_element, "subnetMask",net->mask);
        root->append_node(child3);
        xml_node<>* child4 = doc.allocate_node(node_element, "DefaultGateway");
        root->append_node(child4);
        xml_node<>* child41 = doc.allocate_node(node_element, "ipAddress",net->gateway);
        child4->append_node(child41);
        xml_node<>* child5 = doc.allocate_node(node_element, "PrimaryDNS");
        root->append_node(child5);
        xml_node<>* child51 = doc.allocate_node(node_element, "ipAddress",net->dns1);
        child5->append_node(child51);
        xml_node<>* child6 = doc.allocate_node(node_element, "SecondaryDNS");
        root->append_node(child6);
        xml_node<>* child61 = doc.allocate_node(node_element, "ipAddress",net->dns2);
        child6->append_node(child61);
        std::string xml_as_string;
        rapidxml::print(std::back_inserter(xml_as_string), doc);
        char *msg=nullptr;
        NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
        //printf("response \n%s\n",msg);
        return getXmlResponse(msg,resp);
       
    }
    return 0;
}
/*****Protocol Access*****/
//Get configuration capability of protocol access
bool getProtocolCap(const LONG lLoginID){
    char url[]="GET /ISAPI/Security/adminAccesses/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_Cap_NetworkInterfaceList.xml")) return true;
    return false;
}
//Get access parameters of multiple protocols
int getAllProtocolParam(const LONG lLoginID,DEV_NETWORK *net){
    if(getProtocolCap(lLoginID)){
        string url="GET /ISAPI/Security/adminAccesses";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_NetworkInterfaceList.xml",2,&msg);
        //cerr<<msg<<endl;
        if(msg){
            try{
                xml_node<> *root_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                root_node=doc.first_node("AdminAccessProtocolList");
                if(root_node){
                    /*DEV_PROTOCOL *current,*previous;
                    current=net->protocol;
                    previous=net->protocol;*/
                    for(xml_node<> *network_node=root_node->first_node("AdminAccessProtocol");network_node;network_node=network_node->next_sibling()){
                        /*if(current==nullptr){
                        current=new DEV_PROTOCOL();
                        previous->next=current;
                        previous=current;
                        }*/
                        /*if(network_node->first_node("id"))
                            current->id=atoi(network_node->first_node("id")->value());
                        if(network_node->first_node("portNo"))
                            current->portNo=atoi(network_node->first_node("portNo")->value());
                        if(network_node->first_node("protocol"))
                            strcpy(current->protocol,network_node->first_node("protocol")->value());
                        current=current->next;*/
                        if(network_node->first_node("protocol") && string(network_node->first_node("protocol")->value())=="HTTP"){
                            if(network_node->first_node("portNo"))
                                net->protocolHTTP=atoi(network_node->first_node("portNo")->value());
                            return 1;
                        }
                    }
                    //return 1;
                }
            }
            catch (const rapidxml::parse_error& e)
            {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
                //return 0;
            }
        }
    }
    return 0;
}
// set access parameters of one protocol
int setProtocolParam(const LONG lLoginID,DEV_NETWORK *net,char *resp){

}
/*Operation and Control Capability*/
bool getDeviceControlCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/control/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_HostControlCap.txt")) return true;
    return false;
}

/* printf structures */
void printNetwork(DEV_NETWORK *net){
    while(net){
        printf("ip id: %d\n",net->id);
        printf("ip version: %s\n",net->ipVer);
        printf("ip type: %s\n",net->type);
        printf("ip address: %s\n",net->ip);
        printf("ip mask: %s\n",net->mask);
        printf("ip dns1: %s\n",net->dns1);
        printf("ip dns2: %s\n",net->dns2);
        printf("ip mac: %s\n",net->MAC);
        printf("ip gateway: %s\n",net->gateway);
        net=net->next;
    }
    
}

/*Alarm Receiving Center Configuration*/
bool getDeviceARCCfgCap(const LONG lLoginID){
    
    char url[]="GET /ISAPI/SecurityCP/Configuration/ARC/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_ARCCap.txt")) return true;
    return false;
}
int getDeviceAllARCParm(const LONG lLoginID, DEV_ARC* devARC){
    if(getDeviceARCCfgCap(lLoginID)){
        char url[]="GET /ISAPI/SecurityCP/Configuration/ARC?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./json/JSON_List_ARC.txt",1,&msg);
        DEV_ARC *devARC_p=devARC;
        DEV_ARC *devARC_prev=devARC;
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
        const Json::Value values=root["List"];
        int size=values.size();
        if(size==0) return 1;
        int i=0;
        while(i<size){
            if(devARC_p==nullptr){
                DEV_ARC *newARC = new DEV_ARC();
                devARC_p=newARC;
                devARC_prev->next=devARC_p;
                devARC_prev=devARC_p;
            }
            
            if(values[i].isMember("ARC")){
                
            devARC_p->id=values[i]["ARC"]["id"].asInt();
            //printf("arc %d\n",devARC_p->id);
            devARC_p->enabled=values[i]["ARC"]["enabled"].asInt();
            devARC_p->spareEnabled=values[i]["ARC"]["spareEnabled"].asInt();
            
            if(values[i]["ARC"].isMember("addrType"))
                strcpy(devARC_p->addrType,values[i]["ARC"]["addrType"].asCString());
            if(values[i]["ARC"].isMember("ipVersion"))
                strcpy(devARC_p->ipVersion,values[i]["ARC"]["ipVersion"].asCString());
            if(values[i]["ARC"].isMember("hostName"))
                strcpy(devARC_p->hostName,values[i]["ARC"]["hostName"].asCString());
            if(values[i]["ARC"].isMember("ipAddress"))
                strcpy(devARC_p->ipAddress,values[i]["ARC"]["ipAddress"].asCString());
            if(values[i]["ARC"].isMember("centerAccount"))
                strcpy(devARC_p->centerAccount,values[i]["ARC"]["centerAccount"].asCString());
            if(values[i]["ARC"].isMember("protocol"))
                strcpy(devARC_p->protocol,values[i]["ARC"]["protocol"].asCString());
            if(values[i]["ARC"].isMember("protocolVersion"))
                strcpy(devARC_p->protocolVersion,values[i]["ARC"]["protocolVersion"].asCString());
            if(values[i]["ARC"].isMember("transMode"))
                strcpy(devARC_p->transMode,values[i]["ARC"]["transMode"].asCString());
            if(values[i]["ARC"].isMember("company"))
                strcpy(devARC_p->company,values[i]["ARC"]["company"].asCString());
            if(values[i]["ARC"].isMember("pircamUploadMode"))
                strcpy(devARC_p->pircamUploadMode,values[i]["ARC"]["pircamUploadMode"].asCString());
            devARC_p->timeStampGMTEnabled=values[i]["ARC"]["timeStampGMTEnabled"].asInt();
            devARC_p->alarmRecheckEnabled=values[i]["ARC"]["alarmRecheckEnabled"].asInt();
            devARC_p->port=values[i]["ARC"]["port"].asInt();
            devARC_p->timeout=values[i]["ARC"]["timeout"].asInt();
            devARC_p->retryTime=values[i]["ARC"]["retryTime"].asInt();
            devARC_p->periodicTestTimeCfg=values[i]["ARC"]["periodicTestTimeCfg"].asInt();
            devARC_p->periodicTestEnabled=values[i]["ARC"]["periodicTestEnabled"].asInt();
            }
            i++;
            devARC_p=devARC_p->next;
            
        }
        //printf("message\n%s\n",msg);
        return 1;
        }
        
    }
    return 0;
}
int getDeviceARCParam(const LONG lLoginID,const int id, DEV_ARC* devARC){
    if(getDeviceARCCfgCap(lLoginID)){
        string str="GET /ISAPI/SecurityCP/Configuration/ARC/"+to_string(id)+"?format=json";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str.c_str(),"./json/JSON_List_ARC.txt",1,&msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
        const Json::Value values=root["ARC"];
        devARC->id=values["id"].asInt();
        devARC->enabled=values["enabled"].asInt();
        devARC->spareEnabled=values["spareEnabled"].asInt();
        
        if(values.isMember("addrType"))
            strcpy(devARC->addrType,values["addrType"].asCString());
        if(values.isMember("ipVersion"))
            strcpy(devARC->ipVersion,values["ipVersion"].asCString());
        if(values.isMember("hostName"))
            strcpy(devARC->hostName,values["hostName"].asCString());
        if(values.isMember("ipAddress"))
            strcpy(devARC->ipAddress,values["ipAddress"].asCString());
        if(values.isMember("centerAccount"))
            strcpy(devARC->centerAccount,values["centerAccount"].asCString());
        if(values.isMember("protocol"))
            strcpy(devARC->protocol,values["protocol"].asCString());
        if(values.isMember("protocolVersion"))
            strcpy(devARC->protocolVersion,values["protocolVersion"].asCString());
        if(values.isMember("transMode"))
            strcpy(devARC->transMode,values["transMode"].asCString());
        if(values.isMember("company"))
            strcpy(devARC->company,values["company"].asCString());
        if(values.isMember("pircamUploadMode"))
            strcpy(devARC->pircamUploadMode,values["pircamUploadMode"].asCString());
        devARC->timeStampGMTEnabled=values["timeStampGMTEnabled"].asInt();
        devARC->alarmRecheckEnabled=values["alarmRecheckEnabled"].asInt();
        devARC->port=values["port"].asInt();
        devARC->timeout=values["timeout"].asInt();
        devARC->retryTime=values["retryTime"].asInt();
        devARC->periodicTestTimeCfg=values["periodicTestTimeCfg"].asInt();
        devARC->periodicTestEnabled=values["periodicTestEnabled"].asInt();
        }
        //printf("hostname %s\n",devARC->hostName);
        //printf("message\n%s\n",msg);
        return 1;
        
    }
    return 0;
}
int setDeviceARCParam(const LONG lLoginID, const DEV_ARC *arc,char *resp){
    if(getDeviceARCCfgCap){
        Json::Value root;
        //Json::Value values=root["Manage"];
        root["ARC"]["id"]=arc->id;
        root["ARC"]["enabled"]=intToBool(arc->enabled);
        root["ARC"]["spareEnabled"]=intToBool(arc->spareEnabled);
        root["ARC"]["addrType"]=arc->addrType;
        root["ARC"]["ipAddress"]=arc->ipAddress;
        root["ARC"]["hostName"]=arc->hostName;
        root["ARC"]["port"]=arc->port;
        root["ARC"]["centerAccount"]=arc->centerAccount;
        root["ARC"]["protocol"]=arc->protocol;
        root["ARC"]["transMode"]=arc->transMode;
        root["ARC"]["timeout"]=arc->timeout;
        root["ARC"]["retryTime"]=arc->retryTime;
        root["ARC"]["periodicTestEnabled"]=intToBool(arc->periodicTestEnabled);
        root["ARC"]["periodicTestTimeCfg"]=arc->periodicTestTimeCfg;
        root["ARC"]["company"]=arc->company;
        root["ARC"]["pircamUploadMode"]=arc->pircamUploadMode;
        root["ARC"]["timeStampGMTEnabled"]=intToBool(arc->timeStampGMTEnabled);
        root["ARC"]["alarmRecheckEnabled"]=intToBool(arc->alarmRecheckEnabled);
        string input=root.toStyledString();
        //printf("ssstring %s\n",input.c_str());
        char *msg=nullptr;
        string url="PUT /ISAPI/SecurityCP/Configuration/ARC/"+to_string(arc->id)+"?format=json";
        NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    
        return getJsonResponse(msg,resp);
    }
    return 0;
}
/*********************************/
/*EHome Server Access*/
bool getDeviceEhomeCap(const LONG lLoginID){
    char url[]="GET /ISAPI/System/Network/Ehome/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_Cap_EHome.xml")) return true;
    return false;
}
int getDeviceAllEhomeParam(const LONG lLoginID, DEV_EHOME* ehome){
    if(getDeviceEhomeCap(lLoginID)){
        DEV_EHOME *ehome_p;
        ehome_p=ehome;
        string str="GET /ISAPI/System/Network/EhomeList";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str.c_str(),"./xml/XML_Cap_EHome.xml",2,&msg);
        
        if(msg!=nullptr){
            //printf("message\n%s\n",msg);
            try{
                xml_node<> *root_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                root_node=doc.first_node("EhomeList");
                if(root_node){
                    for(xml_node<> *ehome_node=root_node->first_node("Ehome");ehome_node;ehome_node=ehome_node->next_sibling()){
                        if(ehome_p==nullptr){
                            DEV_EHOME newEhome={};
                            ehome_p=&newEhome;
                            ehome->next=ehome_p;
                        }
                        //printf("ehome %d\n",atoi(ehome_node->first_node("id")->value()));
                        if(ehome_node->first_node("id")) 
                            ehome_p->id=atoi(ehome_node->first_node("id")->value());
                        if(ehome_node->first_node("portNo")) 
                            ehome_p->port=atoi(ehome_node->first_node("portNo")->value());
                        if(ehome_node->first_node("registerStatus")){
                            if(strcmp(ehome_node->first_node("registerStatus")->value(),"true")) ehome_p->registerStatus=0;
                            else ehome_p->registerStatus=1;
                        }
                        if(ehome_node->first_node("periodicTestEnabled")){
                            if(strcmp(ehome_node->first_node("periodicTestEnabled")->value(),"true")) ehome_p->periodicTestEnabled=0;
                            else ehome_p->periodicTestEnabled=1;
                        }  
                        if(ehome_node->first_node("key"))
                            strcpy(ehome_p->key,ehome_node->first_node("key")->value());
                        if(ehome_node->first_node("deviceID"))
                            strcpy(ehome_p->devID,ehome_node->first_node("deviceID")->value());
                        if(ehome_node->first_node("addressingFormatType"))
                            strcpy(ehome_p->addressingFormatType,ehome_node->first_node("addressingFormatType")->value());
                        if(ehome_node->first_node("hostName"))
                            strcpy(ehome_p->hostName,ehome_node->first_node("hostName")->value());
                        if(ehome_node->first_node("ipAddress"))
                            strcpy(ehome_p->ipAddress,ehome_node->first_node("ipAddress")->value());
                        if(ehome_node->first_node("periodicTestTime")) 
                            ehome_p->periodicTestTime=atoi(ehome_node->first_node("periodicTestTime")->value());
                        if(ehome_node->first_node("netWork")) 
                            ehome_p->netWork=atoi(ehome_node->first_node("netWork")->value());
                        ehome_p=ehome_p->next;
                    }
                    
                    return 1;
                }
            }
            catch (const rapidxml::parse_error& e)
            {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
                return 0;
            }
        }
        
    }
    return 0;
}
int getDeviceEhomeParam(const LONG lLoginID,const int id, DEV_EHOME* ehome){
    if(getDeviceEhomeCap(lLoginID)){
        string str="GET /ISAPI/System/Network/Ehome/"+to_string(id);
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str.c_str(),"./xml/XML_Cap_EHome.xml",1,&msg);
        if(msg!=nullptr){
            try{
                xml_node<> *ehome_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                ehome_node=doc.first_node("Ehome");
                if(ehome_node){
                    if(ehome_node->first_node("id")) 
                        ehome->id=atoi(ehome_node->first_node("id")->value());
                    if(ehome_node->first_node("portNo")) 
                        ehome->port=atoi(ehome_node->first_node("portNo")->value());
                    if(ehome_node->first_node("registerStatus")){
                        if(strcmp(ehome_node->first_node("registerStatus")->value(),"true")) ehome->registerStatus=0;
                        else ehome->registerStatus=1;
                    } 
                    if(ehome_node->first_node("key"))
                        strcpy(ehome->key,ehome_node->first_node("key")->value());
                    if(ehome_node->first_node("deviceID"))
                        strcpy(ehome->devID,ehome_node->first_node("deviceID")->value());
                    return 1;
                }

            }
            catch (const rapidxml::parse_error& e)
            {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
                return 0;
            }
        }
        //printf("message\n%s\n",msg);
    }
    return 0;
}
int setDeviceEhomePara(const LONG lLoginID,const DEV_EHOME *ehome,char *resp){
    if(getDeviceEhomeCap(lLoginID)){
        xml_document<> doc;
        xml_node<>* root = doc.allocate_node(node_element, "Ehome");
        root->append_attribute(doc.allocate_attribute("version", "2.0"));
        root->append_attribute(doc.allocate_attribute("xmlns", "http://www.hikvision.com/ver20/XMLSchema"));
        doc.append_node(root);
        xml_node<>* child = doc.allocate_node(node_element, "id",to_string(ehome->id).c_str());
        root->append_node(child);
        xml_node<>* child1 = doc.allocate_node(node_element, "addressingFormatType",ehome->addressingFormatType);
        root->append_node(child1);
        if(string(ehome->addressingFormatType)=="ipaddress"){
        xml_node<>* child2 = doc.allocate_node(node_element, "ipAddress",ehome->ipAddress);
        root->append_node(child2);
        }
        else if(string(ehome->addressingFormatType)=="hostname"){
        xml_node<>* child9 = doc.allocate_node(node_element, "hostName",ehome->hostName);
        root->append_node(child9);
        }
        xml_node<>* child3 = doc.allocate_node(node_element, "portNo",to_string(ehome->port).c_str());
        root->append_node(child3);
        xml_node<>* child4 = doc.allocate_node(node_element, "deviceID",ehome->devID);
        root->append_node(child4);
        xml_node<>* child5 = doc.allocate_node(node_element, "key",ehome->key);
        root->append_node(child5);
        xml_node<>* child6 = doc.allocate_node(node_element, "netWork",to_string(ehome->netWork).c_str());
        root->append_node(child6);
        xml_node<>* child7 = doc.allocate_node(node_element, "periodicTestEnabled",ehome->periodicTestEnabled?"true":"false");
        root->append_node(child7);
        xml_node<>* child8 = doc.allocate_node(node_element, "periodicTestTime",to_string(ehome->periodicTestTime).c_str());
        root->append_node(child8);
        xml_node<>* child10 = doc.allocate_node(node_element, "enabled",ehome->enabled?"true":"false");
        root->append_node(child10);
        std::string xml_as_string;
        rapidxml::print(std::back_inserter(xml_as_string), doc);
        char *msg=nullptr;
        string str="PUT /ISAPI/System/Network/Ehome/"+to_string(ehome->id);
        NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
        //printf("response \n%s\n",msg);
        return getXmlResponse(msg,resp);
    }
    return 0;
}/***HIK-Connect*****/
//Get the Hik-Connect access configuration capability
bool getHikConnectCap(const LONG lLoginID){
    char url[]="GET /ISAPI/System/Network/EZVIZ/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_Cap_EZVIZ.xml")) return true;
    return false;
}
//Get  access parameters of Hik-Connect
int getHikConnectParam(const LONG lLoginID,DEV_HIK_CONNECT *hik){
    if(getHikConnectCap(lLoginID)){
        char url[]="GET /ISAPI/System/Network/EZVIZ";
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_EZVIZ.xml",1,&msg);
       //printf("msg %s\n",msg);
        if(msg!=nullptr){
            try{
                xml_node<> *hik_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                hik_node=doc.first_node("EZVIZ");
                if(hik_node){
                    if(hik_node->first_node("enabled")){
                        if(strcmp(hik_node->first_node("enabled")->value(),"true")) hik->enabled=0;
                        else hik->enabled=1;
                    }
                    if(hik_node->first_node("registerStatus")){
                        if(strcmp(hik_node->first_node("registerStatus")->value(),"true")) hik->registerStatus=0;
                        else hik->registerStatus=1;
                    } 
                    if(hik_node->first_node("redirect")){
                        if(strcmp(hik_node->first_node("redirect")->value(),"true")) hik->redirect=0;
                        else hik->redirect=1;
                    }
                    if(hik_node->first_node("periodicTestEnabled")){
                        if(strcmp(hik_node->first_node("periodicTestEnabled")->value(),"true")) hik->periodicTestEnabled=0;
                        else hik->periodicTestEnabled=1;
                    }
                    if(hik_node->first_node("netWork")) 
                        hik->netWork=atoi(hik_node->first_node("netWork")->value());
                    if(hik_node->first_node("periodicTestTime")) 
                        hik->periodicTestTime=atoi(hik_node->first_node("periodicTestTime")->value());
                    if(hik_node->first_node("operateCode"))
                        strcpy(hik->code,hik_node->first_node("operateCode")->value());
                    if(hik_node->first_node("periodicTestTime"))
                        hik->periodicTestTime=atoi(hik_node->first_node("periodicTestTime")->value());
                    if(hik_node->first_node("serverAddress")->first_node("addressingFormatType"))
                        strcpy(hik->addressingFormatType,hik_node->first_node("serverAddress")->first_node("addressingFormatType")->value());
                    if(hik_node->first_node("serverAddress")->first_node("hostName"))
                        strcpy(hik->hostName,hik_node->first_node("serverAddress")->first_node("hostName")->value());
                    if(hik_node->first_node("serverAddress")->first_node("ipAddress"))
                        strcpy(hik->ipAddress,hik_node->first_node("serverAddress")->first_node("ipAddress")->value());
                    return 1;
                }

            }
            catch (const rapidxml::parse_error& e)
            {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
                return 0;
            }
    }

    
}
return 0;
}
//Set access parameters of Hik-Connect
int setHikConnectParam(const LONG lLoginID,DEV_HIK_CONNECT *hik,char *resp){
    if(getHikConnectCap(lLoginID)){
        string str="PUT /ISAPI/System/Network/EZVIZ";

        xml_document<> doc;
        xml_node<>* root = doc.allocate_node(node_element, "EZVIZ");
        doc.append_node(root);
        xml_node<>* child = doc.allocate_node(node_element, "enabled",hik->enabled?"true":"false");
        root->append_node(child);
        xml_node<>* child1 = doc.allocate_node(node_element, "redirect",hik->redirect?"true":"false");
        root->append_node(child1);
        xml_node<>* child4 = doc.allocate_node(node_element, "serverAddress");
        root->append_node(child4);
        xml_node<>* child41 = doc.allocate_node(node_element, "ipAddress",hik->ipAddress);
        child4->append_node(child41);
        xml_node<>* child42 = doc.allocate_node(node_element, "hostName",hik->hostName);
        child4->append_node(child42);
        xml_node<>* child43 = doc.allocate_node(node_element, "addressingFormatType",hik->addressingFormatType);
        child4->append_node(child43);
        xml_node<>* child5 = doc.allocate_node(node_element, "operateCode",hik->code);
        root->append_node(child5);
        xml_node<>* child6 = doc.allocate_node(node_element, "netWork",to_string(hik->netWork).c_str());
        root->append_node(child6);
        xml_node<>* child7 = doc.allocate_node(node_element, "periodicTestEnabled",hik->periodicTestEnabled?"true":"false");
        root->append_node(child7);
        xml_node<>* child8 = doc.allocate_node(node_element, "periodicTestTime",to_string(hik->periodicTestTime).c_str());
        root->append_node(child8);
        
        std::string xml_as_string;
        rapidxml::print(std::back_inserter(xml_as_string), doc);
        char *msg=nullptr;
        NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
        //printf("response \n%s\n",msg);
        return getXmlResponse(msg,resp);
       
    }
    return 0;
}
/*************************************/
//File Transfer Protocol (FTP) Server
//Get configuration capability ofFTP server
bool getFTPCap(const LONG lLoginID){
    char url[]="GET /ISAPI/System/Network/ftp/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_Cap_EZVIZ.xml")) return true;
    return false;
}

//Get parameters of all FTP servers
int getAllFTPParam(const LONG lLoginID,DEV_FTP *ftp){
    if(getFTPCap(lLoginID)){
    string url="GET /ISAPI/System/Network/ftp";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_EZVIZ.xml",1,&msg);
    //printf("msg %s\n",msg);
    if(msg!=nullptr){
            //printf("message\n%s\n",msg);
            try{
                xml_node<> *root_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                DEV_FTP *current,*prev;
                prev=ftp;
                current=ftp;
                root_node=doc.first_node("FTPNotificationList");
                if(root_node){
                    for(xml_node<> *ftp_node=root_node->first_node("FTPNotification");ftp_node;ftp_node=ftp_node->next_sibling()){
                        if(current==nullptr){
                            current=new DEV_FTP();
                            prev->next=current;
                            prev=current;
                        }
                        if(ftp_node->first_node("enabled")){
                            if(strcmp(ftp_node->first_node("enabled")->value(),"true")) current->enabled=0;
                            else current->enabled=1;
                        }
                        if(ftp_node->first_node("annoyftp")){
                            if(strcmp(ftp_node->first_node("annoyftp")->value(),"true")) current->annoyftp=0;
                            else current->annoyftp=1;
                        }
                        if(ftp_node->first_node("addressingFormatType"))
                            strcpy(current->addressingFormatType,ftp_node->first_node("addressingFormatType")->value());
                        if(ftp_node->first_node("hostName"))
                            strcpy(current->hostname,ftp_node->first_node("hostName")->value());
                        if(ftp_node->first_node("ipAddress"))
                            strcpy(current->ipAddress,ftp_node->first_node("ipAddress")->value());
                        if(ftp_node->first_node("userName"))
                            strcpy(current->userName,ftp_node->first_node("userName")->value());
                        if(ftp_node->first_node("uploadProtocolType"))
                            strcpy(current->uploadProtocolType,ftp_node->first_node("uploadProtocolType")->value());
                        if(ftp_node->first_node("portNo")) 
                            current->portNo=atoi(ftp_node->first_node("portNo")->value());
                        xml_node<> *node=ftp_node->first_node("uploadPath");
                        if(node) {
                            if(node->first_node("topDirNameRule"))
                            strcpy(current->topDirNameRule,node->first_node("topDirNameRule")->value());
                            if(node->first_node("topDirName"))
                            strcpy(current->topDirName,node->first_node("topDirName")->value());
                            if(node->first_node("subDirNameRule"))
                            strcpy(current->subDirNameRule,node->first_node("subDirNameRule")->value());
                            if(node->first_node("subDirName"))
                            strcpy(current->subDirName,node->first_node("subDirName")->value());
                            if(node->first_node("pathDepth")) 
                            current->pathDepth=atoi(node->first_node("pathDepth")->value());
                        }
                        current=current->next;
                    }
                    
                    return 1;
                }
            }
            catch (const rapidxml::parse_error& e)
            {
                cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            }
        }
    }
    return 0;
}
int getFTPParam(const LONG lLoginID,DEV_FTP *ftp){
if(getFTPCap(lLoginID)){
    string url="GET /ISAPI/System/Network/ftp/"+to_string(ftp->id);
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_EZVIZ.xml",1,&msg);
    //printf("msg %s\n",msg);
    if(msg!=nullptr){
        try{
            xml_node<> *ftp_node;
            xml_document<> doc;
            doc.parse<0>(&msg[0]);
            ftp_node=doc.first_node("FTPNotification");
            if(ftp_node){
                if(ftp_node->first_node("enabled")){
                    if(strcmp(ftp_node->first_node("enabled")->value(),"true")) ftp->enabled=0;
                    else ftp->enabled=1;
                }
                if(ftp_node->first_node("annoyftp")){
                    if(strcmp(ftp_node->first_node("annoyftp")->value(),"true")) ftp->annoyftp=0;
                    else ftp->annoyftp=1;
                }
                if(ftp_node->first_node("addressingFormatType"))
                    strcpy(ftp->addressingFormatType,ftp_node->first_node("addressingFormatType")->value());
                if(ftp_node->first_node("hostName"))
                    strcpy(ftp->hostname,ftp_node->first_node("hostName")->value());
                if(ftp_node->first_node("ipAddress"))
                    strcpy(ftp->ipAddress,ftp_node->first_node("ipAddress")->value());
                if(ftp_node->first_node("userName"))
                    strcpy(ftp->userName,ftp_node->first_node("userName")->value());
                if(ftp_node->first_node("uploadProtocolType"))
                    strcpy(ftp->uploadProtocolType,ftp_node->first_node("uploadProtocolType")->value());
                if(ftp_node->first_node("portNo")) 
                    ftp->portNo=atoi(ftp_node->first_node("portNo")->value());
                xml_node<> *node=ftp_node->first_node("uploadPath");
                if(node) {
                    if(node->first_node("topDirNameRule"))
                    strcpy(ftp->topDirNameRule,node->first_node("topDirNameRule")->value());
                    if(node->first_node("topDirName"))
                    strcpy(ftp->topDirName,node->first_node("topDirName")->value());
                    if(node->first_node("subDirNameRule"))
                    strcpy(ftp->subDirNameRule,node->first_node("subDirNameRule")->value());
                    if(node->first_node("subDirName"))
                    strcpy(ftp->subDirName,node->first_node("subDirName")->value());
                    if(node->first_node("pathDepth")) 
                    ftp->pathDepth=atoi(node->first_node("pathDepth")->value());
                }
            }
            return 1;
        }
        catch (const rapidxml::parse_error& e)
        {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            
        }
    }
}
    return 0;
}
//Set parameters of all FTP servers
int setFTPParam(const LONG lLoginID,DEV_FTP *ftp,char *resp){
if(getFTPCap(lLoginID)){
    string str="PUT /ISAPI/System/Network/ftp/"+to_string(ftp->id);
    xml_document<> doc;
    xml_node<>* root = doc.allocate_node(node_element, "FTPNotification");
    doc.append_node(root);
    xml_node<>* child0 = doc.allocate_node(node_element, "id",to_string(ftp->id).c_str());
    root->append_node(child0);
    xml_node<>* child = doc.allocate_node(node_element, "enabled",ftp->enabled?"true":"false");
    root->append_node(child);
    xml_node<>* child1 = doc.allocate_node(node_element, "annoyftp",ftp->annoyftp?"true":"false");
    root->append_node(child1);
    xml_node<>* child2 = doc.allocate_node(node_element, "uploadProtocolType",ftp->uploadProtocolType);
    root->append_node(child2);
    xml_node<>* child3 = doc.allocate_node(node_element, "userName",ftp->userName);
    root->append_node(child3);
    xml_node<>* child5 = doc.allocate_node(node_element, "addressingFormatType",ftp->addressingFormatType);
    root->append_node(child5);
    if(string(ftp->addressingFormatType)=="ipaddress"){
    xml_node<>* child4 = doc.allocate_node(node_element, "ipAddress",ftp->ipAddress);
    root->append_node(child4);
    }
    else if(string(ftp->addressingFormatType)=="hostname"){
    xml_node<>* child9 = doc.allocate_node(node_element, "hostName",ftp->hostname);
    root->append_node(child9);
    }
    xml_node<>* child6 = doc.allocate_node(node_element, "password",ftp->password);
    root->append_node(child6);
    xml_node<>* child7 = doc.allocate_node(node_element, "portNo",to_string(ftp->portNo).c_str());
    root->append_node(child7);
    xml_node<>* child8 = doc.allocate_node(node_element, "uploadPath");
    root->append_node(child8);
    xml_node<>* child81 = doc.allocate_node(node_element, "pathDepth",to_string(ftp->pathDepth).c_str());
    child8->append_node(child81);
    xml_node<>* child82 = doc.allocate_node(node_element, "topDirNameRule",ftp->topDirNameRule);
    child8->append_node(child82);
    xml_node<>* child83 = doc.allocate_node(node_element, "topDirName",ftp->topDirName);
    child8->append_node(child83);
    xml_node<>* child84 = doc.allocate_node(node_element, "subDirNameRule",ftp->subDirNameRule);
    child8->append_node(child84);
    xml_node<>* child85 = doc.allocate_node(node_element, "subDirName",ftp->subDirName);
    child8->append_node(child85);
    
   
    
    std::string xml_as_string;
    rapidxml::print(std::back_inserter(xml_as_string), doc);
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
    //printf("response \n%s\n",msg);
    return getXmlResponse(msg,resp);
}
return 0;
}

int setFTPTest(const LONG lLoginID,DEV_FTP *ftp,char *resp){
    string str="GET /ISAPI/System/Network/ftp/test";
    xml_document<> doc;
    xml_node<>* root = doc.allocate_node(node_element, "FTPTestDescription");
    doc.append_node(root);
    xml_node<>* child0 = doc.allocate_node(node_element, "id",to_string(ftp->id).c_str());
    root->append_node(child0);
    xml_node<>* child1 = doc.allocate_node(node_element, "annoyftp",ftp->annoyftp?"true":"false");
    root->append_node(child1);
    xml_node<>* child2 = doc.allocate_node(node_element, "uploadProtocolType",ftp->uploadProtocolType);
    root->append_node(child2);
    xml_node<>* child3 = doc.allocate_node(node_element, "userName",ftp->userName);
    root->append_node(child3);
    xml_node<>* child4 = doc.allocate_node(node_element, "ipAddress",ftp->ipAddress);
    root->append_node(child4);
    xml_node<>* child5 = doc.allocate_node(node_element, "addressingFormatType",ftp->addressingFormatType);
    root->append_node(child5);
    xml_node<>* child6 = doc.allocate_node(node_element, "password",ftp->password);
    root->append_node(child6);
    xml_node<>* child7 = doc.allocate_node(node_element, "portNo",to_string(ftp->portNo).c_str());
    root->append_node(child7);
    xml_node<>* child8 = doc.allocate_node(node_element, "uploadPath");
    root->append_node(child8);
    xml_node<>* child81 = doc.allocate_node(node_element, "pathDepth",to_string(ftp->pathDepth).c_str());
    child8->append_node(child81);
    xml_node<>* child82 = doc.allocate_node(node_element, "topDirNameRule",ftp->topDirNameRule);
    child8->append_node(child82);
    xml_node<>* child83 = doc.allocate_node(node_element, "topDirName",ftp->topDirName);
    child8->append_node(child83);
    xml_node<>* child84 = doc.allocate_node(node_element, "subDirNameRule",ftp->subDirNameRule);
    child8->append_node(child84);
    xml_node<>* child85 = doc.allocate_node(node_element, "subDirName",ftp->subDirName);
    child8->append_node(child85);
    std::string xml_as_string;
    rapidxml::print(std::back_inserter(xml_as_string), doc);
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
    printf("response \n%s\n",msg);
    if(msg!=nullptr){
        try{
            xml_node<> *ftp_node;
            xml_document<> doc;
            doc.parse<0>(&msg[0]);
            ftp_node=doc.first_node("FTPTestResult");
            if(ftp_node){
                if(ftp_node->first_node("errorDescription")){
                    strcpy(resp,ftp_node->first_node("errorDescription")->value());
                    return 1;
                }
            }
        }
        catch (const rapidxml::parse_error& e)
        {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;
        }
    }
    return getXmlResponse(msg,resp);
}
/*************************************/
//Session Initialization Protocol (SIP) Server
//Get configuration capability of SIP server
bool getSIPCap(const LONG lLoginID){
    char url[]="GET /ISAPI/System/Network/SIP/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_SIPServerListCap.xml")) return true;
    return false;
}
//get 2way cfg cap
bool getTwoWayCap(const LONG lLoginID){
    char url[]="GET /ISAPI/SecurityCP/TwoWayAudio/paramCfg/capabilities?format=json";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_Cap_EZVIZ.xml")) return true;
    return false;
}
//Get parameters of one SIP server
int getSIPParam(const LONG lLoginID,DEV_SIP *sip){
    if(getSIPCap(lLoginID)){
    string url="GET /ISAPI/System/Network/SIP/1";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_SIPServerList.xml",2,&msg);
    //printf("msg %s\n",msg);
    if(msg!=nullptr){
        try{
            xml_node<> *sip_node;
            xml_document<> doc;
            doc.parse<0>(&msg[0]);
            sip_node=doc.first_node("SIPServer");
            if(sip_node){
                if(sip_node->first_node("localPort")) 
                    sip->localPort=atoi(sip_node->first_node("localPort")->value());
                xml_node<> *node=sip_node->first_node("Standard");
                if(node) {
                    if(node->first_node("enabled")){
                        if(strcmp(node->first_node("enabled")->value(),"true")) sip->enabled=0;
                        else sip->enabled=1;
                    }
                    if(node->first_node("registerStatus")){
                        if(strcmp(node->first_node("registerStatus")->value(),"true")) sip->registerStatus=0;
                        else sip->registerStatus=1;
                    }
                    if(node->first_node("registrarPort")) 
                        sip->registrarPort=atoi(node->first_node("registrarPort")->value());
                    if(node->first_node("expires")) 
                        sip->expires=atoi(node->first_node("expires")->value());

                    if(node->first_node("registrar"))
                        strcpy(sip->registrar,node->first_node("registrar")->value());
                    if(node->first_node("addressingFormatType"))
                        strcpy(sip->addressingFormatType,node->first_node("addressingFormatType")->value());
                    if(node->first_node("hostName"))
                        strcpy(sip->hostName,node->first_node("hostName")->value());
                    if(node->first_node("userName"))
                        strcpy(sip->userName,node->first_node("userName")->value());
                    
                }
            }
            //return 1;
        }
        catch (const rapidxml::parse_error& e)
        {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;
        }
        if(msg) delete[] msg;
        msg=nullptr;
        if(getTwoWayCap(lLoginID)){
        sip->twoWay=1;
        url="GET /ISAPI/SecurityCP/TwoWayAudio/paramCfg?format=json";
        NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./json/JSON_ZonesCap.txt",4,&msg);
        //printf("message\n%s\n",msg);
        Json::Reader parser;
        Json::Value root;
        bool bIsParsed=false;
        if(msg) bIsParsed=parser.parse(msg,root);
        if(bIsParsed){
        sip->enabled=root["enabled"].asInt();
        if(root.isMember("protocolType"))
            strcpy(sip->protocol,root["protocolType"].asCString());
        if(root.isMember("recheckPriorityMode"))
            strcpy(sip->mode,root["recheckPriorityMode"].asCString());
        sip->sirenID=root["sirenID"][0].asInt();
        int i=0;
        if(root.isMember("SupportSirenInfoList")){
        while(i<root["SupportSirenInfoList"].size()){
            sip->supp.push_back(root["SupportSirenInfoList"][i]["supportSirenID"].asInt());
            i++;
        }
        }
        }

        }
        return 1;
    }
    
    }
    return 0;
}
//Set parameters of all SIP servers
int setSIPParam(const LONG lLoginID,DEV_SIP *sip,char *resp){
    if(getSIPCap(lLoginID)){
    string url,input="",rp="";
    char *msg;
    int test=1;
    if(getTwoWayCap(lLoginID)){
    url="PUT /ISAPI/SecurityCP/TwoWayAudio/paramCfg?format=json";
    Json::Value root;
    //Json::Value values=root["Manage"];
    root["enabled"]=intToBool(sip->enabled);
    root["protocolType"]=sip->protocol;
    root["sirenID"][0]=sip->sirenID;
    root["recheckPriorityMode"]=sip->mode;
    input=root.toStyledString();
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./json/JSON_ResponseStatus.txt",&msg);
    if(!getJsonResponse(msg,resp)){
        test=0;
        rp=string(resp);
    }
    }
    
    if(string(sip->protocol)=="SIP" && sip->enabled==1){
    url="PUT /ISAPI/System/Network/SIP/1";
    xml_document<> doc;
    xml_node<>* root = doc.allocate_node(node_element, "SIPServer");
    root->append_attribute(doc.allocate_attribute("version", "2.0"));
        root->append_attribute(doc.allocate_attribute("xmlns", "http://www.hikvision.com/ver20/XMLSchema"));
    doc.append_node(root);
    xml_node<>* child0 = doc.allocate_node(node_element, "id","1");
    root->append_node(child0);
    xml_node<>* child = doc.allocate_node(node_element, "localPort",to_string(sip->localPort).c_str());
    root->append_node(child);
    xml_node<>* child1 = doc.allocate_node(node_element, "streamID","1");
    root->append_node(child1);
    xml_node<>* child8 = doc.allocate_node(node_element, "Standard");
    root->append_node(child8);
    xml_node<>* child81 = doc.allocate_node(node_element, "enabled","true");
    child8->append_node(child81);
    xml_node<>* child83 = doc.allocate_node(node_element, "addressingFormatType",sip->addressingFormatType);
    child8->append_node(child83);
    if(string(sip->addressingFormatType)=="ipAddress"){
    xml_node<>* child82 = doc.allocate_node(node_element, "registrar",sip->registrar);
    child8->append_node(child82);
    }
    else if(string(sip->addressingFormatType)=="hostName"){
    xml_node<>* child84 = doc.allocate_node(node_element, "hostName",sip->hostName);
    child8->append_node(child84);
    }
    xml_node<>* child85 = doc.allocate_node(node_element, "registrarPort",to_string(sip->registrarPort).c_str());
    child8->append_node(child85);
    xml_node<>* child86 = doc.allocate_node(node_element, "expires",to_string(sip->expires).c_str());
    child8->append_node(child86);
    xml_node<>* child87 = doc.allocate_node(node_element, "userName",sip->userName);
    child8->append_node(child87);
    xml_node<>* child88 = doc.allocate_node(node_element, "password",sip->password);
    child8->append_node(child88);
    xml_node<>* child89 = doc.allocate_node(node_element, "registerStatus",sip->registerStatus?"true":"false");
    child8->append_node(child89);
    input="";
    if(msg) delete[] msg;
    rapidxml::print(std::back_inserter(input), doc);
    /*input="<SIPServer xmlns=\"http://www.isapi.org/ver20/XMLSchema\">\
        <id>1</id>\
        <localPort>5060</localPort>\
        <streamID>1</streamID>\
        <Standard>\
        <enabled>true</enabled><registrar>163.172.91.147</registrar><registrarPort>5060</registrarPort>\
        <userName>00268b08866b</userName>\
        <password>00268b08866b</password>\
        <expires>60</expires>\
        <hostName/>\
        <addressingFormatType>ipAddress</addressingFormatType></Standard></SIPServer>";
    */
    msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)url.c_str(),input,"./xml/XML_ResponseStatus.xml",&msg);
    //printf("response \n%s\n",msg);
    rp="";
    if(!getXmlResponse(msg,resp)){
        test=0;
        rp=string(resp);
    }
    }
    strcpy(resp,rp.c_str());
    return test;
}
return 0;
}
/**DB***/
bool DB_INSERT_ARCs(const Device *device,DEV_ARC *devARC,DEV_EHOME *devEHOME){
    
    if(getDeviceAllARCParm(device->LoginID,devARC) && getDeviceAllEhomeParam(device->LoginID,devEHOME) ){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            string id,addrType,ipVersion,hostName,ipAddress,centerAccount,protocol,protocolVersion,transMode,company,pircamUploadMode;
            string key,devID,hostNameISUP,ipAddressISUP;
            int ID_DB_ARC;
            while(devARC && devEHOME && devARC->id==devEHOME->id){
                //printf("%d %d \n",devARC->id,devEHOME->id);
                id=to_string(devARC->id);
                addrType=devARC->addrType;
                ipVersion=devARC->ipVersion;
                hostName=devARC->hostName;
                centerAccount=devARC->centerAccount;
                protocol=devARC->protocol;
                protocolVersion=devARC->protocolVersion;
                transMode=devARC->transMode;
                company=devARC->company;
                pircamUploadMode=devARC->pircamUploadMode;
                key=devEHOME->key;
                devID=devEHOME->devID;
                hostNameISUP=devEHOME->hostName;
                ipAddressISUP=devEHOME->ipAddress;
                // check if arc exist
                sqlQuery = "SELECT ID FROM `ARC_axpro` WHERE ID_EQUIPEMENT='"+string(device->ID_DB_EQUIPEMENT)+"' AND ID_ARC="+id ;
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB_ARC=res->getInt(1);
                    break;
                }
                //insert new ARC
                if(!test){
                    sqlQuery="INSERT INTO `ARC_axpro` (ID_EQUIPEMENT,ID_ARC, enabled,spareEnabled, port, timeout, retryTime,\
                    periodicTestEnabled,periodicTestTimeCfg,timeStampGMTEnabled,alarmRecheckEnabled,addrType,ipVersion,ipAddress,\
                    hostName,centerAccount,protocol,protocolVersion,transMode,company,pircamUploadMode,keyISUP,registerStatus,portISUP,\
                    ipAddressISUP,hosnameISUP,networkISUP,periodicTestTime,devID,periodicTestEnabled1)\
                    VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setString(1, device->ID_DB_EQUIPEMENT);
                    pstmt->setInt(2, devARC->id);
                    pstmt->setInt(3, devARC->enabled);
                    pstmt->setInt(4, devARC->spareEnabled);
                    pstmt->setInt(5, devARC->port);
                    pstmt->setInt(6, devARC->timeout);
                    pstmt->setInt(7, devARC->retryTime);
                    pstmt->setInt(8, devARC->periodicTestEnabled);
                    pstmt->setInt(9, devARC->periodicTestTimeCfg);
                    pstmt->setInt(10, devARC->timeStampGMTEnabled);
                    pstmt->setInt(11, devARC->alarmRecheckEnabled);
                    pstmt->setString(12, devARC->addrType);
                    pstmt->setString(13, devARC->ipVersion);
                    pstmt->setString(14, devARC->ipAddress);
                    pstmt->setString(15, devARC->hostName);
                    pstmt->setString(16, devARC->centerAccount);
                    pstmt->setString(17, devARC->protocol);
                    pstmt->setString(18, devARC->protocolVersion);
                    pstmt->setString(19, devARC->transMode);
                    pstmt->setString(20, devARC->company);
                    pstmt->setString(21, devARC->pircamUploadMode);
                    pstmt->setString(22,devEHOME->key);
                    pstmt->setInt(23,devEHOME->registerStatus);
                    pstmt->setInt(24,devEHOME->port);
                    pstmt->setString(25,devEHOME->ipAddress);
                    pstmt->setString(26,devEHOME->hostName);
                    pstmt->setInt(27,devEHOME->netWork);
                    pstmt->setInt(28,devEHOME->periodicTestTime);
                    pstmt->setString(29,devEHOME->devID);
                    pstmt->setInt(30,devEHOME->periodicTestEnabled);
                    pstmt->execute();
                }
                // update ARC
                else{
                    sqlQuery="UPDATE `ARC_axpro` SET enabled=?,spareEnabled=?, port=?, timeout=?, retryTime=?,\
                    periodicTestEnabled=?,periodicTestTimeCfg=?,timeStampGMTEnabled=?,alarmRecheckEnabled=?,addrType=?,ipVersion=?,ipAddress=?,\
                    hostName=?,centerAccount=?,protocol=?,protocolVersion=?,transMode=?,company=?,pircamUploadMode=?,keyISUP=?,registerStatus=?,portISUP=?,\
                    ipAddressISUP=?,hosnameISUP=?,networkISUP=?,periodicTestTime=?,devID=?,periodicTestEnabled1=? WHERE ID=?";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setInt(1, devARC->enabled);
                    pstmt->setInt(2, devARC->spareEnabled);
                    pstmt->setInt(3, devARC->port);
                    pstmt->setInt(4, devARC->timeout);
                    pstmt->setInt(5, devARC->retryTime);
                    pstmt->setInt(6, devARC->periodicTestEnabled);
                    pstmt->setInt(7, devARC->periodicTestTimeCfg);
                    pstmt->setInt(8, devARC->timeStampGMTEnabled);
                    pstmt->setInt(9, devARC->alarmRecheckEnabled);
                    pstmt->setString(10, devARC->addrType);
                    pstmt->setString(11, devARC->ipVersion);
                    pstmt->setString(12, devARC->ipAddress);
                    pstmt->setString(13, devARC->hostName);
                    pstmt->setString(14, devARC->centerAccount);
                    pstmt->setString(15, devARC->protocol);
                    pstmt->setString(16, devARC->protocolVersion);
                    pstmt->setString(17, devARC->transMode);
                    pstmt->setString(18, devARC->company);
                    pstmt->setString(19, devARC->pircamUploadMode);
                    pstmt->setString(20,devEHOME->key);
                    pstmt->setInt(21,devEHOME->registerStatus);
                    pstmt->setInt(22,devEHOME->port);
                    pstmt->setString(23,devEHOME->ipAddress);
                    pstmt->setString(24,devEHOME->hostName);
                    pstmt->setInt(25,devEHOME->netWork);
                    pstmt->setInt(26,devEHOME->periodicTestTime);
                    pstmt->setString(27,devEHOME->devID);
                    pstmt->setInt(28,devEHOME->periodicTestEnabled);
                    pstmt->setInt(29,ID_DB_ARC);
                    
                    pstmt->executeUpdate();
                }

                devARC=devARC->next;
                devEHOME=devEHOME->next;
            }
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
bool DB_INSERT_HIK(const Device *device,DEV_HIK_CONNECT *hik){
    if(getHikConnectParam(device->LoginID,hik)){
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
            //printf("test %d\n",test);
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (hik_registerStatus,hik_periodicTestEnabled,\
                hik_periodicTestTime,hik_network,hik_addressingFormatType,hik_hostName,hik_ipAddress,\
                hik_code,hik_enabled,ID_Equipement,hik_redirect) VALUES(?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,hik->registerStatus);
                pstmt->setInt(2,hik->periodicTestEnabled);
                pstmt->setInt(3,hik->periodicTestTime);
                pstmt->setInt(4,hik->netWork);
                pstmt->setString(5,hik->addressingFormatType);
                pstmt->setString(6,hik->hostName);
                pstmt->setString(7,hik->ipAddress);
                pstmt->setString(8,hik->code);
                pstmt->setInt(9,hik->enabled);
                pstmt->setString(10, device->ID_DB_EQUIPEMENT);
                pstmt->setInt(11,hik->redirect);
                pstmt->execute();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET hik_registerStatus=?, hik_periodicTestEnabled=?, \
                hik_periodicTestTime=?, hik_network=?, hik_addressingFormatType=?, hik_hostName=?, hik_ipAddress=?, \
                hik_code=?, hik_enabled=?,hik_redirect=? WHERE ID_Equipement =? ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,hik->registerStatus);
                pstmt->setInt(2,hik->periodicTestEnabled);
                pstmt->setInt(3,hik->periodicTestTime);
                pstmt->setInt(4,hik->netWork);
                pstmt->setString(5,hik->addressingFormatType);
                pstmt->setString(6,hik->hostName);
                pstmt->setString(7,hik->ipAddress);
                pstmt->setString(8,hik->code);
                pstmt->setInt(9,hik->enabled);
                pstmt->setInt(10,hik->redirect);
                pstmt->setString(11, device->ID_DB_EQUIPEMENT);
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
bool DB_INSERT_ALL_NETWORK_PARAM(const Device *device,DEV_NETWORK *net){
    if(getDeviceAllNetworkParam(device->LoginID,net)){
        std::unique_ptr<sql::Connection> con;
    try {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        std::string devIP="";
        std::string devMAC= "";
        std::string devGate= "";
        std::string devMask= "";
        std::string devDns="";
        //std::string devType= net->type;
        while(net->next){
        devIP+=string(net->ip)+",";
        devMAC+=string(net->MAC)+",";
        devMask+=string(net->mask)+",";
        devGate+=string(net->gateway)+",";
        devDns=string(net->dns1)+","+string(net->dns2)+",";
        net=net->next;
        }
        devIP+=string(net->ip);
        devMAC+=string(net->MAC);
        devMask+=string(net->mask);
        devGate+=string(net->gateway);
        devDns=string(net->dns1)+","+string(net->dns2);
        // update table 2
        string sqlQuery2 = "UPDATE `EQUIPEMENT` SET valeur_IP_lan=?, Valeur_IP_Mask_lan=?,Valeur_getway_lan=?,serveur_ddns=?,add_mac=? WHERE ID_DB ='"+string(device->ID_DB_EQUIPEMENT)+"'";
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery2));
        pstmt->setString(1, devIP);
        pstmt->setString(2, devMask);
        pstmt->setString(3, devGate);
        //if(strcmp(net->type,"static")==0) pstmt->setInt(4, 00);
        //if(strcmp(net->type,"dynamic")==0) pstmt->setInt(4, 10);
        pstmt->setString(4, devDns);
        pstmt->setString(5, devMAC);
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
bool DB_INSERT_NETWORK_PARAM(const Device *device){
    DEV_NETWORK *net=new DEV_NETWORK();
    if(getDeviceNetworkParam(device->LoginID,1,net)){
        std::unique_ptr<sql::Connection> con;
    try {
        sql::Driver * driver =get_driver_instance();
        con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
        con->setSchema(DB);
        std::string devIP= net->ip;
        std::string devMAC= net->MAC;
        std::string devGate= net->gateway;
        std::string devMask= net->mask;
        //std::string devType= net->type;
        // update table 2
        string sqlQuery2 = "UPDATE `EQUIPEMENT` SET valeur_IP_lan=?, Valeur_IP_Mask_lan=?,Valeur_getway_lan=?, Config_type_network=? WHERE ID_DB ='"+string(device->ID_DB_EQUIPEMENT)+"'";
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery2));
        pstmt->setString(1, devIP);
        pstmt->setString(2, devMask);
        pstmt->setString(3, devGate);
        if(strcmp(net->type,"static")==0) pstmt->setInt(4, 00);
        if(strcmp(net->type,"dynamic")==0) pstmt->setInt(4, 10);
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
bool DB_UPDATE_NETWORK_PARAM(const Device *device,DEV_NETWORK *net,char *resp){
    if(setDeviceNetworkParam(device->LoginID,net,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            std::string devIP="";
            std::string devMAC= "";
            std::string devGate= "";
            std::string devMask= "";
            std::string devDns="";
            string sqlQuery = "SELECT valeur_IP_lan, Valeur_IP_Mask_lan,Valeur_getway_lan,serveur_ddns FROM `EQUIPEMENT` WHERE ID_DB ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {

            devIP= res->getString(1);
            devMask=res->getString(2);
            devGate= res->getString(3);
            devDns=res->getString(4);
            break;
            }
            devIP=replace(devIP,string(net->ip),net->id-1);  
            devMask=replace(devMask,string(net->mask),net->id-1);  
            devGate=replace(devGate,string(net->gateway),net->id-1);
            if(net->id==1){
            devDns=replace(devDns,string(net->dns1),0);  
            devDns=replace(devDns,string(net->dns2),1);
            }
            else if(net->id==2){
            devDns=replace(devDns,string(net->dns1),2);  
            devDns=replace(devDns,string(net->dns2),3);
            }       
            // update table 2
            string sqlQuery2 = "UPDATE `EQUIPEMENT` SET valeur_IP_lan=?, Valeur_IP_Mask_lan=?,Valeur_getway_lan=?,serveur_ddns=? WHERE ID_DB ='"+string(device->ID_DB_EQUIPEMENT)+"'";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery2));
            pstmt->setString(1, devIP);
            pstmt->setString(2, devMask);
            pstmt->setString(3, devGate);
            //if(strcmp(net->type,"static")==0) pstmt->setInt(4, 00);
            //if(strcmp(net->type,"dynamic")==0) pstmt->setInt(4, 10);
            pstmt->setString(4, devDns);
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

bool DB_UPDATE_HIK(const Device *device,DEV_HIK_CONNECT *hik,char *resp){
    if(setHikConnectParam(device->LoginID,hik,resp)){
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
            //printf("test %d\n",test);
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (hik_registerStatus,hik_periodicTestEnabled,\
                hik_periodicTestTime,hik_network,hik_addressingFormatType,hik_hostName,hik_ipAddress,\
                hik_code,hik_enabled,ID_Equipement,hik_redirect) VALUES(?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,hik->registerStatus);
                pstmt->setInt(2,hik->periodicTestEnabled);
                pstmt->setInt(3,hik->periodicTestTime);
                pstmt->setInt(4,hik->netWork);
                pstmt->setString(5,hik->addressingFormatType);
                pstmt->setString(6,hik->hostName);
                pstmt->setString(7,hik->ipAddress);
                pstmt->setString(8,hik->code);
                pstmt->setInt(9,hik->enabled);
                pstmt->setString(10, device->ID_DB_EQUIPEMENT);
                pstmt->setInt(11,hik->redirect);
                pstmt->execute();
                
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET hik_registerStatus=?, hik_periodicTestEnabled=?, \
                hik_periodicTestTime=?, hik_network=?, hik_addressingFormatType=?, hik_hostName=?, hik_ipAddress=?, \
                hik_code=?, hik_enabled=?,hik_redirect=? WHERE ID_Equipement =? ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,hik->registerStatus);
                pstmt->setInt(2,hik->periodicTestEnabled);
                pstmt->setInt(3,hik->periodicTestTime);
                pstmt->setInt(4,hik->netWork);
                pstmt->setString(5,hik->addressingFormatType);
                pstmt->setString(6,hik->hostName);
                pstmt->setString(7,hik->ipAddress);
                pstmt->setString(8,hik->code);
                pstmt->setInt(9,hik->enabled);
                pstmt->setInt(10,hik->redirect);
                pstmt->setString(11, device->ID_DB_EQUIPEMENT);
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
bool DB_UPDATE_ARCs(const Device *device,DEV_ARC *devARC,DEV_EHOME *devEHOME,char *resp){
    if(devARC){
        if(setDeviceARCParam(device->LoginID,devARC,resp)){
            std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            string id,addrType,ipVersion,hostName,ipAddress,centerAccount,protocol,protocolVersion,transMode,company,pircamUploadMode;
            int ID_DB_ARC;

            //printf("%d %d \n",devARC->id,devEHOME->id);
            id=to_string(devARC->id);
            addrType=devARC->addrType;
            ipVersion=devARC->ipVersion;
            hostName=devARC->hostName;
            centerAccount=devARC->centerAccount;
            protocol=devARC->protocol;
            protocolVersion=devARC->protocolVersion;
            transMode=devARC->transMode;
            company=devARC->company;
            pircamUploadMode=devARC->pircamUploadMode;
            // check if arc exist
            sqlQuery = "SELECT ID FROM `ARC_axpro` WHERE ID_EQUIPEMENT='"+string(device->ID_DB_EQUIPEMENT)+"' AND ID_ARC="+id ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_ARC=res->getInt(1);
                break;
            }
            //insert new ARC
            if(!test){
                sqlQuery="INSERT INTO `ARC_axpro` (ID_EQUIPEMENT,ID_ARC, enabled,spareEnabled, port, timeout, retryTime,\
                periodicTestEnabled,periodicTestTimeCfg,timeStampGMTEnabled,alarmRecheckEnabled,addrType,ipVersion,ipAddress,\
                hostName,centerAccount,protocol,protocolVersion,transMode,company,pircamUploadMode,keyISUP,registerStatus,portISUP,\
                ipAddressISUP,hosnameISUP,networkISUP,periodicTestTime,devID,periodicTestEnabled1)\
                VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, device->ID_DB_EQUIPEMENT);
                pstmt->setInt(2, devARC->id);
                pstmt->setInt(3, devARC->enabled);
                pstmt->setInt(4, devARC->spareEnabled);
                pstmt->setInt(5, devARC->port);
                pstmt->setInt(6, devARC->timeout);
                pstmt->setInt(7, devARC->retryTime);
                pstmt->setInt(8, devARC->periodicTestEnabled);
                pstmt->setInt(9, devARC->periodicTestTimeCfg);
                pstmt->setInt(10, devARC->timeStampGMTEnabled);
                pstmt->setInt(11, devARC->alarmRecheckEnabled);
                pstmt->setString(12, devARC->addrType);
                pstmt->setString(13, devARC->ipVersion);
                pstmt->setString(14, devARC->ipAddress);
                pstmt->setString(15, devARC->hostName);
                pstmt->setString(16, devARC->centerAccount);
                pstmt->setString(17, devARC->protocol);
                pstmt->setString(18, devARC->protocolVersion);
                pstmt->setString(19, devARC->transMode);
                pstmt->setString(20, devARC->company);
                pstmt->setString(21, devARC->pircamUploadMode);
   
        
                pstmt->execute();
            }
            // update ARC
            else{
                sqlQuery="UPDATE `ARC_axpro` SET enabled=?,spareEnabled=?, port=?, timeout=?, retryTime=?,\
                periodicTestEnabled=?,periodicTestTimeCfg=?,timeStampGMTEnabled=?,alarmRecheckEnabled=?,addrType=?,ipVersion=?,ipAddress=?,\
                hostName=?,centerAccount=?,protocol=?,protocolVersion=?,transMode=?,company=?,pircamUploadMode=?\
                WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1, devARC->enabled);
                pstmt->setInt(2, devARC->spareEnabled);
                pstmt->setInt(3, devARC->port);
                pstmt->setInt(4, devARC->timeout);
                pstmt->setInt(5, devARC->retryTime);
                pstmt->setInt(6, devARC->periodicTestEnabled);
                pstmt->setInt(7, devARC->periodicTestTimeCfg);
                pstmt->setInt(8, devARC->timeStampGMTEnabled);
                pstmt->setInt(9, devARC->alarmRecheckEnabled);
                pstmt->setString(10, devARC->addrType);
                pstmt->setString(11, devARC->ipVersion);
                pstmt->setString(12, devARC->ipAddress);
                pstmt->setString(13, devARC->hostName);
                pstmt->setString(14, devARC->centerAccount);
                pstmt->setString(15, devARC->protocol);
                pstmt->setString(16, devARC->protocolVersion);
                pstmt->setString(17, devARC->transMode);
                pstmt->setString(18, devARC->company);
                pstmt->setString(19, devARC->pircamUploadMode);
                pstmt->setInt(20,ID_DB_ARC);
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
    }
    else if(devEHOME){
        if(setDeviceEhomePara(device->LoginID,devEHOME,resp)){
            std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);
            string sqlQuery;
            
            
            string key,devID,hostNameISUP,ipAddressISUP;
            int ID_DB_ARC;

            //printf("%d %d \n",devARC->id,devEHOME->id);
            string id=to_string(devEHOME->id);
            key=devEHOME->key;
            devID=devEHOME->devID;
            hostNameISUP=devEHOME->hostName;
            ipAddressISUP=devEHOME->ipAddress;
            // check if arc exist
            sqlQuery = "SELECT ID FROM `ARC_axpro` WHERE ID_EQUIPEMENT='"+string(device->ID_DB_EQUIPEMENT)+"' AND ID_ARC="+id ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_ARC=res->getInt(1);
                break;
            }
            //insert new ARC
            if(!test){
                sqlQuery="INSERT INTO `ARC_axpro` (ID_EQUIPEMENT,ID_ARC,keyISUP,registerStatus,portISUP,\
                ipAddressISUP,hosnameISUP,networkISUP,periodicTestTime,devID,periodicTestEnabled1)\
                VALUES(?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1, device->ID_DB_EQUIPEMENT);
                pstmt->setInt(2, devARC->id);
                pstmt->setString(3,devEHOME->key);
                pstmt->setInt(4,devEHOME->registerStatus);
                pstmt->setInt(5,devEHOME->port);
                pstmt->setString(6,devEHOME->ipAddress);
                pstmt->setString(7,devEHOME->hostName);
                pstmt->setInt(8,devEHOME->netWork);
                pstmt->setInt(9,devEHOME->periodicTestTime);
                pstmt->setString(10,devEHOME->devID);
                pstmt->setInt(11,devEHOME->periodicTestEnabled);
                pstmt->execute();
            }
            // update ARC
            else{
                sqlQuery="UPDATE `ARC_axpro` SET keyISUP=?,registerStatus=?,portISUP=?,\
                ipAddressISUP=?,hosnameISUP=?,networkISUP=?,periodicTestTime=?,devID=?,periodicTestEnabled1=? WHERE ID=?";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,devEHOME->key);
                pstmt->setInt(2,devEHOME->registerStatus);
                pstmt->setInt(3,devEHOME->port);
                pstmt->setString(4,devEHOME->ipAddress);
                pstmt->setString(5,devEHOME->hostName);
                pstmt->setInt(6,devEHOME->netWork);
                pstmt->setInt(7,devEHOME->periodicTestTime);
                pstmt->setString(8,devEHOME->devID);
                pstmt->setInt(9,devEHOME->periodicTestEnabled);
                pstmt->setInt(10,ID_DB_ARC);
                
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
    }
    return false;
}
bool DB_INSERT_ALL_FTP(const Device *device,DEV_FTP *ftp){
    if(getAllFTPParam(device->LoginID,ftp)){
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
            /*if(!ftp->annoyftp){
            sqlQuery = "UPDATE `EQUIPEMENT` SET Login_FTP=?, IP_Serveur_FTP=? WHERE ID_DB =? ";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,ftp->userName);
            if(string(ftp->addressingFormatType)=="ipaddress")
            pstmt->setString(2,ftp->ipAddress);
            else
            pstmt->setString(2,ftp->hostname);
            pstmt->setString(3, device->ID_DB_EQUIPEMENT);
            pstmt->executeUpdate();
            }*/
            //printf("test %d\n",test);
            //insert hik inf
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (ftp_enabled,ftp_addressingFormatType,ftp_portNo,\
                ftp_annoyftp,ftp_pathDepth,ftp_topDirNameRule,ftp_topDirName,ftp_subDirNameRule,\
                ftp_subDirName,ftp_uploadProtocolType,ftp_userName,ftp_ipAddress,ID_Equipement) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,ftp->enabled);
                pstmt->setString(2,ftp->addressingFormatType);
                pstmt->setInt(3,ftp->portNo);
                pstmt->setInt(4,ftp->annoyftp);
                pstmt->setInt(5,ftp->pathDepth);
                pstmt->setString(6,ftp->topDirNameRule);
                pstmt->setString(7,ftp->topDirName);
                pstmt->setString(8,ftp->subDirNameRule);
                pstmt->setString(9,ftp->subDirName);
                pstmt->setString(10,ftp->uploadProtocolType);
                pstmt->setString(11,ftp->userName);
                if(string(ftp->addressingFormatType)=="ipaddress")
                pstmt->setString(12,ftp->ipAddress);
                else
                pstmt->setString(12,ftp->hostname);
                pstmt->setString(13, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                con->close();
                
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET ftp_enabled=?,ftp_addressingFormatType=?,ftp_portNo=?,\
                ftp_annoyftp=?,ftp_pathDepth=?,ftp_topDirNameRule=?,ftp_topDirName=?,ftp_subDirNameRule=?,\
                ftp_subDirName=?,ftp_uploadProtocolType=?,ftp_userName=?,ftp_ipAddress=? WHERE ID_Equipement =? ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,ftp->enabled);
                pstmt->setString(2,ftp->addressingFormatType);
                pstmt->setInt(3,ftp->portNo);
                pstmt->setInt(4,ftp->annoyftp);
                pstmt->setInt(5,ftp->pathDepth);
                pstmt->setString(6,ftp->topDirNameRule);
                pstmt->setString(7,ftp->topDirName);
                pstmt->setString(8,ftp->subDirNameRule);
                pstmt->setString(9,ftp->subDirName);
                pstmt->setString(10,ftp->uploadProtocolType);
                pstmt->setString(11,ftp->userName);
                if(string(ftp->addressingFormatType)=="ipaddress")
                pstmt->setString(12,ftp->ipAddress);
                else
                pstmt->setString(12,ftp->hostname);
                pstmt->setString(13, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                
                con->close();
                return true;
            }
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
            
        }
    }
    return false;
}
bool DB_INSERT_FTP(const Device *device,DEV_FTP *ftp){
    if(getFTPParam(device->LoginID,ftp)){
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
            /*if(!ftp->annoyftp){
            sqlQuery = "UPDATE `EQUIPEMENT` SET Login_FTP=?, IP_Serveur_FTP=? WHERE ID_DB =? ";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,ftp->userName);
            if(string(ftp->addressingFormatType)=="ipaddress")
            pstmt->setString(2,ftp->ipAddress);
            else
            pstmt->setString(2,ftp->hostname);
            pstmt->setString(3, device->ID_DB_EQUIPEMENT);
            pstmt->executeUpdate();
            }*/
            //printf("test %d\n",test);
            //insert hik info
            if(test){
                sqlQuery = "UPDATE `Hik_info_Axpro` SET ftp_enabled=?,ftp_addressingFormatType=?,ftp_portNo=?,\
                ftp_annoyftp=?,ftp_pathDepth=?,ftp_topDirNameRule=?,ftp_topDirName=?,ftp_subDirNameRule=?,\
                ftp_subDirName=?,ftp_uploadProtocolType=?,ftp_userName=?,ftp_ipAddress=?,ftp_password=? WHERE ID_Equipement =? ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,ftp->enabled);
                pstmt->setString(2,ftp->addressingFormatType);
                pstmt->setInt(3,ftp->portNo);
                pstmt->setInt(4,ftp->annoyftp);
                pstmt->setInt(5,ftp->pathDepth);
                pstmt->setString(6,ftp->topDirNameRule);
                pstmt->setString(7,ftp->topDirName);
                pstmt->setString(8,ftp->subDirNameRule);
                pstmt->setString(9,ftp->subDirName);
                pstmt->setString(10,ftp->uploadProtocolType);
                pstmt->setString(11,ftp->userName);
                if(string(ftp->addressingFormatType)=="ipaddress")
                pstmt->setString(12,ftp->ipAddress);
                else
                pstmt->setString(12,ftp->hostname);
                pstmt->setString(13,ftp->password);
                pstmt->setString(14, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                
                con->close();
                return true;
            }
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
            
        }
    }
    return false;
}
bool DB_UPDATE_FTP(const Device *device,DEV_FTP *ftp,char *resp){
    if(setFTPParam(device->LoginID,ftp,resp)){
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
            if(!ftp->annoyftp){
            sqlQuery = "UPDATE `EQUIPEMENT` SET Login_FTP=?, IP_Serveur_FTP=?,PSW_FTP=? WHERE ID_DB =? ";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,ftp->userName);
            if(string(ftp->addressingFormatType)=="ipaddress")
            pstmt->setString(2,ftp->ipAddress);
            else
            pstmt->setString(2,ftp->hostname);
            pstmt->setString(3,ftp->password);
            pstmt->setString(4, device->ID_DB_EQUIPEMENT);
            pstmt->executeUpdate();
            }
            //printf("test %d\n",test);
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (ftp_enabled,ftp_addressingFormatType,ftp_portNo,\
                ftp_annoyftp,ftp_pathDepth,ftp_topDirNameRule,ftp_topDirName,ftp_subDirNameRule,\
                ftp_subDirName,ftp_uploadProtocolType,ID_Equipement) VALUES(?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,ftp->enabled);
                pstmt->setString(2,ftp->addressingFormatType);
                pstmt->setInt(3,ftp->portNo);
                pstmt->setInt(4,ftp->annoyftp);
                pstmt->setInt(5,ftp->pathDepth);
                pstmt->setString(6,ftp->topDirNameRule);
                pstmt->setString(7,ftp->topDirName);
                pstmt->setString(8,ftp->subDirNameRule);
                pstmt->setString(9,ftp->subDirName);
                pstmt->setString(10,ftp->uploadProtocolType);
                pstmt->setString(11, device->ID_DB_EQUIPEMENT);
                pstmt->execute();
                
                con->close();
                return true;
            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET ftp_enabled=?,ftp_addressingFormatType=?,ftp_portNo=?,\
                ftp_annoyftp=?,ftp_pathDepth=?,ftp_topDirNameRule=?,ftp_topDirName=?,ftp_subDirNameRule=?,\
                ftp_subDirName=?,ftp_uploadProtocolType=? WHERE ID_Equipement =? ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,ftp->enabled);
                pstmt->setString(2,ftp->addressingFormatType);
                pstmt->setInt(3,ftp->portNo);
                pstmt->setInt(4,ftp->annoyftp);
                pstmt->setInt(5,ftp->pathDepth);
                pstmt->setString(6,ftp->topDirNameRule);
                pstmt->setString(7,ftp->topDirName);
                pstmt->setString(8,ftp->subDirNameRule);
                pstmt->setString(9,ftp->subDirName);
                pstmt->setString(10,ftp->uploadProtocolType);
                pstmt->setString(11, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                
                con->close();
                return true;
            }
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
            
        }
    }
    return false;
}
bool DB_INSERT_SIP(const Device *device,DEV_SIP *sip){
    if(getSIPParam(device->LoginID,sip)){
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
            /*sqlQuery = "UPDATE `EQUIPEMENT` SET SIP_Login=? WHERE ID_DB =? ";
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,sip->userName);
            pstmt->setString(2, device->ID_DB_EQUIPEMENT);
            pstmt->executeUpdate();*/
            //insert hik info
            if(!test){
                sqlQuery = "INSERT INTO `Hik_info_Axpro` (sip_localPort,sip_enabled,sip_registerStatus,sip_addressingFormatType,\
                sip_registrarIP,sip_registrarPort,sip_expires,sip_userName,ID_Equipement) VALUES(?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,sip->localPort);
                pstmt->setInt(2,sip->enabled);
                pstmt->setInt(3,sip->registerStatus);
                pstmt->setString(4,sip->addressingFormatType);
                pstmt->setString(5,sip->registrar);
                pstmt->setInt(6,sip->registrarPort);
                pstmt->setInt(7,sip->expires);
                pstmt->setString(8,sip->userName);
                pstmt->setString(9, device->ID_DB_EQUIPEMENT);
                pstmt->execute();

            }
            else{
                sqlQuery = "UPDATE `Hik_info_Axpro` SET sip_localPort=?,sip_enabled=?,sip_registerStatus=?,sip_addressingFormatType=?,\
                sip_registrarIP=?,sip_registrarPort=?,sip_expires=?,sip_userName=? WHERE ID_Equipement =? ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,sip->localPort);
                pstmt->setInt(2,sip->enabled);
                pstmt->setInt(3,sip->registerStatus);
                pstmt->setString(4,sip->addressingFormatType);
                pstmt->setString(5,sip->registrar);
                pstmt->setInt(6,sip->registrarPort);
                pstmt->setInt(7,sip->expires);
                pstmt->setString(8,sip->userName);
                pstmt->setString(9, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();

            }
            if(sip->twoWay){
                sqlQuery = "UPDATE `Hik_info_Axpro` SET sip_protocolType=?,sip_sirenID=?,sip_recheckPriorityMode=? WHERE ID_Equipement =? ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setString(1,sip->protocol);
                pstmt->setInt(2,sip->sirenID);
                pstmt->setString(3,sip->mode);
                pstmt->setString(4, device->ID_DB_EQUIPEMENT);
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
bool DB_UPDATE_SIP(const Device *device,DEV_SIP *sip,char *resp){
    if(setSIPParam(device->LoginID,sip,resp)){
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
            if(test){
                sqlQuery = "UPDATE `Hik_info_Axpro` SET sip_localPort=?,sip_enabled=?,sip_registerStatus=?,sip_addressingFormatType=?,\
                sip_registrarIP=?,sip_registrarPort=?,sip_expires=?,sip_userName=?,sip_password=? WHERE ID_Equipement =? ";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,sip->localPort);
                pstmt->setInt(2,sip->enabled);
                pstmt->setInt(3,sip->registerStatus);
                pstmt->setString(4,sip->addressingFormatType);
                pstmt->setString(5,sip->registrar);
                pstmt->setInt(6,sip->registrarPort);
                pstmt->setInt(7,sip->expires);
                pstmt->setString(8,sip->userName);
                pstmt->setString(9,sip->password);
                pstmt->setString(10, device->ID_DB_EQUIPEMENT);
                pstmt->executeUpdate();
                
                con->close();
                return true;
            }
        }
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
     if (con) con->close();
            
        }
    }
    return false;
}
///GET ISAPI/SecurityCP/TwoWayAudio/paramCfg/capabiliti
///GET ISAPI/SecurityCP/TwoWayAudio/paramCfg?format=json
//PUT /ISAPI/SecurityCP/TwoWayAudio/paramCfg?format=json
//PUT /ISAPI/System/Network/SIP/1?security=1&iv=dc5415d0621f9bfc7aacf2185cee1aa8
//PUT /ISAPI/SecurityCP/TwoWayAudio/paramCfg?format=json
//{"enabled":false}: