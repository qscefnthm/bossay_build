/*
 * @Author: bearpi_gdtr
 * @Date: 2022-03-18 17:32:25
 * @LastEditTime: 2022-03-26 10:43:49
 * @LastEditors: Please set LastEditors
 * @Description: 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 * @FilePath: \v3_0_2\vendor\bossay\smart_door\demo_smartdoor\cloud_command\src\cloud_commuinate.c
 */
#include "cloud_communicate.h"
#include "network_config_service.h"
#include "iot_wifi.h"
#include "kv_store.h"
#include <stdio.h>
#include <string.h>


static CmdNode cmdNodeFirst = {
    .nxt = NULL,
    .params = NULL,
    .name = NULL,
    //.value.valueU64 = 0,
};

/**
 * @description: get wifi inforamtion from kvstore
 * @param {WIFI_ssid_pwd*} wifi
 * @return {*}
 */
int getStoredWifiInfo(WIFI_ssid_pwd* wifi)
{
    int ret = -1;
    ret = UtilsGetValue(KV_STORE_SSID_ID,wifi->ssid,WIFI_SSID_MAX_LEN_);
    if(ret != 0){
        RaiseLog(LOG_LEVEL_DEBUG,"Can't get the wifi ssid from kV store");
        return ret;
    }
    ret = UtilsGetValue(KV_STORE_PWD_ID,wifi->pwd,WIFI_PWD_MAX_LEN_);
    if(ret != 0){
        RaiseLog(LOG_LEVEL_DEBUG,"Can't get the wifi pwd from kV store");
        return ret;
    }
    RaiseLog(LOG_LEVEL_INFO, "get wifi success! \n");
    RaiseLog(LOG_LEVEL_INFO,"Wifi ssid: %s",wifi->ssid);
    RaiseLog(LOG_LEVEL_INFO,"Wifi pwd: %s",wifi->pwd);
    return ret;
}

/**
 * @description: store the wifi
 * @param {WIFI_ssid_pwd*} wifi
 * @return {*}
 */
int setStoredWifiInfo(WIFI_ssid_pwd* wifi)
{
    int ret = -1;
    ret = UtilsSetValue(KV_STORE_SSID_ID,wifi->ssid);
    if(ret != 0){
        RaiseLog(LOG_LEVEL_DEBUG,"Can't store the wifi ssid to the kV store");
        return ret;
    }
    ret = UtilsSetValue(KV_STORE_PWD_ID,wifi->pwd);
    if(ret != 0){
        RaiseLog(LOG_LEVEL_DEBUG,"Can't store the wifi pwd to the kV store");
        return ret;
    }
    RaiseLog(LOG_LEVEL_INFO, "Store wifi success! \n");
    return ret;
}

/**
 * @description: initialize the cloud
 * @param {*}
 * @return {*}
 */
int cloud_CloudInit(const char *deviceID, const char *devicePwd, \
    const char *serverIP, const char *serverPort)
{
    if (CLOUD_Init() != 0) {
        RaiseLog(LOG_LEVEL_DEBUG,"Cloud init failed");
        return -1;
    }
    if (CLOUD_Connect(deviceID, devicePwd,\
            serverIP, serverPort) != 0) {
        RaiseLog(LOG_LEVEL_DEBUG,"Cloud connect failed");
        return -1;
    }
    return 0;
}




/**
 * @description: NAN connect the wifi
 * @param {WIFI_ssid_pwd} *wifi
 * @return {*}
 */
int NanWifiConnect(bool restartNan)
{
    WIFI_ssid_pwd wifi;
    printf("--------------- NAN --------------------%d\n",sizeof(wifi.ssid));
    if(restartNan){
        goto CLOUD_START_NAN;
    }
    if(getStoredWifiInfo(&wifi) == 0){
        goto CLOUD_CONNECT_WIFI;
    }
    //goto CLOUD_CONNECT_WIFI;   //新增语句
CLOUD_START_NAN:

    RaiseLog(LOG_LEVEL_INFO,"Try to get the wifi info by NAN network....");
    int ret;
    ret = BOARD_NAN_NetCfgStartConfig(NAN_WIFI_AP_SSID,wifi.ssid,sizeof(wifi.ssid),\
                                        wifi.pwd,sizeof(wifi.pwd));
    if(ret != 0){
        RaiseLog(LOG_LEVEL_INFO,"NAN network get wifi info failed");
        return ret;
    }
    RaiseLog(LOG_LEVEL_INFO,"NAN network get wifi info success");
    RaiseLog(LOG_LEVEL_INFO,"Wifi ssid: %s",wifi.ssid);
    RaiseLog(LOG_LEVEL_INFO,"Wifi pwd: %s",wifi.pwd);

CLOUD_CONNECT_WIFI:

    BOARD_InitWifi();
    ret = BOARD_ConnectWifi(wifi.ssid, wifi.pwd);
    //ret = BOARD_ConnectWifi("Bossay", "Bossay@123");   //新增语句
    if (ret != 0) {
        RaiseLog(LOG_LEVEL_ERR, "Connect to wifi failed! \n");
        NotifyNetCfgResult(NETCFG_DEV_INFO_INVALID);
        return ret;
    }
    NotifyNetCfgResult(NETCFG_OK);
    StopNetCfg();
    ret = setStoredWifiInfo(&wifi);
    if(ret != 0){
        RaiseLog(LOG_LEVEL_ERR,"Wifi info store failed!");
    }
    return ret;
}



