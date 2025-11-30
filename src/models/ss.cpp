/* //............................................//
            Storage Service (SS)
// ..............................................// */ 
//Information callback function
#include"../include/models/ss.h"
int SS_Message_Callback(LONG iHandle, NET_EHOME_SS_MSG_TYPE enumType
, void *pOutBuffer, DWORD dwOutLen, void *pInBuffer, DWORD dwInLen, void *pUser)
{
    if (enumType == NET_EHOME_SS_MSG_TOMCAT)
    {
        printf("Call back the Tomcat information\n");
        LPNET_EHOME_SS_TOMCAT_MSG pTomcatMsg = (LPNET_EHOME_SS_TOMCAT_MSG)pOutBuffer;
        char szPicUri[PIC_URI_LEN * 4] = { 0 };
        for (int i = 0; i < pTomcatMsg->dwPicNum; i++)
        {
        sprintf(szPicUri + i * PIC_URI_LEN, "%s"
        , pTomcatMsg->pPicURLs + (i * MAX_URL_LEN_SS));
        }
        char szUrlHead[PIC_URI_LEN] = { 0 };
        memcpy(szUrlHead, pTomcatMsg->szDevUri, 128);
        int picNum = pTomcatMsg->dwPicNum;
        char szMsg[5 * PIC_URI_LEN] = { 0 };
        sprintf(szMsg, "tomcat:uri[%s],picNum:[%d] ,picInfo:[%s]"
        , szUrlHead, picNum, szPicUri);
        printf(szMsg);
        FILE* pFile = fopen("/home/naiima/souad/crowApp/pictures/tomcatOutput.txt", "w+");
        if (pFile != nullptr)
        {
        for (int i = 0; i < pTomcatMsg->dwPicNum; i++)
        {
        fwrite(szPicUri + i * PIC_URI_LEN, 1, strlen(szPicUri + i * PIC_URI_LEN), pFile);
        fwrite("\n", 1, 1, pFile);
        }
        fclose(pFile);
        }
    }
    else if (enumType == NET_EHOME_SS_MSG_KMS_USER_PWD)
    {
        printf("Call back the KMS information\n");
        *(BOOL*)pInBuffer = 1;
    }
    else if (enumType == NET_EHOME_SS_MSG_CLOUD_AK)
    {
        printf("Call back the Cloud information\n");
        //strncpy((char*)pInBuffer, "5e998dbbafb44ca783099afcdead40fa7A3Vf7Fh", dwInLen);
    }
    return TRUE;
}
//Callback function for saving file
int SS_Storage_Callback(LONG iHandle, const char* pFileName, void *pFileBuf, DWORD dwFileLen, char *pFilePath,
void *pUser)
{
    if (pFileName == nullptr || pFileBuf == nullptr || dwFileLen == 0)
    {
    return FALSE;
    }
    //Check if the file saving path exists, if not, create a folder
    /*if (!PathIsDirectory(SS_STORAGE_PATH))
    {
    if (!CreateDirectory(SS_STORAGE_PATH, nullptr))
    {
    return FALSE;
    }
    }*/
    //Save file
    char strFilePath[MAX_PATH] = { 0 };
    sprintf(strFilePath, "%s/%s", SS_STORAGE_PATH, pFileName);
    FILE* pFile = fopen(strFilePath, "wb+");
    if (pFile == nullptr)
    {
    return FALSE;
    }
    uint dwWriteLen = fwrite(pFileBuf, 1, dwFileLen, pFile);
    fclose(pFile);
    if (dwWriteLen != dwFileLen)
    {
    return FALSE;
    }
    strncpy(pFilePath, strFilePath, 259);
    return TRUE;
}