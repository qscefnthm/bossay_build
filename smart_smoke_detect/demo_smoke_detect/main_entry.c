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
#include "MQ2.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
//#define CLOUD_DEVICE_ID "62b6a6c66b9813541d4e37b6_Lamp01"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_ID "6376e718e0dd6929d6d90686_Smoke166"   // user need to change it according to the device id in cloud   //新增语句
#define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud

#define NFC_DEVICE_ID_LEN 50
#define NFC_DEVICE_PWD_LEN 50


static bool keyStatus = false;

//新增开始
static int cmdBeepStatus;
static float threshold;
static float SmokeDensity;
int cmdBeepCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Beep Status Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdBeepStatus = ON;
    }else{
        cmdBeepStatus = OFF;
        //SmokeDensity = 0;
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
    
    // //RaiseLog(LOG_LEVEL_INFO,"Threshold:%d",ret.value.valueInt);
    // threshold=ret.value.valueInt;
    // return 0;
}
//新增结束


void keycallback(char* arg){
    keyStatus = true;
    return;
}

void IotMainTaskEntry(void* argument)
{
    int ret;
    //float  ppm;   //原有的烟雾浓度

    //int isBeep_ON = 0;    //新增
    
    BoardInit();
    usleep(1000000);        
    MQ2PPMCalibration();  

    initKey(keycallback);
    IOT_ScheduleInit();
    // BOARD_InitWifi();
    osDelay(300);
    // NanWifiConnect(keyStatus);
    // cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);
    
    char doorBell[10];
    strcpy(doorBell,"OFF");

    // Cloud_Servic* service = cloud_createService("Smoke_detect",NULL);
    //cloud_createAndAppendProprety(service,"ppm",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&ppm);   //原有的烟雾浓度
    // cloud_createAndAppendProprety(service,"SmokeDensity",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&SmokeDensity);   //新增的烟雾浓度
    // cloud_createAndAppendProprety(service,"Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&threshold);   //新增的报警阈值
    // cloud_createAndAppendProprety(service,"BeepStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdBeepStatus);   //新增

    CmdNode* cmdBeepCtrl = cloud_createCmd("SetBeepStatus");
    CmdParam* paraBeep = cloud_createAndAppendPara(cmdBeepCtrl,"BeepStatus",Cloud_String,cmdBeepCallback);
    printf("******----&&*******%s,%s*********--***\r\n",*cmdBeepCtrl,*paraBeep);


    CmdNode* cmdThresholdCtrl = cloud_createCmd("SetThreshold");   //新增
    CmdParam* paraThreshold = cloud_createAndAppendPara(cmdThresholdCtrl,"Threshold",Cloud_Double,cmdThresholdCallback);   //新增
    printf("**********+++****%s,%s**********++***\r\n",*cmdThresholdCtrl,*paraThreshold);   //新增


    printf("=============================================\r\n");
    printf("************* Smoke_detect_demo *************\r\n");
    printf("=============================================\r\n");
    for(;;)
    {        
        //ret = GetMQ2PPM(&ppm);   //原有的烟雾浓度

        ret = GetMQ2PPM(&SmokeDensity);
        if (ret != 0) {
            printf("ADC Read Fail\n");
            return ;
        }
        printf("+++***@@@ SmokeDensity is :%.3f \n", SmokeDensity);
        printf("+++***@@@ threshold is %f\r\n",threshold);
    

        //if (SmokeDensity > 30) {
        if (SmokeDensity > 100) {
            cmdBeepStatus = ON;
            printf("cmdBeepStatusON is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);

            //BeepStatusSet(ON);
            LedStatusSet(ON);
        } else {
            cmdBeepStatus = OFF;
            printf("cmdBeepStatusOFF is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);

            //BeepStatusSet(OFF);
            LedStatusSet(OFF);
        }

        printf("cmdBeepStatus is %d\r\n",cmdBeepStatus);
        printf("threshold is %f\r\n",threshold);
        osDelay(100);

        // cloud_uploadService(service);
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



