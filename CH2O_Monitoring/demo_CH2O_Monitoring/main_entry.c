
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
#include "CH2O.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
//#define CLOUD_DEVICE_ID "62b6baa44c7c4e3646b781cb_Lamp01"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_ID "6380926de0dd6929d6d9ffd0_CH20166" 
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

//新增开始
static int cmdBeepStatus;
static float threshold;
static float CH2ODensity;
int cmdBeepCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Beep Status Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdBeepStatus = ON;
    }else{
        cmdBeepStatus = OFF;
        //CH2ODensity = 0;
    }
    return 0;
}


int cmdThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Threshold is :%f",ret.value.valueDouble);
    threshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& threshold is :%f\r\n", threshold);
    // if(cmdBeepStatus==OFF){
    //     threshold=0;
    // }
    return 0;
    
    // RaiseLog(LOG_LEVEL_INFO,"Threshold:%d",ret.value.valueInt);
    // threshold=ret.value.valueInt;
    // printf("$$$$$$$&&&&&&& threshold is :%f\r\n", threshold);
    // return 0;
}
//新增结束


void keycallback(char* arg){
    keyStatus = true;
    return;
}

void IotMainTaskEntry(void* argument)
{
    // uint8_t ret;
    // float  ppm;

    int ret;

    BoardInit();
    usleep(1000000);
    //usleep(100);
    MQ2PPMCalibration();  
    //LedSafeStatusSet(ON);

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);

    // Cloud_Servic* service = cloud_createService("CH2O_Monitoring",NULL);
    // cloud_createAndAppendProprety(service,"CH2O_status",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&ppm);

    Cloud_Servic* service = cloud_createService("CH2ODetection",NULL);
    cloud_createAndAppendProprety(service,"CH2ODensity",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&CH2ODensity);   
    cloud_createAndAppendProprety(service,"Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&threshold);   
    cloud_createAndAppendProprety(service,"BeepStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdBeepStatus);  

    CmdNode* cmdBeepCtrl = cloud_createCmd("SetBeepStatus");
    CmdParam* paraBeep = cloud_createAndAppendPara(cmdBeepCtrl,"BeepStatus",Cloud_String,cmdBeepCallback);
    printf("******----&&*******%s,%s*********--***\r\n",*cmdBeepCtrl,*paraBeep);


    CmdNode* cmdThresholdCtrl = cloud_createCmd("SetThreshold");   
    CmdParam* paraThreshold = cloud_createAndAppendPara(cmdThresholdCtrl,"Threshold",Cloud_Double,cmdThresholdCallback);   
    printf("**********+++****%s,%s**********++***\r\n",*cmdThresholdCtrl,*paraThreshold);   

    printf("=================================================\r\n");
    printf("************* CH2O_Monitoring_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    // {
    //     ret = GetMQ2PPM(&ppm);
    //     if (ret != 0) {
    //         printf("ADC Read Fail\n");
    //         continue;
    //     }
    //     RaiseLog(LOG_LEVEL_INFO,"CH2O is  %d",ppm);
    //     if (ppm > 20) {
    //         BeepStatusSet(ON);
    //         LedSafeStatusSet(OFF);
    //         LedWarnStatusSet(ON);
    //     } else {
    //         BeepStatusSet(OFF);
    //         LedSafeStatusSet(ON);
    //         LedWarnStatusSet(OFF);
    //     }
    //     cloud_uploadService(service);
    //     osDelay(100);
    // }

    {        

        ret = GetMQ2PPM(&CH2ODensity);
        if (ret != 0) {
            printf("ADC Read Fail\n");
            continue;
            //return ;
        }
        printf("+++***@@@ CH2ODensity is :%.3f \n", CH2ODensity);
        printf("+++***@@@ threshold is %f\r\n",threshold);

        //if (CH2ODensity > 20) {
        if (CH2ODensity > threshold) {
            cmdBeepStatus = ON;
            printf("cmdBeepStatusON is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);
            LedSafeStatusSet(OFF);
            LedWarnStatusSet(ON);
        } else {
            cmdBeepStatus = OFF;
            printf("cmdBeepStatusOFF is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);
            LedSafeStatusSet(ON);
            LedWarnStatusSet(OFF);
        }

        printf("cmdBeepStatus is %d\r\n",cmdBeepStatus);
        printf("threshold is %f\r\n",threshold);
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



