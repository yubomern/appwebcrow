#ifndef SS_H
#define SS_H
#include"cms.h"
#define SS_STORAGE_PATH "/home/naiima/souad/crowApp/pictures" //File saving path
#define PIC_URI_LEN 128 //Length of file URL
int SS_Message_Callback(LONG iHandle, NET_EHOME_SS_MSG_TYPE enumType
, void *pOutBuffer, DWORD dwOutLen, void *pInBuffer, DWORD dwInLen, void *pUser);
int SS_Storage_Callback(LONG iHandle, const char* pFileName, void *pFileBuf, DWORD dwFileLen, char *pFilePath,
void *pUser);
#endif // SS_H
