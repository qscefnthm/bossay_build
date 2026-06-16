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
#include "play.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "63809251379b9f242471bccb_PLAY166"   // user need to change it according to the device id in cloud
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
//static int cmdAudioStatus;

// int cmdAudioStatusCallback(FuncValue_t ret)
// {
//     RaiseLog(LOG_LEVEL_INFO,"AudioStatus Cmd:%s",ret.value.valueString); 
//     if((strcmp(ret.value.valueString,"ON"))==0){
//         cmdAudioStatus = ON;
//     }else{
//         cmdAudioStatus = OFF;
//     }
//     return 0;
// }

static char* MusicStatus;
static char* playercmd;
static char copy[50];   
int cmdAudioStatusCallback(FuncValue_t ret)
{
    //char copy[50];   //有错误，如果定义在此处那么IotMainTaskEntry函数不能打印输出正确的playercmd
    
    // playercmd = "NEXTSong-587";
    // RaiseLog(LOG_LEVEL_INFO,"@@@@####$$$ playercmdNULL is :%s",playercmd);


    playercmd = NULL;    //初始化
    RaiseLog(LOG_LEVEL_INFO,"@@@@####$$$ playercmdNULL is :%s",playercmd);
    RaiseLog(LOG_LEVEL_INFO,"start playercmd is :%s",ret.value.valueString);


    playercmd=strcpy(copy,ret.value.valueString);

    //playercmd=strcpy(playercmd,ret.value.valueString);
    //strcpy(playercmd,ret.value.valueString);

    RaiseLog(LOG_LEVEL_INFO,"end playercmd is :%s",playercmd);
    return 0;

}

//新增结束


void IotMainTaskEntry(void* argument)
{
    //char* MusicStatus;

    BoardInit();
    osDelay(100);         

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);


    Cloud_Servic* service = cloud_createService("PlayerControl",NULL);  
    cloud_createAndAppendProprety(service,"AudioStatus",IOT_PROFILE_KEY_DATATYPE_STRING,(void*)&playercmd);
    // cloud_createAndAppendProprety(service,"PLAYStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdPLAYStatus);
    // cloud_createAndAppendProprety(service,"PAUSEStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdPAUSEStatus);
    // cloud_createAndAppendProprety(service,"LASTSongStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdLASTSongStatus);
    // cloud_createAndAppendProprety(service,"NEXTSongStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdNEXTSongStatus);
    // cloud_createAndAppendProprety(service,"Volume_UPStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdVolume_UPStatus);
    // cloud_createAndAppendProprety(service,"Volume_DOWNStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdVolume_DOWNStatus);
   
    CmdNode* cmdAudioStatusCtrl = cloud_createCmd("SetAudioStatus");
    CmdParam* paraAudioStatus = cloud_createAndAppendPara(cmdAudioStatusCtrl,"AudioStatus",Cloud_String,cmdAudioStatusCallback);
    printf("******&&*******%s,%s********\r\n",*cmdAudioStatusCtrl,*paraAudioStatus);

    printf("=================================================\r\n");
    printf("************* smart_PLAY_example ***********\r\n");
    printf("=================================================\r\n");

    // RaiseLog(LOG_LEVEL_INFO,"IotMainTaskEntry playercmd is :%s",playercmd);
    // MusicStatus = playercmd;
    for(;;)
    {
        
        RaiseLog(LOG_LEVEL_INFO,"IotMainTaskEntry playercmd is :%s",playercmd);
        MusicStatus = playercmd;

        //MusicStatus = "PLAY";
        printf("start playercmd is %s\r\n",playercmd);
        //RaiseLog(LOG_LEVEL_INFO,"IotMainTaskEntry playercmd is :%s",playercmd);

        PLAYControl(playercmd);
        osDelay(5000);   //01.mp3时长00:36，02.mp3时长00:32，03.mp3时长00:26，04.mp3时长00:20，05.mp3时长03:52
        printf("end playercmd is %s\r\n",playercmd);
  
        osDelay(300);
        cloud_uploadService(service);
        osDelay(300);

    }

    // playercmd = NULL;    //音乐状态初始化，命令下发一次就只能执行一次、下发的命令不能重复执行
    // RaiseLog(LOG_LEVEL_INFO,"IotMainTaskEntry end playercmdNULL is :%s",playercmd);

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