/**
 * @description: cloud_createService: create one service
 * @param {char*} name: serviceID's name.
 * @param {char *} event: The event time of service,which cloud be the NULL
 * @return {*}
 */
Cloud_Servic* cloud_createService(const char* name,const char * event)
{
    Cloud_Servic* service = malloc(sizeof(Cloud_Servic));
    if(service == NULL){
        RaiseLog(LOG_LEVEL_DEBUG,"malloc Cloud_Proprety failed!");
        return;
    }
    service->serviceID = name;
    service->propertyLst = NULL;
    service->nxt = NULL;
    service->eventTime = NULL;
    return service;
}

/**
 * @description: cloud_appendProprety : append one proprety to service
 * @param {Cloud_Servic} *service : .....
 * @param {char} *name : proprety's name
 * @param {Cloud_DataType} type: proprety's type.
 * @param {void*} value: proprety's value
 * @return {*}
 */
int cloud_createAndAppendProprety(Cloud_Servic *service,const char *name,Cloud_DataType type,void* value)
{   
    Cloud_Proprety* tempPrp;
    Cloud_Servic* tempService;
    Cloud_Proprety* prpty = malloc(sizeof(Cloud_Proprety));
    if(prpty == NULL){
        RaiseLog(LOG_LEVEL_DEBUG,"malloc Cloud_Proprety failed!");
        return -1;
    }
    prpty->nxt = NULL;
    prpty->type = type;
    prpty->value = value;
    prpty->key = name;
    tempPrp = service->propertyLst;
    if(tempPrp == NULL){
        service->propertyLst = prpty;
    }else{
        while(tempPrp->nxt != NULL){
            tempPrp = tempPrp->nxt;
        }
        tempPrp->nxt = prpty;
    }
    return 0;
}

/**
 * @description: cloud_appendPropretyAndUpload :
 *               upload the service to the cloud,
 * @param {Cloud_Servic} *service : .....
 * @param {char} *name : proprety's name
 * @param {Cloud_DataType} type: proprety's type.
 * @param {void*} value: proprety's value
 * @return {*}
 */
int cloud_uploadService(Cloud_Servic *service)
{
    cJSON* jsonString;
    int ret;
    jsonString = IoTProfilePackage(service);
    if (NULL != jsonString) {
        RaiseLog(LOG_LEVEL_INFO, "jsonString:%s", jsonString);
        ret = CLOUD_ReportMsg(jsonString);
        free(jsonString);
        return ret;
    }
    return -1;
}


/**
 * @description: delete the Service
 * @param {Cloud_Servic} *service
 * @return {*}
 */
void cloud_deleteService(Cloud_Servic *service)
{
    Cloud_Proprety* tempPrp;
    Cloud_Servic* tempService;
        // free the service and it's propreties.
    tempService = service;
    while(tempService != NULL){
        tempPrp = tempService->propertyLst;
        while(tempPrp != NULL){
            Cloud_Proprety* prp = tempPrp;
            tempPrp = tempPrp->nxt;
            free(prp);
        }
        Cloud_Servic* svc;
        tempService = tempService->nxt;
        free(svc);
    }
}

/**
 * @description: 
 * @param {Cloud_Servic} *service
 * @param {char*} name
 * @param {char *} event
 * @return {*}
 */
void cloud_initService(Cloud_Servic *service,const char* name,const char * event)
{
    service->serviceID = name;
    service->propertyLst = NULL;
    service->nxt = NULL;
    service->eventTime = NULL;
    return service;
}

/**
 * @description: 
 * @param {Cloud_Servic} *service
 * @param {Cloud_Proprety} *prpty
 * @param {char} *name
 * @param {Cloud_DataType} type
 * @param {void*} value
 * @return {*}
 */
