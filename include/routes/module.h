#ifndef MODULE_ROUTE_H
#define MODULE_ROUTE_H
using namespace std;
#include "../models/cms.h"
#include "../models/module.h"
/**Device Modules*/
//siren
int GET_SIREN_PARAM(const string serial,const user_session *login,DEV_SIREN *siren);
int GET_SIREN_STATUS(const string serial,const user_session *login,DEV_SIREN_STATUS *siren);
int UPDATE_SIREN_PARAM(const string serial,const user_session *login,DEV_SIREN *siren,char *resp);
int UPDATE_SIREN_TEST(const string serial,const user_session *login,const int id,char *resp);
int ADD_SIREN(const string serial,const user_session *login,DEV_SIREN *siren,char *resp);
int DELETE_SIREN(const string serial,const user_session *login,const int id,char *resp);
//IPC
int GET_IPC_PARAM(const string serial,const user_session *login,DEV_IPC *ipc);
int UPDATE_IPC_PARAM(const string serial,const user_session *login,DEV_IPC *ipc,char *resp);
int ADD_IPC(const string serial,const user_session *login,DEV_IPC *ipc,char *resp);
int GET_IPC_STREAM(const string serial,const user_session *login,DEV_IPC_STREAM *stream);
int UPDATE_IPC_STREAM(const string serial,const user_session *login,DEV_IPC_STREAM *stream,char *resp);
int DELETE_IPC(const string serial,const user_session *login,const int id,char *resp);
//card
int GET_CARD_PARAM(const string serial,const user_session *login,DEV_CARD *card);
int UPDATE_CARD_PARAM(const string serial,const user_session *login,DEV_CARD *card,char *resp);
int ADD_CARD(const string serial,const user_session *login,DEV_CARD *card,char *resp);
//keypad
int GET_KEYPAD_PARAM(const string serial,const user_session *login,DEV_KEYPAD *keypad);
int GET_KEYPAD_STATUS(const string serial,const user_session *login,DEV_KEYPAD_STATUS *keypad);
int UPDATE_KEYPAD_PARAM(const string serial,const user_session *login,DEV_KEYPAD *keypad,char *resp);
int ADD_KEYPAD(const string serial,const user_session *login,DEV_KEYPAD *keypad,char *resp);
//keyfob
int GET_KEYFOB_PARAM(const string serial,const user_session *login,DEV_KEYFOB *keyfob);
int UPDATE_KEYFOB_PARAM(const string serial,const user_session *login,DEV_KEYFOB *keyfob,char *resp);
//int ADD_CARD(const string serial,const user_session *login,DEV_CARD *card,char *resp);
#endif // !MODULE_H
