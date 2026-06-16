/*
 * Copyright (c) 2021 Jinan Bosai Network Technology Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */


/*
    Standard information upload:
    format:
    serviceID
        |-- proprety_01
        |    |-- status
        |-- proprety_02
             |-- status

        status:
        typedef enum {
            IOT_PROFILE_KEY_DATATYPE_INT = 0,
            IOT_PROFILE_KEY_DATATYPE_LONG,
            IOT_PROFILE_KEY_DATATYPE_FLOAT,
            IOT_PROFILE_KEY_DATATYPE_DOUBLE,
            IOT_PROFILE_KEY_DATATYPE_STRING,
            IOT_PROFILE_KEY_DATATYPE_LAST,
        }IotProfileDataType;

    so we just construct a struct named InforUplod:
    struct InforService
    {
        serviceIDName;
        nextProtrety;
    };
    struct InforProprety
    {
        propretyType;
        propretyName;
        value;
        nextProtrety;
    };

    IotProfileService service = createService("serviceID");
    createProprety(&service,"propretyName",propretyType);
    deleteProprety(&service,"propretyName",propretyType);
    uploadService(&service);
*/

#ifndef __CLOUD_COMMUNICATE_H__
#define __CLOUD_COMMUNICATE_H__

#include "iot_cloud.h"
#include <cmsis_os2.h>
#include <stdbool.h>
#include "cJSON.h"

#define CLOUD_MALLOC_ENABEL true

#define CLOUD_COMMAND_NAME "command_name"
#define CLOUD_PARA_NAME "paras"
#define WIFI_SSID_MAX_LEN_ 256
#define WIFI_PWD_MAX_LEN_ 256
#define KV_STORE_SSID_ID "ssid"
#define KV_STORE_PWD_ID "pwd"
#define NAN_WIFI_AP_SSID "bossay"

#define MAX_STRING_VALUE_LEN 30
#define MAX_CMD_NAME_LEN 30
#define MAX_CMD_PARA_NAME_LEN 30


typedef union 
{
    /* data */
    int valueInt;
    double valueDouble;
    char valueString[MAX_STRING_VALUE_LEN];
}CmdValue;

typedef enum
{
    Cloud_Int,
    Cloud_Double,
    Cloud_String,
}ValueType;

typedef struct{
    CmdValue value;
    ValueType type;
}FuncValue_t;

typedef int (*cmdFuncCallback)(FuncValue_t value);

typedef struct 
{
    /* data */
    char name[MAX_CMD_PARA_NAME_LEN];
    ValueType type;
    cmdFuncCallback func;
    struct CmdParam *nxt;
}CmdParam;


typedef struct {
//    CmdValue value;
    char name[MAX_CMD_NAME_LEN];
    CmdParam* params;
    struct cmdNode *nxt;
}CmdNode;


typedef struct{
    char ssid[WIFI_SSID_MAX_LEN_];
    char pwd[WIFI_PWD_MAX_LEN_];
}WIFI_ssid_pwd;



//int getStoredWifiInfo(WIFI_ssid_pwd* wifi);
//int setStoredWifiInfo(WIFI_ssid_pwd* wifi);
int NanWifiConnect(bool restartNan);
int cloud_CloudInit(const char *deviceID, const char *devicePwd, \
    const char *serverIP, const char *serverPort);

// this .h file has the 'namespace' cloud, all the variables has the prefix cloud or CLOD
/*---------------------- The lower is uploadind message to the cloud ------------------------*/
typedef IotProfileService   Cloud_Servic;
typedef IotProfileKV        Cloud_Proprety;
typedef IotProfileDataType  Cloud_DataType;



#if CLOUD_MALLOC_ENABEL == true

Cloud_Servic* cloud_createService(const char* name,const char * event);
int cloud_createAndAppendProprety(Cloud_Servic *service,const char *name,Cloud_DataType type,void* value);
void cloud_deleteService(Cloud_Servic *service);

CmdNode* cloud_createCmd(char* name);
CmdParam* cloud_createAndAppendPara(CmdNode* cmd,const char* name,ValueType type,cmdFuncCallback func);
void cloud_deleteCmd();
#endif

#if CLOUD_MALLOC_ENABEL == false

void cloud_initService(Cloud_Servic *service,const char* name,const char * event);
void cloud_initAndAppendProprety(Cloud_Servic *service,Cloud_Proprety *proprety,const char *name,Cloud_DataType type,void* value);

void cloud_initCmd(CmdNode* nextNode,char* name);
void cloud_initAndAppendPara(CmdNode* cmd,CmdParam* para,const char* name,ValueType type,cmdFuncCallback func);

#endif

int cloud_uploadService(Cloud_Servic *service);

/*----------------------- The lower is download message from cloud -------------------------*/
bool cloud_isCommandName(cJSON* root,char* name);
int setStoredWifiInfo(WIFI_ssid_pwd* wifi);
int getStoredWifiInfo(WIFI_ssid_pwd* wifi);



#define cloud_Connect CLOUD_Connect

#endif