void cloud_initAndAppendProprety(Cloud_Servic *service,Cloud_Proprety *prpty,const char *name,Cloud_DataType type,void* value)
{
    Cloud_Proprety* tempPrp;
    Cloud_Servic* tempService;
    prpty->nxt = NULL;
    prpty->type = type;
    prpty->value = value;
    prpty->key = name;
    tempPrp = service->propertyLst;
    if(tempPrp == NULL){
        service->propertyLst = prpty;
    }else{
        while(tempPrp->nxt != NULL){
            tempPrp = tempPrp->nxt;
        }
        tempPrp->nxt = prpty;
    }
}

/**
 * @description: create Para for cmd
 * @param {CmdNode*} cmd
 * @param {ValueType} type
 * @param {cmdFuncCallback} func
 * @return {CmdParam*}
 */
CmdParam* cloud_createAndAppendPara(CmdNode* cmd,const char* name,ValueType type,cmdFuncCallback func)
{
    CmdParam* para = malloc(sizeof(CmdParam));

    //printf("CmdParam* para fanhui 111501:%s\r\n",*para);

    if(para == NULL){
        RaiseLog(LOG_LEVEL_DEBUG,"Malloc CmdParam failed!");
        return para;
    }
    strcpy(para->name,name);
    para->nxt = NULL;
    para->func = func;
    para->type = type;

    if(cmd->params == NULL){
        cmd->params = para;
        return para;
    }

    //printf("cmd->params fanhui 111502:%s\r\n",cmd->params);
    CmdParam* pTemp = cmd->params;
    
    while (pTemp->nxt != NULL){
        pTemp = pTemp->nxt;
    }
    
    //printf("para fanhui 111503:%s\r\n",para);
    pTemp->nxt = para;  

    return para;
}

/**
 * @description: create cmd add to the cmd list cmdNodeFirst which static defined in this file
 * @param {char*} name
 * @return {*}
 */
CmdNode* cloud_createCmd(char* name)
{
    CmdNode* cmd = malloc(sizeof(CmdNode));

    //printf("CmdNode* cmd fanhui 111511:%s\r\n",*cmd);

    if(cmd == NULL){
        RaiseLog(LOG_LEVEL_ERR,"Malloc CmdBode failed!");
        return -1;
    }
    strcpy(cmd->name,name);
    cmd->nxt = NULL;
    cmd->params = NULL;

    CmdNode* pTemp = &cmdNodeFirst;
    //printf("CmdNode* pTemp fanhui 111512:%s\r\n",*pTemp);
    while (pTemp->nxt != NULL){
        pTemp = pTemp->nxt;
    }
    //printf("cmd fanhui 111513:%s\r\n",cmd);
    pTemp->nxt = cmd;
    
    return cmd;
}

/**
 * @description: free all the cmd and their paras except cmdNodeFirst
 * @param {*}
 * @return {*}
 */
void cloud_deleteCmd()
{
    CmdNode* pCmd = cmdNodeFirst.nxt;
    CmdParam* pPara;
    while (pCmd != NULL)
    {
        pPara = pCmd->params;
        while (pPara != NULL){
           CmdParam* tempP = pPara;
           pPara = pPara->nxt;
           free(tempP);
        }
        CmdNode* tempC = pCmd;
        pCmd = pCmd->nxt;
        free(tempC);
    }
}


/**
 * @description: init one cmd
 * @param {CmdNode*} cmd
 * @param {char*} name
 * @return {*}
 */
void cloud_initCmd(CmdNode* cmd,char* name)
{
    strcpy(cmd->name,name);
    cmd->nxt = NULL;
    cmd->params = NULL;

    CmdNode* pTemp = &cmdNodeFirst;
    while (pTemp->nxt != NULL){
        pTemp = pTemp->nxt;
    }
    pTemp->nxt = cmd;
}


/**
 * @description: init one cmdparam and append it to the end of cmd
 * @param {CmdNode*} cmd
 * @param {CmdParam*} para
 * @param {char*} name
 * @param {ValueType} type
 * @param {cmdFuncCallback} func
 * @return {*}
 */
void cloud_initAndAppendPara(CmdNode* cmd,CmdParam* para,const char* name,ValueType type,cmdFuncCallback func)
{
    strcpy(para->name,name);
    para->nxt = NULL;
    para->func = func;
    para->type = type;
    if(cmd->params == NULL){
        cmd->params = para;
        return 0;
    }

    CmdParam* pTemp = cmd->params;
    while (pTemp->nxt != NULL){
        pTemp = pTemp->nxt;
    }
    pTemp->nxt = para;
    return 0;
}

