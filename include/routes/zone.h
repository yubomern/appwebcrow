#ifndef ZONE_ROUTE_H
#define ZONE_ROUTE_H
using namespace std;
#include "../models/cms.h"
#include "../models/zone.h"
/***Zones****/
int GET_ZONES_PARAM(const string serial,const user_session *login,DEV_ZONE *zone);
int GET_ZONES_STATUS(const string serial,const user_session *login,DEV_ZONE_STATUS *status);
int GET_ZONE_PARAM(const string serial,const user_session *login,DEV_ZONE *zone);
int GET_ZONE_STATUS(const string serial,const user_session *login,DEV_ZONE_STATUS *status);
int UPDATE_ZONE_PARAM(const string serial,const user_session *login,DEV_ZONE *zone,char *resp);
int GET_DETECTOR_PARAM(const string serial,const user_session *login,DEV_DETECTOR *det);
int UPDATE_DETECTOR_PARAM(const string serial,const user_session *login,DEV_DETECTOR *det,char *resp);
int ADD_ZONE(const string serial,const user_session *login,DEV_ZONE *zone,char *resp);
int ZONE_BYPASS(const string serial,const user_session *login,const int zoneID,const int cmd,char *resp);
#endif // !ZONE_H
