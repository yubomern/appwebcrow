#ifndef GUI_USER_ROUTE_H
#define GUI_USER_ROUTE_H
using namespace std;
#include "../models/cms.h"
typedef struct tag_USER_ACCOUNT
{

    string nom="";
    string prenom="";
    string login="";
    string pass="";
    string code="";
    int status=-1;
    int role=-1;
    struct tag_USER_ACCOUNT *next=nullptr;
}USER_ACCOUNT;
bool authified(USER_ACCOUNT *user);
bool authified1(USER_ACCOUNT *user);
int GET_ALL_GUI_USERS(const string code,USER_ACCOUNT *users);
int ADD_GUI_USER(const string code,USER_ACCOUNT *user);
int UPDATE_GUI_USER(const string code,USER_ACCOUNT *user);
bool DELETE_USERS(vector<string> users,const user_session *login);
#endif // !GUI_USER_H
