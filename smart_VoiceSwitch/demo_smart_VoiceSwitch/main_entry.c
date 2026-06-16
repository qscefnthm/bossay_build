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
#include "voice_switch.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "6380910a379b9f242471bcb0_VoiceSwitch167"   // user need to change it according to the device id in cloud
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
static int cmdLedStatus;
// static int cmdKTStatus;
// static int cmdCZStatus;
// static int cmdKGStatus;
static int cmdTDStatus;


int cmdLedStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"LedStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdLedStatus = ON;
    }else{
        //cmdLedStatus = OFF;
        cmdLedStatus = OFF;
        // cmdKTStatus = OFF;
        // cmdCZStatus = OFF;
        // cmdKGStatus = OFF;
        // cmdTDStatus = OFF;
    }
    return 0;
}

// int cmdKTStatusCallback(FuncValue_t ret)
// {
//     RaiseLog(LOG_LEVEL_INFO,"KTStatus Cmd:%s",ret.value.valueString); 
//     if((strcmp(ret.value.valueString,"ON"))==0){
//         cmdKTStatus = ON;
//     }else{
//         cmdKTStatus = OFF;
//     }
//     return 0;
// }

// int cmdCZStatusCallback(FuncValue_t ret)
// {
//     RaiseLog(LOG_LEVEL_INFO,"CZStatus Cmd:%s",ret.value.valueString); 
//     if((strcmp(ret.value.valueString,"ON"))==0){
//         cmdCZStatus = ON;
//     }else{
//         cmdCZStatus = OFF;
//     }
//     return 0;
// }

// int cmdKGStatusCallback(FuncValue_t ret)
// {
//     RaiseLog(LOG_LEVEL_INFO,"KGStatus Cmd:%s",ret.value.valueString); 
//     if((strcmp(ret.value.valueString,"ON"))==0){
//         cmdKGStatus = ON;
//     }else{
//         cmdKGStatus = OFF;
//     }
//     return 0;
// }

int cmdTDStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"TDStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdTDStatus = ON;
    }else{
        cmdTDStatus = OFF;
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


    Cloud_Servic* service = cloud_createService("VoiceSwitch",NULL);  
    cloud_createAndAppendProprety(service,"LedStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdLedStatus);
    // cloud_createAndAppendProprety(service,"KTStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdKTStatus);
    // cloud_createAndAppendProprety(service,"CZStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdCZStatus);
    // cloud_createAndAppendProprety(service,"KGStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdKGStatus);  //IOT_PROFILE_KEY_DATATYPE_STRING
    cloud_createAndAppendProprety(service,"TDStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdTDStatus);
   

    // CmdNode* cmdLedStatusCtrl = cloud_createCmd("SetLedStatus");
    // CmdParam* paraLedStatus = cloud_createAndAppendPara(cmdLedStatusCtrl,"LedStatus",Cloud_String,cmdLedStatusCallback);
    // printf("******&&*******%s,%s********\r\n",*cmdLedStatusCtrl,*paraLedStatus);

    // CmdNode* cmdKTStatusCtrl = cloud_createCmd("SetKTStatus");
    // CmdParam* paraKTStatus = cloud_createAndAppendPara(cmdKTStatusCtrl,"KTStatus",Cloud_String,cmdKTStatusCallback);
    // printf("******&&*******%s,%s********\r\n",*cmdKTStatusCtrl,*paraKTStatus);

    // CmdNode* cmdCZStatusCtrl = cloud_createCmd("SetCZStatus");
    // CmdParam* paraCZStatus = cloud_createAndAppendPara(cmdCZStatusCtrl,"CZStatus",Cloud_String,cmdCZStatusCallback);
    // printf("******&&*******%s,%s********\r\n",*cmdCZStatusCtrl,*paraCZStatus);

    // CmdNode* cmdKGStatusCtrl = cloud_createCmd("SetKGStatus");
    // CmdParam* paraKGStatus = cloud_createAndAppendPara(cmdKGStatusCtrl,"KGStatus",Cloud_String,cmdKGStatusCallback);
    // printf("******&&*******%s,%s********\r\n",*cmdKGStatusCtrl,*paraKGStatus);

    CmdNode* cmdTDStatusCtrl = cloud_createCmd("SetTDStatus");
    CmdParam* paraTDStatus = cloud_createAndAppendPara(cmdTDStatusCtrl,"TDStatus",Cloud_String,cmdTDStatusCallback);
    printf("******&&*******%s,%s********\r\n",*cmdTDStatusCtrl,*paraTDStatus);


    printf("=================================================\r\n");
    printf("************* smart_VoiceSwitch_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {

        
        // VoiceSwitchSet(cmdTDStatus);    //先接收从云端下发的开灯指令
        // printf("***+++@@@ VoiceSwitchSet(cmdTDStatus)\r\n");


        //通过开发板本地设备端中的语音模块说出开灯指令
        // printf("start VoiceReadData() is %d\r\n",VoiceReadData());  //开机后，说出唤醒词你好小智或小智精灵VoiceReadData=1。开机之后从来没有唤醒过时VoiceReadData=0
        // printf("start VoiceReadTDData() is %d\r\n",VoiceReadTDData());  //说出命令词打开台灯时VoiceReadTDData=1，说关闭台灯时VoiceReadTDData=0
        if (VoiceReadData() == 1) { 
            printf("start VoiceReadData() is %d\r\n",VoiceReadData());  //开机后，说出唤醒词你好小智或小智精灵VoiceReadData=1。开机之后从来没有唤醒过时VoiceReadData=0
            printf("Wake up for the first time or wait to wake up again!\r\n");
            printf("start VoiceReadTDData() is %d\r\n",VoiceReadTDData());  //说出命令词打开台灯时VoiceReadTDData=1，说关闭台灯时VoiceReadTDData=0

            if (VoiceReadTDData() == 1) {
            cmdLedStatus = ON;
            cmdTDStatus = ON;
            LedStatusSet(cmdLedStatus);
            TDStatusSet(cmdTDStatus);
            printf("cmdLedStatusON is %d,cmdTDStatusON is %d\r\n",cmdLedStatus,cmdTDStatus);
            } else {
            cmdLedStatus = OFF;
            cmdTDStatus = OFF;
            LedStatusSet(cmdLedStatus);
            TDStatusSet(cmdTDStatus);
            printf("cmdLedStatusOFF is %d,cmdTDStatusOFF is %d\r\n",cmdLedStatus,cmdTDStatus);
            }

        } else {
            printf("Wait for the first wake-up!\r\n");

            cmdLedStatus = OFF;
            cmdTDStatus = OFF;
            LedStatusSet(cmdLedStatus);
            TDStatusSet(cmdTDStatus);
            printf("Wait for the first wake-up,cmdLedStatusOFF is %d,cmdTDStatusOFF is %d\r\n",cmdLedStatus,cmdTDStatus);
        }


        // if (VoiceReadTDData() == 1) {
        //     cmdLedStatus = ON;
        //     cmdTDStatus = ON;
        //     LedStatusSet(cmdLedStatus);
        //     TDStatusSet(cmdTDStatus);
        //     printf("cmdLedStatusON is %d,cmdTDStatusON is %d\r\n",cmdLedStatus,cmdTDStatus);
        // } else {
        //     cmdLedStatus = OFF;
        //     cmdTDStatus = OFF;
        //     LedStatusSet(cmdLedStatus);
        //     TDStatusSet(cmdTDStatus);
        //     printf("cmdLedStatusOFF is %d,cmdTDStatusOFF is %d\r\n",cmdLedStatus,cmdTDStatus);
        // }



        // printf("end cmdLedStatus is %d,cmdKTStatus is %d,cmdCZStatus is %d,cmdKGStatus is %d\r\n",cmdLedStatus,cmdKTStatus,cmdCZStatus,cmdKGStatus);
        // printf("end cmdLedStatus is %d,cmdKTStatus is %d,cmdCZStatus is %d,cmdTDStatus is %d\r\n",cmdLedStatus,cmdKTStatus,cmdCZStatus,cmdTDStatus);

        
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



