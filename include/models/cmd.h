#ifndef CMD_H
#define CMD_H
#include "cms.h"
using namespace std;
typedef struct tag_DEV_CMD {
    int cmd_code;                       // Unique code for the command
    char *resp = "failed";              // Default response
    std::vector<std::string> arg;       // List of arguments required for the command
    std::string serial = "";            // Serial number of the relevant device
    std::string code = "code_admin";    // User code for authentication
    user_session *login;                // User session associated with the command
} DEV_CMD;

void client();
void process_client(int client_id);
void METHODE(DEV_CMD *cmd);
void PARTITION_METHODE(DEV_CMD *cmd);
void DEVICE_METHODE(DEV_CMD *cmd);
void ZONE_METHODE(DEV_CMD *cmd);
string CIDtoSIA(string cid);
#endif // !CMD_H