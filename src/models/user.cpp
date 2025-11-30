
#include "../include/models/user.h"
#include "../include/models/module.h"
/*user management*/
bool getUserMangCap(const LONG lLoginID){
    string url="GET /ISAPI/Security/users/1/capabilities";
    char *msg1=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_UserList.xml",1,&msg1);
    //printf("message\n%s\n",msg1);
    if(msg1) delete[] msg1;
    msg1=nullptr;
    url="GET /ISAPI/Security/users/2/capabilities";
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_UserList.xml",1,&msg1);
    //printf("message\n%s\n",msg1);
    if(msg1) delete[] msg1;
    msg1=nullptr;
    url="GET /ISAPI/Security/users/122/capabilities";
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)url.c_str(),"./xml/XML_UserList.xml",1,&msg1);
    //printf("message\n%s\n",msg1);
    
   // if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./json/JSON_UserCfgCap.txt")) return true;
    return false;
}
int getAllUserParam(const LONG lLoginID,DEV_USER *user){
    //getUserMangCap(lLoginID);
    int maxUser=getMaxOf(lLoginID,"userNum");
    char *msg1=nullptr;
    /*string t="GET /ISAPI/SecurityCP/Configuration/users?format=json";
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)t.c_str(),"./xml/XML_UserList.xml",maxUser,&msg1);
    if(msg1) cerr<<msg1<<endl;
    ///
    t="GET /ISAPI/SecurityCP/Configuration/remoteCfgPermissonUserName?format=json";
    if(msg1) delete [] msg1;
    msg1=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)t.c_str(),"./xml/XML_UserList.xml",maxUser,&msg1);
    if(msg1) cerr<<msg1<<endl;*/


    char url[]="GET /ISAPI/Security/users";
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,url,"./xml/XML_UserList.xml",maxUser,&msg);
    //if(msg) cerr<<msg<<endl;
    if(msg!=nullptr){
        
        try{
            xml_node<> *root_node,*card_node,*keyfob_node;
            xml_document<> doc;
            doc.parse<0>(&msg[0]);
            root_node=doc.first_node("UserList");
            if(root_node){
                DEV_USER *current;
                DEV_USER *prev;
                current=user;
                prev=user;
                for(xml_node<> *user_node=root_node->first_node("User");user_node;user_node=user_node->next_sibling()){
                    if(current==nullptr){
                        current=new DEV_USER();
                        prev->next_user=current;
                        prev=current;
                    }
                    if(user_node->first_node("id")) 
                            current->userID=atoi(user_node->first_node("id")->value());
                    if(user_node->first_node("userNo"))     
                            current->userNo=atoi(user_node->first_node("userNo")->value());
                    if(user_node->first_node("userOperateType"))
                            current->userOperateType=atoi(user_node->first_node("userOperateType")->value());
                    if(user_node->first_node("enabled")){
                        if(strcmp(user_node->first_node("enabled")->value(),"true")) current->enabled=false;
                            else current->enabled=true;
                    }  
                    ///
                    if(user_node->first_node("singleKeypadEnable")){
                        if(strcmp(user_node->first_node("singleKeypadEnable")->value(),"true")) current->singleKeypadEnable=false;
                            else current->singleKeypadEnable=true;   
                    }
                    ///
                    if(user_node->first_node("invalidkeypadPassword")){
                        if(strcmp(user_node->first_node("invalidkeypadPassword")->value(),"true")) current->invalidkeypadPassword=false;
                            else current->invalidkeypadPassword=true;
                    }
                    
                    //
                    if(user_node->first_node("invalidDuressPassword")){
                        if(strcmp(user_node->first_node("invalidDuressPassword")->value(),"true")) current->invalidDuressPassword=false;
                    else current->invalidDuressPassword=true;
                    }
                    
                    //
                    if(user_node->first_node("userName"))
                            strcpy(current->userName,user_node->first_node("userName")->value());
                    if(user_node->first_node("userLevel"))
                            strcpy(current->userLevel,user_node->first_node("userLevel")->value());
                    
                    //printf("user %s\n",current->userName);
                    card_node=user_node->first_node("cardList");
                    for(xml_node<> *node1=card_node->first_node("card");node1;node1=node1->next_sibling()){
                        if(node1->first_node("id")) 
                            current->tag.push_back(atoi(node1->first_node("id")->value()));
                        if(node1->first_node("name")) 
                            current->tag_name.push_back(node1->first_node("name")->value());
                    }
                    keyfob_node=user_node->first_node("remoteCtrlList");
                    for(xml_node<> *node1=keyfob_node->first_node("remoteCtrl");node1;node1=node1->next_sibling()){
                        if(node1->first_node("id")) 
                            current->keyfob.push_back(atoi(node1->first_node("id")->value()));
                        if(node1->first_node("name")) 
                            current->keyfob_name.push_back(node1->first_node("name")->value());
                    }
                    current->perm=new DEV_USER_PERM();
                    current->perm->userID=current->userID;
                    getUserPerm(lLoginID,current->perm);
                    current=current->next_user;

                }
                return 1;
            }
            
        }
        catch (const rapidxml::parse_error& e){
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;
        }

    }
    return 0;
}
int getUserParam(const LONG lLoginID,DEV_USER *user){
    string str="GET /ISAPI/Security/users/"+to_string(user->userID);
    char *msg=nullptr;
    NET_CMS_ISAPI_GET_BUFF(lLoginID,(char*)str.c_str(),"./xml/XML_UserList.xml",1,&msg);
    //printf("message\n%s\n",msg);
    if(msg!=nullptr){
        try{
            xml_node<> *user_node,*card_node,*keyfob_node;
            xml_document<> doc;
            doc.parse<0>(&msg[0]);
            user_node=doc.first_node("User");
            if(user_node){
                if(user_node->first_node("id")) 
                    user->userID=atoi(user_node->first_node("id")->value());
                if(user_node->first_node("userNo"))     
                    user->userNo=atoi(user_node->first_node("userNo")->value());
                if(user_node->first_node("userOperateType"))
                    user->userOperateType=atoi(user_node->first_node("userOperateType")->value());
                if(user_node->first_node("enabled")){
                if(strcmp(user_node->first_node("enabled")->value(),"true")) user->enabled=false;
                    else user->enabled=true;
                }  
                ///
                if(user_node->first_node("singleKeypadEnable")){
                if(strcmp(user_node->first_node("singleKeypadEnable")->value(),"true")) user->singleKeypadEnable=false;
                    else user->singleKeypadEnable=true;   
                }
                ///
                if(user_node->first_node("invalidkeypadPassword")){
                if(strcmp(user_node->first_node("invalidkeypadPassword")->value(),"true")) user->invalidkeypadPassword=false;
                    else user->invalidkeypadPassword=true;
                }
                
                //
                if(user_node->first_node("invalidDuressPassword")){
                if(strcmp(user_node->first_node("invalidDuressPassword")->value(),"true")) user->invalidDuressPassword=false;
                else user->invalidDuressPassword=true;
                }
                
                //
                if(user_node->first_node("userName"))
                    strcpy(user->userName,user_node->first_node("userName")->value());
                if(user_node->first_node("userLevel"))
                    strcpy(user->userLevel,user_node->first_node("userLevel")->value());
                card_node=user_node->first_node("cardList");
                for(xml_node<> *node1=card_node->first_node("card");node1;node1=node1->next_sibling()){
                    if(node1->first_node("id")) 
                        user->tag.push_back(atoi(node1->first_node("id")->value()));
                    if(node1->first_node("name")) 
                        user->tag_name.push_back(node1->first_node("name")->value());
                }
                keyfob_node=user_node->first_node("remoteCtrlList");
                for(xml_node<> *node1=keyfob_node->first_node("remoteCtrl");node1;node1=node1->next_sibling()){
                    if(node1->first_node("id")) 
                        user->keyfob.push_back(atoi(node1->first_node("id")->value()));
                    if(node1->first_node("name")) 
                        user->keyfob_name.push_back(node1->first_node("name")->value());
                }
                user->perm=new DEV_USER_PERM();
                user->perm->userID=user->userID;
                getUserPerm(lLoginID,user->perm);
                return 1;
            }
          
        }
        catch (const rapidxml::parse_error& e){
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
            return 0;
        }
        
    }
    return 0;
}
//Set A User's Parameters
int setUserParam(const LONG lLoginID,DEV_USER *user,char *resp){
    string str="PUT /ISAPI/Security/users/"+to_string(user->userID);
    xml_document<> doc;
    xml_node<>* root = doc.allocate_node(node_element, "User");
    doc.append_node(root);
    xml_node<>* child = doc.allocate_node(node_element, "id",to_string(user->userID).c_str());
    root->append_node(child);
   // xml_node<>* child1 = doc.allocate_node(node_element, "enabled",user->enabled?"true":"false");
   // root->append_node(child1);
    xml_node<>* child2 = doc.allocate_node(node_element, "userName",user->userName);
    root->append_node(child2);
    if(string(user->duressPassword)!=""){
        xml_node<>* child3 = doc.allocate_node(node_element, "duressPassword",user->duressPassword);
        root->append_node(child3);
    }
    if(string(user->keypadPassword)!=""){
        xml_node<>* child4 = doc.allocate_node(node_element, "keypadPassword",user->keypadPassword);
        root->append_node(child4);
    }
    xml_node<>* child5 = doc.allocate_node(node_element, "userOperateType",to_string(user->userOperateType).c_str());
    root->append_node(child5);
    xml_node<>* child6 = doc.allocate_node(node_element, "singleKeypadEnable",user->singleKeypadEnable?"true":"false");
    root->append_node(child6);
    /*int i=0;
    int size=user->keyfob.size();
   
    xml_node<>* child5 = doc.allocate_node(node_element, "remoteCtrlList");
    root->append_node(child5);
    while(i<size){
        xml_node<>* child51 = doc.allocate_node(node_element, "remoteCtrl");
        child5->append_node(child51);
        xml_node<>* child511 = doc.allocate_node(node_element, "id",to_string(user->keyfob[i]).c_str());
        child51->append_node(child511);
        i++;

    }
    i=0;
    size=user->tag.size();
    xml_node<>* child6 = doc.allocate_node(node_element, "cardList");
    root->append_node(child6);
    while(i<size){
        xml_node<>* child61 = doc.allocate_node(node_element, "card");
        child6->append_node(child61);
        xml_node<>* child611 = doc.allocate_node(node_element, "id",to_string(user->tag[i]).c_str());
        child61->append_node(child611);
        i++;

    }*/

    
    
    /*xml_node<>* child4 = doc.allocate_node(node_element, "DefaultGateway");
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
    child6->append_node(child61);*/
    std::string xml_as_string;
    rapidxml::print(std::back_inserter(xml_as_string), doc);
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
   // printf("response \n%s\n",msg);
    return getXmlResponse(msg,resp);
}
//Delete user
int deleteUser(const LONG lLoginID,const int  userID,char* resp){
    string str="DELETE /ISAPI/Security/users/"+to_string(userID);
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),"","./xml/XML_ResponseStatus.xml",&msg);
   // printf("response \n%s\n",msg);
    return getXmlResponse(msg,resp);
}
//add user
int addUser(const LONG lLoginID,DEV_USER *user,char *resp){
/*<?xml version="1.0" encoding="utf-8"?>
<User>
<userName>41caa27e02d3429cbdb495416fdbb8f7</userName>
<userOperateType>2</userOperateType>
<singleKeypadEnable>false</singleKeypadEnable>
</User>*/
    string str="POST /ISAPI/Security/users";
    xml_document<> doc;
    xml_node<>* root = doc.allocate_node(node_element, "User");
    doc.append_node(root);
    /*xml_node<>* child = doc.allocate_node(node_element, "id",to_string(user->userID).c_str());
    root->append_node(child);
    xml_node<>* child1 = doc.allocate_node(node_element, "enabled",user->enabled?"true":"false");
    root->append_node(child1);*/
    xml_node<>* child2 = doc.allocate_node(node_element, "userName",user->userName);
    root->append_node(child2);
    if(string(user->duressPassword)!=""){
        xml_node<>* child3 = doc.allocate_node(node_element, "duressPassword",user->duressPassword);
        root->append_node(child3);
    }
    if(string(user->keypadPassword)!=""){
        xml_node<>* child4 = doc.allocate_node(node_element, "keypadPassword",user->keypadPassword);
        root->append_node(child4);
    }
    xml_node<>* child5 = doc.allocate_node(node_element, "userOperateType",to_string(user->userOperateType).c_str());
    root->append_node(child5);
    xml_node<>* child6 = doc.allocate_node(node_element, "singleKeypadEnable",user->singleKeypadEnable?"true":"false");
    root->append_node(child6);
    std::string xml_as_string;
    rapidxml::print(std::back_inserter(xml_as_string), doc);
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
   // printf("response \n%s\n",msg);
   if(msg){
    try{
        xml_node<> *user_node;
        xml_document<> doc;
        doc.parse<0>(&msg[0]);
        user_node=doc.first_node("User");
        if(user_node){
            if(user_node->first_node("id")) 
                user->userID=atoi(user_node->first_node("id")->value());
        return 1;
        }
        xml_node<> *node=doc.first_node("ResponseStatus");
        if(node){
        if(node->first_node("errorMsg"))
            strcpy(resp,node->first_node("errorMsg")->value());
        }
    }
    catch (const rapidxml::parse_error& e){
        cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
    }
}
    return 0;;
}
/************************************/
/*user permission*/
bool getUserPermissionCfgCap(const LONG lLoginID){
    char url[]="GET /ISAPI/Security/UserPermission/capabilities";
    if(NET_CMS_ISAPI_GET_CAP(lLoginID,url,"./xml/XML_Cap_UserPermissionList.xml")) return true;
    return false;
}
int getUserPerm(const LONG lLoginID,DEV_USER_PERM *userPerm){
    if(getUserPermissionCfgCap){
        // get user's permission     
        std::string url="GET /ISAPI/Security/UserPermission/"+to_string(userPerm->userID);
        char urlSz[url.length()+1];
        strcpy(urlSz,url.c_str());
        char *msg=nullptr;
        NET_CMS_ISAPI_GET_BUFF(lLoginID,urlSz,"./xml/XML_UserPermissionList.xml",2,&msg);
      // cerr<<msg<<endl;    
        if(msg!=nullptr){
            try{
                xml_node<> *root_node;
                xml_document<> doc;
                doc.parse<0>(&msg[0]);
                root_node=doc.first_node("UserPermission");
                if(root_node){
                    if(root_node->first_node("subUserType"))
                        strcpy(userPerm->subUserType,root_node->first_node("subUserType")->value());
                    if(root_node->first_node("userType"))
                        strcpy(userPerm->userType,root_node->first_node("userType")->value());
                    /// remote
                    xml_node<> * remote_node=root_node->first_node("remotePermission");
                    if(remote_node){
                        userPerm->remote=1;
                        if(remote_node->first_node("logOrStateCheck")){
                            if(strcmp(remote_node->first_node("logOrStateCheck")->value(),"true")) userPerm->logsView=0;
                            else userPerm->logsView=1;
                        }
                        if(remote_node->first_node("parameterConfig")){
                            if(strcmp(remote_node->first_node("parameterConfig")->value(),"true")) userPerm->parameterCfg=0;
                            else userPerm->parameterCfg=1;
                        }
                        if(remote_node->first_node("restartOrShutdown")){
                            if(strcmp(remote_node->first_node("restartOrShutdown")->value(),"true")) userPerm->restartShutdown=0;
                            else userPerm->restartShutdown=1;
                        }
                        if(remote_node->first_node("upgrade")){
                            if(strcmp(remote_node->first_node("upgrade")->value(),"true")) userPerm->upgrade=0;
                            else userPerm->upgrade=1;
                        }
                        if(remote_node->first_node("subSysOrZoneArm")){
                            if(strcmp(remote_node->first_node("subSysOrZoneArm")->value(),"true")) userPerm->remoteArm=0;
                            else userPerm->remoteArm=1;
                        }
                        if(remote_node->first_node("subSysOrZoneDisarm")){
                            if(strcmp(remote_node->first_node("subSysOrZoneDisarm")->value(),"true")) userPerm->remoteDisarm=0;
                            else userPerm->remoteDisarm=1;
                        }
                        if(remote_node->first_node("subSysOrZoneClearArm")){
                            if(strcmp(remote_node->first_node("subSysOrZoneClearArm")->value(),"true")) userPerm->clearAlarm=0;
                            else userPerm->clearAlarm=1;
                        }
                        if(remote_node->first_node("zoneBypass")){
                            if(strcmp(remote_node->first_node("zoneBypass")->value(),"true")) userPerm->zoneBypass=0;
                            else userPerm->zoneBypass=1;
                        }
                        if(remote_node->first_node("zoneBypassRecover")){
                            if(strcmp(remote_node->first_node("zoneBypassRecover")->value(),"true")) userPerm->zoneBypassRecover=0;
                            else userPerm->zoneBypassRecover=1;
                        }
                        if(remote_node->first_node("operateOutput")){
                            if(strcmp(remote_node->first_node("operateOutput")->value(),"true")) userPerm->remoteAutomatisation=0;
                            else userPerm->remoteAutomatisation=1;
                        }
                        if(remote_node->first_node("subSystemManagement")){
                            if(strcmp(remote_node->first_node("subSystemManagement")->value(),"true")) userPerm->subSysManagement=0;
                            else userPerm->subSysManagement=1;
                        }
                        xml_node<> *list_node=remote_node->first_node("subSystemList");
                        if(list_node){
                            int maxPartition=getMaxOf(lLoginID,"partitionNum");
                            for (xml_node<> *child = list_node->first_node("subSystem"); child != nullptr; child = child->next_sibling()){
                                userPerm->subSystem.push_back(atoi(child->value()));
                               // printf("id %d \n",atoi(child->value()));

                            }
                        }
                        list_node=remote_node->first_node("supportLinkageSubSystemList");
                        if(list_node){
                            int maxPartition=getMaxOf(lLoginID,"partitionNum");
                            for (xml_node<> *child = list_node->first_node("subSystem"); child != nullptr; child = child->next_sibling()){
                                userPerm->supportLinkageSubSystemList.push_back(atoi(child->value()));
                                //printf("id %d \n",atoi(child->value()));
                            }
                        }
                        list_node=remote_node->first_node("userOfModifyUserPermissionList");
                        if(list_node){
                            for (xml_node<> *child = list_node->first_node("userOfModifyUserPermission"); child != nullptr; child = child->next_sibling()){
                                if(child->first_node("subUserType")){
                                    userPerm->userOfModifyUserPermissionList.push_back(child->first_node("subUserType")->value());
                                }
                                
                            }
                        }
                        list_node=remote_node->first_node("userOfModifyKeypadPasswordList");
                        if(list_node){
                            int i=0;
                            for (xml_node<> *child = list_node->first_node("userOfModifyKeypadPassword"); child != nullptr; child = child->next_sibling()){
                                if(child->first_node("subUserType")){
                                    userPerm->userOfModifyKeypadPasswordList.push_back(child->first_node("subUserType")->value());
                                    //printf("id %s \n",child->first_node("subUserType")->value());
                                }
                            }
                        }
                    }
                    //// local
                    xml_node<> * local_node=root_node->first_node("localPermission");
                    if(local_node){
                        userPerm->local=1;
                        if(local_node->first_node("subSysOrZoneArm")){
                            if(strcmp(local_node->first_node("subSysOrZoneArm")->value(),"true")) userPerm->localArm=0;
                            else userPerm->localArm=1;
                        }
                        if(local_node->first_node("ptzControl")){
                            if(strcmp(local_node->first_node("ptzControl")->value(),"true")) userPerm->ptz=0;
                            else userPerm->ptz=1;
                        }
                        if(local_node->first_node("subSysOrZoneDisarm")){
                            if(strcmp(local_node->first_node("subSysOrZoneDisarm")->value(),"true")) userPerm->localDisarm=0;
                            else userPerm->localDisarm=1;
                        }

                        if(local_node->first_node("operateOutput")){
                            if(strcmp(local_node->first_node("operateOutput")->value(),"true")) userPerm->localAutomatisation=0;
                            else userPerm->localAutomatisation=1;
                        }
                        xml_node<> *list_node=local_node->first_node("subSystemList");
                        if(list_node){
                            int maxPartition=getMaxOf(lLoginID,"partitionNum");
                            for (xml_node<> *child = list_node->first_node("subSystem"); child != nullptr; child = child->next_sibling()){
                                userPerm->local_subSystem.push_back(atoi(child->value()));
                            }
                        }
                        list_node=local_node->first_node("supportLinkageSubSystemList");
                        if(list_node){
                            int maxPartition=getMaxOf(lLoginID,"partitionNum");
                            for (xml_node<> *child = list_node->first_node("subSystem"); child != nullptr; child = child->next_sibling()){
                                userPerm->local_supportLinkageSubSystemList.push_back(atoi(child->value()));
                                //printf("id %d \n",atoi(child->value()));
                                
                            }

                        }
                    }
                }
                return 1;
            }
                
            catch (const rapidxml::parse_error& e){
                    cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] XML: " << e.what() << std::endl;
                    return 0;
            }
        }
    }
    return 0;
}
int setUserPerm(const LONG lLoginID,DEV_USER_PERM *perm,char *resp){
    string str="PUT /ISAPI/Security/UserPermission/"+to_string(perm->userID);
    xml_document<> doc;
    xml_node<>* root = doc.allocate_node(node_element, "UserPermission");
    doc.append_node(root);
    xml_node<>* child = doc.allocate_node(node_element, "id",to_string(perm->userID).c_str());
    root->append_node(child);
    xml_node<>* child1 = doc.allocate_node(node_element, "userID",to_string(perm->userID).c_str());
    root->append_node(child1);
    xml_node<>* child2 = doc.allocate_node(node_element, "userType",perm->userType);
    root->append_node(child2);
    xml_node<>* child21 = doc.allocate_node(node_element, "subUserType",perm->subUserType);
    root->append_node(child21);
    int i=0;
    if(perm->local==1){
        xml_node<>* child3 = doc.allocate_node(node_element, "localPermission");
        root->append_node(child3);
        xml_node<>* child31 = doc.allocate_node(node_element, "ptzControl",perm->ptz?"true":"false");
        child3->append_node(child31);
        xml_node<>* child32 = doc.allocate_node(node_element, "subSysOrZoneArm",perm->localArm?"true":"false");
        child3->append_node(child32);
        xml_node<>* child33 = doc.allocate_node(node_element, "subSysOrZoneDisarm",perm->localDisarm?"true":"false");
        child3->append_node(child33);
        xml_node<>* child34 = doc.allocate_node(node_element, "operateOutput",perm->localAutomatisation?"true":"false");
        child3->append_node(child34);
        if(string(perm->userType)=="operator"){
        xml_node<>* child35 = doc.allocate_node(node_element, "subSystemList");
        child3->append_node(child35);
        while(i<perm->local_subSystem.size()){
            char *value = doc.allocate_string(to_string(perm->local_subSystem[i]).c_str());
            xml_node<>* child351 = doc.allocate_node(node_element, "subSystem",value);
            child35->append_node(child351);
            i++;
        }
        }
    }
    if(perm->remote==1){
        xml_node<>* child3 = doc.allocate_node(node_element, "remotePermission");
        root->append_node(child3);
        xml_node<>* child31 = doc.allocate_node(node_element, "logOrStateCheck",perm->logsView?"true":"false");
        child3->append_node(child31);
        xml_node<>* child32 = doc.allocate_node(node_element, "parameterConfig",perm->parameterCfg?"true":"false");
        child3->append_node(child32);
        xml_node<>* child33 = doc.allocate_node(node_element, "restartOrShutdown",perm->restartShutdown?"true":"false");
        child3->append_node(child33);
        xml_node<>* child34 = doc.allocate_node(node_element, "upgrade",perm->upgrade?"true":"false");
        child3->append_node(child34);
        if(string(perm->userType)=="operator"){
        xml_node<>* child35 = doc.allocate_node(node_element, "subSystemList");
        child3->append_node(child35);
        while(i<perm->subSystem.size()){
            char *value = doc.allocate_string(to_string(perm->subSystem[i]).c_str());
            xml_node<>* child351 = doc.allocate_node(node_element, "subSystem",value);
            child35->append_node(child351);
            i++;
        }
        }
        xml_node<>* child36 = doc.allocate_node(node_element, "subSysOrZoneArm",perm->remoteArm?"true":"false");
        child3->append_node(child36);
        xml_node<>* child37 = doc.allocate_node(node_element, "subSysOrZoneDisarm",perm->remoteDisarm?"true":"false");
        child3->append_node(child37);
        xml_node<>* child38 = doc.allocate_node(node_element, "subSysOrZoneClearArm",perm->clearAlarm?"true":"false");
        child3->append_node(child38);
        xml_node<>* child39 = doc.allocate_node(node_element, "zoneBypass",perm->zoneBypass?"true":"false");
        child3->append_node(child39);
        xml_node<>* child40 = doc.allocate_node(node_element, "zoneBypassRecover",perm->zoneBypassRecover?"true":"false");
        child3->append_node(child40);
        xml_node<>* child41 = doc.allocate_node(node_element, "operateOutput",perm->remoteAutomatisation?"true":"false");
        child3->append_node(child41);
        xml_node<>* child42 = doc.allocate_node(node_element, "subSystemManagement",perm->subSysManagement?"true":"false");
        child3->append_node(child42);
    }
    
    std::string xml_as_string;
    rapidxml::print(std::back_inserter(xml_as_string), doc);
    char *msg=nullptr;
    NET_CMS_ISAPI_PUT(lLoginID,(char*)str.c_str(),xml_as_string,"./xml/XML_ResponseStatus.xml",&msg);
   // printf("response \n%s\n",msg);
    return getXmlResponse(msg,resp);
}
/****DB*/
bool DB_INSERT_ALL_USERS(const Device *device,DEV_USER *userList){
    // get all users into the list
    if(getAllUserParam(device->LoginID,userList) && userList->userID!=-1){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);

            int result;
            string sqlQuery;
            string ID_Device_s=device->ID_DB_EQUIPEMENT;
            DEV_USER *p=userList;
            
            while (p)
            {
                
                // /* user info 
                std::string userID_s= to_string(p->userID);
                
                ///* user permission info 
                std::string supportLinkageSubSystemList_s="";
                std::string subSystem_s="";
                std::string local_supportLinkageSubSystemList_s="";
                std::string local_subSystem_s="";
                std::string userOfModifyKeypadPasswordList_s="";
                std::string userOfModifyUserPermissionList_s="";
                if(p->perm->supportLinkageSubSystemList.size())
                    vectorToString(p->perm->supportLinkageSubSystemList,&supportLinkageSubSystemList_s);
                if(p->perm->subSystem.size())
                    vectorToString(p->perm->subSystem,&subSystem_s);
                if(p->perm->local_supportLinkageSubSystemList.size())
                    vectorToString(p->perm->local_supportLinkageSubSystemList,&local_supportLinkageSubSystemList_s);
                if(p->perm->local_subSystem.size())
                    vectorToString(p->perm->local_subSystem,&local_subSystem_s);
                if(p->perm->userOfModifyKeypadPasswordList.size())
                    vectorToString(p->perm->userOfModifyKeypadPasswordList,&userOfModifyKeypadPasswordList_s);
                if(p->perm->userOfModifyUserPermissionList.size())
                    vectorToString(p->perm->userOfModifyUserPermissionList,&userOfModifyUserPermissionList_s);
    
                string ID_DB_User="";
                // check if user exist 
                sqlQuery = "SELECT ID_DB FROM `user_axpro` WHERE ID_Equipement ='"+ID_Device_s+"' AND userID ="+userID_s ;
                bool test=false;
                std::unique_ptr<sql::Statement> stmt(con->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    test=true;
                    ID_DB_User=res->getString(1);
                    break;
                }
                
                if(!test){
                    /// insert new user info in DB
                    sqlQuery= "INSERT INTO `user_axpro` (userNo, enabled, userName,userLevel, subUserType,\
                     singleKeypadEnable,invalidkeypadPassword,invalidDuressPassword,userOperateType,ID_Equipement,userID)\
                      VALUES (?,?,?,?,?,?,?,?,?,?,? )";
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setInt(1,p->userNo);
                    pstmt->setInt(2,p->enabled);
                    pstmt->setString(3,p->userName);
                    pstmt->setString(4,p->userLevel);
                    pstmt->setString(5,p->perm->userType);
                    pstmt->setInt(6,p->singleKeypadEnable);
                    pstmt->setInt(7,p->invalidkeypadPassword);
                    pstmt->setInt(8,p->invalidDuressPassword);
                    pstmt->setInt(9,p->userOperateType);
                    pstmt->setString(10, ID_Device_s);
                    pstmt->setInt(11,p->userID);
                    pstmt->execute();
                    // insertnew permission
                    sqlQuery = "SELECT ID_DB FROM `user_axpro` WHERE ID_Equipement ='"+ID_Device_s+"' AND userID ="+userID_s ;
                    stmt.reset(con->createStatement());
                    res.reset(stmt->executeQuery(sqlQuery));
                    while (res->next()) {
                        ID_DB_User=res->getString(1);
                        break;
                    }
                    sqlQuery="INSERT INTO `permission_axpro` (logsView, parameterCfg, restartShutdown,\
                     upgrade,remoteArm, localArm, remoteDisarm,localDisarm, clearAlarm, zoneBypass,\
                      remoteAutomatisation, localAutomatisation, subSysMangement, supportLinkageSubSystemList,\
                       subSystem, userOfModifyKeypadPasswordList,userOfModifyUserPermissionList, localSubSystemList,localSupportLinkageSubSystemList,\
                       ID_user) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                    std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery));
                    pstmt1->setInt(1,p->perm->logsView);
                    pstmt1->setInt(2,p->perm->parameterCfg);
                    pstmt1->setInt(3,p->perm->restartShutdown);
                    pstmt1->setInt(4,p->perm->upgrade);
                    pstmt1->setInt(5,p->perm->remoteArm);
                    pstmt1->setInt(6,p->perm->localArm);
                    pstmt1->setInt(7,p->perm->remoteDisarm);
                    pstmt1->setInt(8,p->perm->localDisarm);
                    pstmt1->setInt(9,p->perm->clearAlarm);
                    pstmt1->setInt(10,p->perm->zoneBypass);
                    pstmt1->setInt(11,p->perm->remoteAutomatisation);
                    pstmt1->setInt(12,p->perm->localAutomatisation);
                    pstmt1->setInt(13,p->perm->subSysManagement);
                    pstmt1->setString(14,supportLinkageSubSystemList_s);
                    pstmt1->setString(15,subSystem_s);
                    pstmt1->setString(16,userOfModifyKeypadPasswordList_s);
                    pstmt1->setString(17,userOfModifyUserPermissionList_s);
                    pstmt1->setString(18,local_subSystem_s);
                    pstmt1->setString(19,local_supportLinkageSubSystemList_s);
                    pstmt1->setString(20, ID_DB_User);
                    pstmt1->execute();

                }
                else{
                    // update user
                    sqlQuery = "UPDATE `user_axpro` SET userNo=?, enabled=?, userName=?,userLevel=?, subUserType=?,\
                     singleKeypadEnable=?,invalidkeypadPassword=?,invalidDuressPassword=?,userOperateType=? WHERE ID_DB="+ID_DB_User;
                    std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                    pstmt->setInt(1,p->userNo);
                    pstmt->setInt(2,p->enabled);
                    pstmt->setString(3,p->userName);
                    pstmt->setString(4,p->userLevel);
                    pstmt->setString(5,p->perm->userType);
                    pstmt->setInt(6,p->singleKeypadEnable);
                    pstmt->setInt(7,p->invalidkeypadPassword);
                    pstmt->setInt(8,p->invalidDuressPassword);
                    pstmt->setInt(9,p->userOperateType);
                    pstmt->executeUpdate();
                    // update user permission
                    sqlQuery="UPDATE `permission_axpro` SET logsView=?, parameterCfg=?, restartShutdown=?,\
                     upgrade=?,remoteArm=?, localArm=?, remoteDisarm=?,localDisarm=?, clearAlarm=?, zoneBypass=?,\
                      remoteAutomatisation=?, localAutomatisation=?, subSysMangement=?, supportLinkageSubSystemList=?,\
                       subSystem=?, userOfModifyKeypadPasswordList=?,userOfModifyUserPermissionList=?, localSubSystemList=?,localSupportLinkageSubSystemList=?  WHERE ID_user="+ID_DB_User;
                    std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery));
                    pstmt1->setInt(1,p->perm->logsView);
                    pstmt1->setInt(2,p->perm->parameterCfg);
                    pstmt1->setInt(3,p->perm->restartShutdown);
                    pstmt1->setInt(4,p->perm->upgrade);
                    pstmt1->setInt(5,p->perm->remoteArm);
                    pstmt1->setInt(6,p->perm->localArm);
                    pstmt1->setInt(7,p->perm->remoteDisarm);
                    pstmt1->setInt(8,p->perm->localDisarm);
                    pstmt1->setInt(9,p->perm->clearAlarm);
                    pstmt1->setInt(10,p->perm->zoneBypass);
                    pstmt1->setInt(11,p->perm->remoteAutomatisation);
                    pstmt1->setInt(12,p->perm->localAutomatisation);
                    pstmt1->setInt(13,p->perm->subSysManagement);
                    pstmt1->setString(14,supportLinkageSubSystemList_s);
                    pstmt1->setString(15,subSystem_s);
                    pstmt1->setString(16,userOfModifyKeypadPasswordList_s);
                    pstmt1->setString(17,userOfModifyUserPermissionList_s);
                    pstmt1->setString(18,local_subSystem_s);
                    pstmt1->setString(19,local_supportLinkageSubSystemList_s);
                    pstmt1->executeUpdate();
                }  
                
                p=p->next_user;

                    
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
bool DB_INSERT_USER(const Device *device, DEV_USER *p){
    // get all users into the list
    if(getUserParam(device->LoginID,p)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);

            int result;
            string sqlQuery;
            string ID_Device_s=device->ID_DB_EQUIPEMENT;
            // /* user info 
            std::string userID_s= to_string(p->userID);
            
            ///* user permission info 
            std::string supportLinkageSubSystemList_s="";
            std::string subSystem_s="";
            std::string local_supportLinkageSubSystemList_s="";
            std::string local_subSystem_s="";
            std::string userOfModifyKeypadPasswordList_s="";
            std::string userOfModifyUserPermissionList_s="";
            if(p->perm->supportLinkageSubSystemList.size())
                vectorToString(p->perm->supportLinkageSubSystemList,&supportLinkageSubSystemList_s);
            if(p->perm->subSystem.size())
                vectorToString(p->perm->subSystem,&subSystem_s);
            if(p->perm->local_supportLinkageSubSystemList.size())
                vectorToString(p->perm->local_supportLinkageSubSystemList,&local_supportLinkageSubSystemList_s);
            if(p->perm->local_subSystem.size())
                vectorToString(p->perm->local_subSystem,&local_subSystem_s);
            if(p->perm->userOfModifyKeypadPasswordList.size())
                vectorToString(p->perm->userOfModifyKeypadPasswordList,&userOfModifyKeypadPasswordList_s);
            if(p->perm->userOfModifyUserPermissionList.size())
                vectorToString(p->perm->userOfModifyUserPermissionList,&userOfModifyUserPermissionList_s);

            string ID_DB_User="";
            // check if user exist 
            sqlQuery = "SELECT ID_DB FROM `user_axpro` WHERE ID_Equipement ='"+ID_Device_s+"' AND userID ="+userID_s ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_User=res->getString(1);
                break;
            }
            
            if(!test){
                /// insert new user info in DB
                sqlQuery= "INSERT INTO `user_axpro` (userNo, enabled, userName,userLevel, subUserType,\
                    singleKeypadEnable,invalidkeypadPassword,invalidDuressPassword,userOperateType,ID_Equipement,userID)\
                    VALUES (?,?,?,?,?,?,?,?,?,?,? )";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,p->userNo);
                pstmt->setInt(2,p->enabled);
                pstmt->setString(3,p->userName);
                pstmt->setString(4,p->userLevel);
                pstmt->setString(5,p->perm->userType);
                pstmt->setInt(6,p->singleKeypadEnable);
                pstmt->setInt(7,p->invalidkeypadPassword);
                pstmt->setInt(8,p->invalidDuressPassword);
                pstmt->setInt(9,p->userOperateType);
                pstmt->setString(10, ID_Device_s);
                pstmt->setInt(11,p->userID);
                pstmt->execute();
                // insertnew permission
                sqlQuery = "SELECT ID_DB FROM `user_axpro` WHERE ID_Equipement ='"+ID_Device_s+"' AND userID ="+userID_s ;
                stmt.reset(con->createStatement());
                res.reset(stmt->executeQuery(sqlQuery));
                while (res->next()) {
                    ID_DB_User=res->getString(1);
                    break;
                }
                sqlQuery="INSERT INTO `permission_axpro` (logsView, parameterCfg, restartShutdown,\
                    upgrade,remoteArm, localArm, remoteDisarm,localDisarm, clearAlarm, zoneBypass,\
                    remoteAutomatisation, localAutomatisation, subSysMangement, supportLinkageSubSystemList,\
                    subSystem, userOfModifyKeypadPasswordList,userOfModifyUserPermissionList, localSubSystemList,localSupportLinkageSubSystemList,\
                    ID_user) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
                std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery));
                pstmt1->setInt(1,p->perm->logsView);
                pstmt1->setInt(2,p->perm->parameterCfg);
                pstmt1->setInt(3,p->perm->restartShutdown);
                pstmt1->setInt(4,p->perm->upgrade);
                pstmt1->setInt(5,p->perm->remoteArm);
                pstmt1->setInt(6,p->perm->localArm);
                pstmt1->setInt(7,p->perm->remoteDisarm);
                pstmt1->setInt(8,p->perm->localDisarm);
                pstmt1->setInt(9,p->perm->clearAlarm);
                pstmt1->setInt(10,p->perm->zoneBypass);
                pstmt1->setInt(11,p->perm->remoteAutomatisation);
                pstmt1->setInt(12,p->perm->localAutomatisation);
                pstmt1->setInt(13,p->perm->subSysManagement);
                pstmt1->setString(14,supportLinkageSubSystemList_s);
                pstmt1->setString(15,subSystem_s);
                pstmt1->setString(16,userOfModifyKeypadPasswordList_s);
                pstmt1->setString(17,userOfModifyUserPermissionList_s);
                pstmt1->setString(18,local_subSystem_s);
                pstmt1->setString(19,local_supportLinkageSubSystemList_s);
                pstmt1->setString(20, ID_DB_User);
                pstmt1->execute();

            }
            else{
                // update user
                sqlQuery = "UPDATE `user_axpro` SET userNo=?, enabled=?, userName=?,userLevel=?, subUserType=?,\
                    singleKeypadEnable=?,invalidkeypadPassword=?,invalidDuressPassword=?,userOperateType=? WHERE ID_DB="+ID_DB_User;
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,p->userNo);
                pstmt->setInt(2,p->enabled);
                pstmt->setString(3,p->userName);
                pstmt->setString(4,p->userLevel);
                pstmt->setString(5,p->perm->userType);
                pstmt->setInt(6,p->singleKeypadEnable);
                pstmt->setInt(7,p->invalidkeypadPassword);
                pstmt->setInt(8,p->invalidDuressPassword);
                pstmt->setInt(9,p->userOperateType);
                pstmt->executeUpdate();
                // update user permission
                sqlQuery="UPDATE `permission_axpro` SET logsView=?, parameterCfg=?, restartShutdown=?,\
                    upgrade=?,remoteArm=?, localArm=?, remoteDisarm=?,localDisarm=?, clearAlarm=?, zoneBypass=?,\
                    remoteAutomatisation=?, localAutomatisation=?, subSysMangement=?, supportLinkageSubSystemList=?,\
                    subSystem=?, userOfModifyKeypadPasswordList=?,userOfModifyUserPermissionList=?, localSubSystemList=?,localSupportLinkageSubSystemList=?  WHERE ID_user="+ID_DB_User;
                std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery));
                pstmt1->setInt(1,p->perm->logsView);
                pstmt1->setInt(2,p->perm->parameterCfg);
                pstmt1->setInt(3,p->perm->restartShutdown);
                pstmt1->setInt(4,p->perm->upgrade);
                pstmt1->setInt(5,p->perm->remoteArm);
                pstmt1->setInt(6,p->perm->localArm);
                pstmt1->setInt(7,p->perm->remoteDisarm);
                pstmt1->setInt(8,p->perm->localDisarm);
                pstmt1->setInt(9,p->perm->clearAlarm);
                pstmt1->setInt(10,p->perm->zoneBypass);
                pstmt1->setInt(11,p->perm->remoteAutomatisation);
                pstmt1->setInt(12,p->perm->localAutomatisation);
                pstmt1->setInt(13,p->perm->subSysManagement);
                pstmt1->setString(14,supportLinkageSubSystemList_s);
                pstmt1->setString(15,subSystem_s);
                pstmt1->setString(16,userOfModifyKeypadPasswordList_s);
                pstmt1->setString(17,userOfModifyUserPermissionList_s);
                pstmt1->setString(18,local_subSystem_s);
                pstmt1->setString(19,local_supportLinkageSubSystemList_s);
                pstmt1->executeUpdate();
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
bool DB_UPDATE_USER(const Device *device, DEV_USER *p,char *resp){
    if(setUserParam(device->LoginID,p,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);

            int result;
            string sqlQuery;
            string ID_Device_s=device->ID_DB_EQUIPEMENT;
            // /* user info 
            std::string userID_s= to_string(p->userID);
            string ID_DB_User="";
            // check if user exist 
            sqlQuery = "SELECT ID_DB FROM `user_axpro` WHERE ID_Equipement ='"+ID_Device_s+"' AND userID ="+userID_s ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_User=res->getString(1);
                break;
            }
            
            if(!test){
                /// insert new user info in DB
                sqlQuery= "INSERT INTO `user_axpro` (userNo, enabled, userName,userLevel, subUserType,\
                    singleKeypadEnable,invalidkeypadPassword,invalidDuressPassword,userOperateType,ID_Equipement,userID)\
                    VALUES (?,?,?,?,?,?,?,?,?,?,? )";
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,p->userNo);
                pstmt->setInt(2,p->enabled);
                pstmt->setString(3,p->userName);
                pstmt->setString(4,p->userLevel);
                pstmt->setString(5,p->perm->userType);
                pstmt->setInt(6,p->singleKeypadEnable);
                pstmt->setInt(7,p->invalidkeypadPassword);
                pstmt->setInt(8,p->invalidDuressPassword);
                pstmt->setInt(9,p->userOperateType);
                pstmt->setString(10, ID_Device_s);
                pstmt->setInt(11,p->userID);
                pstmt->execute();
                

            }
            else{
                // update user
                sqlQuery = "UPDATE `user_axpro` SET userNo=?, enabled=?, userName=?,userLevel=?, subUserType=?,\
                    singleKeypadEnable=?,invalidkeypadPassword=?,invalidDuressPassword=?,userOperateType=? WHERE ID_DB="+ID_DB_User;
                std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
                pstmt->setInt(1,p->userNo);
                pstmt->setInt(2,p->enabled);
                pstmt->setString(3,p->userName);
                pstmt->setString(4,p->userLevel);
                pstmt->setString(5,p->perm->userType);
                pstmt->setInt(6,p->singleKeypadEnable);
                pstmt->setInt(7,p->invalidkeypadPassword);
                pstmt->setInt(8,p->invalidDuressPassword);
                pstmt->setInt(9,p->userOperateType);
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
bool DB_DELETE_USER(const Device *device, const int userID,char *resp){
    if(deleteUser(device->LoginID,userID,resp)){
      std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);

            int result;
            string sqlQuery;
            string ID_Device_s=device->ID_DB_EQUIPEMENT;
            // /* user info 
            std::string userID_s= to_string(userID);
            // check if user exist 
            sqlQuery = "DELETE FROM `user_axpro` WHERE ID_Equipement =? AND userID =?" ;
    
            std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement(sqlQuery));
            pstmt->setString(1,ID_Device_s);
            pstmt->setString(2,userID_s);
            if(pstmt->executeUpdate()>0){
                con->close();
                return true;}
        } 
        catch (sql::SQLException &e) {
            cerr <<std::string("[") + timestamp() + std::string("]")<<LOGMSG<< "[ERR] SQL: " << e.what()<<endl;
            if (con) con->close();
        }
        return false;
    }
}
bool DB_ADD_USER(const Device *device, DEV_USER *user,char *resp){
    if(addUser(device->LoginID,user,resp)){

        return true;
    }
    return false;
}
bool DB_UPDATE_USER_PERM(const Device *device, DEV_USER_PERM *perm,char *resp){
    if(setUserPerm(device->LoginID,perm,resp)){
        std::unique_ptr<sql::Connection> con;
        try {
            sql::Driver * driver =get_driver_instance();
            con = std::unique_ptr<sql::Connection>(driver->connect(HOSTNAME, USER, PASSWD));
            con->setSchema(DB);

            int result;
            string sqlQuery;
            string ID_Device_s=device->ID_DB_EQUIPEMENT;
            // /* user info 
            std::string userID_s= to_string(perm->userID);
            string ID_DB_User="";
            ///* user permission info 
            std::string subSystem_s="";
            std::string local_subSystem_s="";
            if(perm->subSystem.size())
                vectorToString(perm->subSystem,&subSystem_s);
            if(perm->local_subSystem.size())
                vectorToString(perm->local_subSystem,&local_subSystem_s);
            // check if user exist 
            sqlQuery = "SELECT ID_DB FROM `user_axpro` WHERE ID_Equipement ='"+ID_Device_s+"' AND userID ="+userID_s ;
            bool test=false;
            std::unique_ptr<sql::Statement> stmt(con->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sqlQuery));
            while (res->next()) {
                test=true;
                ID_DB_User=res->getString(1);
                break;
            }
            
            if(test){
                
                sqlQuery="UPDATE `permission_axpro` SET logsView=?, parameterCfg=?, restartShutdown=?,\
                    upgrade=?,remoteArm=?, localArm=?, remoteDisarm=?,localDisarm=?, clearAlarm=?, zoneBypass=?,\
                    remoteAutomatisation=?, localAutomatisation=?, subSysMangement=?,\
                    subSystem=?,localSubSystemList=?  WHERE ID_user="+ID_DB_User;
                std::unique_ptr<sql::PreparedStatement> pstmt1(con->prepareStatement(sqlQuery));
                pstmt1->setInt(1,perm->logsView);
                pstmt1->setInt(2,perm->parameterCfg);
                pstmt1->setInt(3,perm->restartShutdown);
                pstmt1->setInt(4,perm->upgrade);
                pstmt1->setInt(5,perm->remoteArm);
                pstmt1->setInt(6,perm->localArm);
                pstmt1->setInt(7,perm->remoteDisarm);
                pstmt1->setInt(8,perm->localDisarm);
                pstmt1->setInt(9,perm->clearAlarm);
                pstmt1->setInt(10,perm->zoneBypass);
                pstmt1->setInt(11,perm->remoteAutomatisation);
                pstmt1->setInt(12,perm->localAutomatisation);
                pstmt1->setInt(13,perm->subSysManagement);
                pstmt1->setString(14,subSystem_s);
                pstmt1->setString(15,local_subSystem_s);
                pstmt1->executeUpdate();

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