#ifndef CMD_H
#define CMD_H
#include "cms.h"
#include  "../crow.h"
#if defined(_WIN32)
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <Windows.h>
#pragma comment(lib, "Ws2_32.lib")
using sock_t = SOCKET;
#else
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
using sock_t = int;
#endif
using namespace std;
using sock_t = int;
typedef struct tag_DEV_CMD {
    int cmd_code;                       // Unique code for the command
    char *resp = "failed";              // Default response
    std::vector<std::string> arg;       // List of arguments required for the command
    std::string serial = "";            // Serial number of the relevant device
    std::string code = "code_admin";    // User code for authentication
    user_session *login;                // User session associated with the command
} DEV_CMD;
extern   DEV_CMD *dev_cmd  ; 
extern int sql_flag ;
// Global shared containers
extern std::mutex msg_mutex;
extern std::mutex clients_mutex;
extern  std::deque<std::string> messages;
extern std::vector<sock_t> clients;
extern  std::atomic<int> code_id_cmd ;
constexpr int MAX_CLIENTS = 32;

typedef struct Config {
      std::string broker = "163.172.99.182";
  int broker_port = 1886;
  std::string client_id = "eqmx_default";
  int web_port = 18089;
  std::string sender_user = "salt_apkmobile";
  std::string sender_pass = "aP5kMob$$ile";
  std::string receiver_user = "sdkf1";
  std::string receiver_pass = "SdkF1sdkf1";
}cfg;
class AppEqmxExcuteCmd  {


    private  :
    static std::mutex _clmtx ;
    static std::mutex cl_mutex;
    
    public :
    AppEqmxExcuteCmd(const AppEqmxExcuteCmd  &) =delete ;
    AppEqmxExcuteCmd & operator  = (const AppEqmxExcuteCmd& ) =delete ;
    static AppEqmxExcuteCmd & instance () {
        std::lock_guard <std::mutex> lk (_clmtx);
        static AppEqmxExcuteCmd cmd_ ; 
        return cmd_;
    }
   
    bool  lanceCommnade(int code_ );

};
std::mutex AppEqmxExcuteCmd::_clmtx ;
std::mutex AppEqmxExcuteCmd::cl_mutex;
void close_socket(sock_t s);
void load_config(const std::string& path);
void socket_server_thread();
void socket_send_to_all(const std::string& msg);
void clienteqmx();
bool check_sender_auth(const crow::json::rvalue& fields) ;
void process_clienteqmx(int client_id);
void METHODEeqmx(DEV_CMD *cmd);
void PARTITION_METHODEeqmx(DEV_CMD *cmd);
void DEVICE_METHODEeqmx(DEV_CMD *cmd);
void ZONE_METHODEeqmx(DEV_CMD *cmd);
string CIDtoSIAeqmx(string cid);
#endif // !CMD_H