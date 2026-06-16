/*
 * Copyright (c) 2021 Jinan Bosai Network Intelligent Technology Co., Ltd.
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



#include "iot_cloud.h"
#include "iot_boardled.h"
#include "iot_boardbutton.h"
#include "iot_wifi.h"
#include "iot_netcfg.h"
#include "iot_sntp.h"
#include "ohos_init.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <cmsis_os2.h>
#include <stdbool.h>
#include "kv_store.h"
#include "iot_schedule.h"
#include "network_config_service.h"
#include "iot_netcfg_nan.h"

#include "hi_reset.h"
#include "cloud_communicate.h"
#include "cloud_schedule.h"
#include "DOOR.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "6380901d379b9f242471bc97_DOOR166"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud


#define NFC_DEVICE_ID_LEN 50
#define NFC_DEVICE_PWD_LEN 50

typedef struct{
    char* nfc_dev_id[NFC_DEVICE_ID_LEN];
    char* nfc_dev_pwd[NFC_DEVICE_PWD_LEN];
    ScheduleCtrl_t schedule;
    osTimerId_t timeID;
}AppCtrl_t;


static bool keyStatus = false;
void keycallback(char* arg){
    keyStatus = true;
    return;
}


//新增开始
static int cmdDoorStatus;
// static int cmdBeepStatus;
// static int cmdLedWarnStatus;
// static int cmdLedSafeStatus;

int cmdDoorStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"DoorStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdDoorStatus = ON;
    }else{
        cmdDoorStatus = OFF;
    }
    return 0;
}

//新增结束


void IotMainTaskEntry(void* argument)
{

    BoardInit();
    osDelay(100);         

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);


    Cloud_Servic* service = cloud_createService("DoorDetection",NULL);  
    cloud_createAndAppendProprety(service,"DoorStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdDoorStatus);
    // cloud_createAndAppendProprety(service,"BeepStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdBeepStatus);
    // cloud_createAndAppendProprety(service,"LedWarnStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdLedWarnStatus);
    // cloud_createAndAppendProprety(service,"LedSafeStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdLedSafeStatus);
   

    CmdNode* cmdDoorStatusCtrl = cloud_createCmd("SetDoorStatus");
    CmdParam* paraDoorStatus = cloud_createAndAppendPara(cmdDoorStatusCtrl,"DoorStatus",Cloud_String,cmdDoorStatusCallback);
    printf("******&&*******%s,%s********\r\n",*cmdDoorStatusCtrl,*paraDoorStatus);


    printf("=================================================\r\n");
    printf("************* smart_DOOR_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {

        printf("start DoorReadData() is %d\r\n",DoorReadData());    //关门（有门禁）时DoorReadData()的值是1，开门（没有门禁了）是0
        
        if (DoorReadData() == 0) {
            cmdDoorStatus = ON;
            printf("cmdDoorStatusON is %d\r\n",cmdDoorStatus);
            // cmdBeepStatus = ON;
            // cmdLedWarnStatus = ON;
            // cmdLedSafeStatus = OFF;
            BeepStatusSet(cmdDoorStatus);
            LedWarnStatusSet(cmdDoorStatus);
            LedSafeStatusSet(OFF);
        } else {
            cmdDoorStatus = OFF;
            printf("cmdDoorStatusOFF is %d\r\n",cmdDoorStatus);
            BeepStatusSet(cmdDoorStatus);
            LedWarnStatusSet(cmdDoorStatus);
            LedSafeStatusSet(ON);
        }

        printf("end DoorReadData() is %d\r\n",DoorReadData());

        osDelay(100);
        cloud_uploadService(service);
        osDelay(100);

    }

}



static void EntryMain(void)
{
    osThreadAttr_t attr;
    RaiseLog(LOG_LEVEL_INFO, "DATA:%s Time:%s \r\n", __FUNCTION__, __DATE__, __TIME__);
    // Create the IoT Main task
    attr.attr_bits = 0U;
    attr.cb_mem = NULL;
    attr.cb_size = 0U;
    attr.stack_mem = NULL;
    attr.stack_size = CONFIG_TASK_MAIN_STACKSIZE;
    attr.priority = CONFIG_TASK_MAIN_PRIOR;
    attr.name = "IoTMain";
    (void) osThreadNew((osThreadFunc_t)IotMainTaskEntry, NULL, (const osThreadAttr_t *)&attr);

    return;
}
APP_FEATURE_INIT(EntryMain);