/**
 * @description: cloud_isCommandName: Determine if Parameters has the json object named objName
 * @param {cJSON*} root
 * @param {char*} objName
 * @param {cJSON*} retObj
 * @return {*}
 */
bool cloud_isCommandName(cJSON* root,char* name)
{
    cJSON* obj = cJSON_GetObjectItem(root,CLOUD_COMMAND_NAME);

    //printf("cJSON_GetObjectItem fanhui 3:%s\r\n",*obj);

    if(obj==NULL){
        RaiseLog(LOG_LEVEL_DEBUG,"root json don't has json object named 'command_name'.");
        return false;
    }
    //if(0 == (strcmp(cJSON_GetStringValue(obj),name))){
    if(0 == strcmp(cJSON_GetStringValue(obj),name)){
        // printf("!!!@@@###$$$%%%^^^1&&&***\r\n");
        // RaiseLog(LOG_LEVEL_INFO,"cJSON_GetStringValue(obj):%s",cJSON_GetStringValue(obj));
        // printf("!!!@@@###$$$%%%^^^2&&&***\r\n");
        return true;
        
    }
    return false;
}


/**
 * @description: check the cmd list and execute the callback functions of paras
 * @param {*}
 * @return {*}
 */
int cloud_checkCmdListAndExec(cJSON* root)
{
    
    CmdNode* cmd = cmdNodeFirst.nxt;

    while (cmd != NULL)
    {
        CmdParam* para = cmd->params;

        //printf("$$$$$$$$$ cmd->params fanhui:%s\r\n",*para);

        if(cloud_isCommandName(root,cmd->name))
        //printf("cloud_isCommandName fanhui:%s\r\n",cmd->name);
        {
            while (para != NULL)
            {
                cJSON* paraObj = NULL;
                CmdValue value;

                cJSON* objParas = cJSON_GetObjectItem(root,CLOUD_PARA_NAME);

                //printf("cJSON_GetObjectItem fanhui 1:%s\r\n",*objParas);

                if(objParas==NULL){
                    RaiseLog(LOG_LEVEL_DEBUG,"Root json don't has json object named 'paras'.");
                    return -1;
                }
                paraObj = cJSON_GetObjectItem(objParas,para->name);
                //printf("cJSON_GetObjectItem fanhui 2:%s\r\n",paraObj);
                if(paraObj==NULL){
                    RaiseLog(LOG_LEVEL_DEBUG,"paras don't has json object named %s",para->name);
                    para = para->nxt;
                    continue;
                }
                // if the paras object has parameter named para->name
                FuncValue_t fValue;
                
                switch(para->type)
                {
                    case Cloud_Int:
                        value.valueInt = cJSON_GetNumberValue(paraObj);
                        fValue.type = Cloud_Int;
                        fValue.value = value;
                        para->func(fValue);
                        //printf("Cloud_Int:%s\r\n",value.valueInt);
                        break;
                    case Cloud_Double:
                        value.valueDouble = cJSON_GetNumberValue(paraObj);
                        fValue.type = Cloud_Double;
                        fValue.value = value;
                        para->func(fValue);
                        //printf("Cloud_Double:%s\r\n",value.valueDouble);
                        break;
                    case Cloud_String:
                        strcpy(value.valueString,cJSON_GetStringValue(paraObj));
                        fValue.type = Cloud_String;
                        fValue.value = value;
                        para->func(fValue);
                        //printf("Cloud_String:%s\r\n",value.valueString);
                        break;
                    default: 
                        break;
                }
                para = para->nxt;
            }
            return 0;
        }
        cmd = cmd->nxt;
        RaiseLog(LOG_LEVEL_DEBUG,"cmd is:%s",cmd);
    }
    return -1;
}


/**
 * @description: The cloud call back function
 * @param {char} *jsonString
 * @return {*}
 */
int CLOUD_CommandCallBack(const char *jsonString)
{
    cJSON* root = NULL;
    cJSON* obj = NULL;
    int ret = -1;
    if(jsonString == NULL){
        RaiseLog(LOG_LEVEL_DEBUG,"Received none data from cloud!");
        return ret;
    }
    root = cJSON_Parse(jsonString);

    //printf("@@@@@@@@@@@@@@root@@@@@@@@@@@@@@:%s\r\n",root);

    if(root == NULL){
        RaiseLog(LOG_LEVEL_DEBUG,"No data parsed from json string!");
        return ret;
    }
    ret = cloud_checkCmdListAndExec(root);

    //printf("%%%%%%%%%%%%%%%%%%ret%%%%%%%%%%%%%%%%%%:%s\r\n",ret);
    
    free(root);
    return ret;
}


