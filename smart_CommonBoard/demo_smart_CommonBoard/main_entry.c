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
#include "common.h"
#include "OLED_I2C.h"


#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "63809234379b9f242471bcc8_CommonBoard166"   // user need to change it according to the device id in cloud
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
// static int cmdPLAYStatus;
// int cmdPLAYStatusCallback(FuncValue_t ret)
// {
//     RaiseLog(LOG_LEVEL_INFO,"PLAYStatus Cmd:%s",ret.value.valueString); 
//     if((strcmp(ret.value.valueString,"ON"))==0){
//         cmdPLAYStatus = ON;
//     }else{
//         cmdPLAYStatus = OFF;
//     }
//     return 0;
// }
//新增结束


void IotMainTaskEntry(void* argument)
{
    unsigned char* dataSend = "Hellow world";
    // unsigned char dataRece[] = {"dstf257#@kuy%$#@87drewyg"};  //新增语句，注释掉下面的memset语句才能正确打印输出
    // //unsigned char dataRece[5] = {'a','d','e','w','p'};  //新增语句

    unsigned char dataRece[50];  //原有语句
    memset(dataRece, 0, sizeof(dataRece));  //原有语句

    BoardInit();
    osDelay(100);         

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);

    Cloud_Servic* service = cloud_createService("CommonBoard",NULL); 
    cloud_createAndAppendProprety(service,"SendData",IOT_PROFILE_KEY_DATATYPE_STRING,(void*)dataSend); 
    cloud_createAndAppendProprety(service,"ReceiveData",IOT_PROFILE_KEY_DATATYPE_STRING,(void*)&dataRece);
    // // cloud_createAndAppendProprety(service,"PAUSEStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdPAUSEStatus);
    // // cloud_createAndAppendProprety(service,"LASTSongStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdLASTSongStatus); 

    // CmdNode* cmdPLAYStatusCtrl = cloud_createCmd("SetPLAYStatus");
    // CmdParam* paraPLAYStatus = cloud_createAndAppendPara(cmdPLAYStatusCtrl,"PLAYStatus",Cloud_String,cmdPLAYStatusCallback);
    // printf("******&&*******%s,%s********\r\n",*cmdPLAYStatusCtrl,*paraPLAYStatus);

    printf("=================================================\r\n");
    printf("************* smart_CommonBoard_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {

        printf("start ***$$$###$$$$$\r\n");

        IoTUartWrite(1, dataSend, strlen(dataSend));
        printf("send Data:%s\r\n", dataSend);
        osDelay(1);

        //printf("received Data:%s\r\n", dataRece);  //新增语句 
        IoTUartRead(1, dataRece, sizeof(dataRece));  //原有语句
        printf("received Data:%s\r\n", dataRece);  //原有语句
        osDelay(50);

        printf("end ***$$$###@@@@\r\n");  
        osDelay(100);
        cloud_uploadService(service);
        osDelay(100);

    }


    // unsigned char* dataSend = "Hellow world";
    // unsigned char dataRece[50];
    // memset(dataRece, 0, sizeof(dataRece));
    // while (1) {
    //     IoTUartWrite(1, dataSend, strlen(dataSend));
    //     osDelay(1);
    //     IoTUartRead(1, dataRece, sizeof(dataRece));
    //     printf("received Data:%s\r\n", dataRece);
    //     osDelay(50);
    // }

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



