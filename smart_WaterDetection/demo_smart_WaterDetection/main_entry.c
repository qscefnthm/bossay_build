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
#include "WATER.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "638090e6e0dd6929d6d9ffa4_WaterDetection166"   // user need to change it according to the device id in cloud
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
static int cmdBeepStatus;
static float threshold;
static float watervolume;
int cmdBeepCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Beep Status Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdBeepStatus = ON;
    }else{
        cmdBeepStatus = OFF;
        //watervolume = 0;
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
    // printf("$$$$$$$&&&&&&& threshold is :%d\r\n", threshold);
    // return 0;
}
//新增结束


void IotMainTaskEntry(void* argument)
{

    float ad_value;

    BoardInit();
    osDelay(100);

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);

    // Cloud_Servic* service = cloud_createService("human_detect_Service",NULL);
    // cloud_createAndAppendProprety(service,"human_around_status",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&human_around);

    Cloud_Servic* service = cloud_createService("WaterDetection",NULL);    
    cloud_createAndAppendProprety(service,"BeepStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdBeepStatus);
    cloud_createAndAppendProprety(service,"WaterVolume",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&watervolume);
    //cloud_createAndAppendProprety(service,"Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&threshold);  

    CmdNode* cmdBeepCtrl = cloud_createCmd("SetBeepStatus");
    CmdParam* paraBeep = cloud_createAndAppendPara(cmdBeepCtrl,"BeepStatus",Cloud_String,cmdBeepCallback);
    printf("******----&&*******%s,%s*********--***\r\n",*cmdBeepCtrl,*paraBeep);


    // CmdNode* cmdThresholdCtrl = cloud_createCmd("SetThreshold");   
    // CmdParam* paraThreshold = cloud_createAndAppendPara(cmdThresholdCtrl,"Threshold",Cloud_Double,cmdThresholdCallback);   
    // printf("**********+++****%s,%s**********++***\r\n",*cmdThresholdCtrl,*paraThreshold); 


    printf("=================================================\r\n");
    printf("************* smart_WaterDetection_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {
   
        // printf("+++***@@@ Temperature is %f\r\n", Temperature);
        // printf("+++***@@@ threshold is %f\r\n",threshold);

        ad_value = GetVoltage();
        printf("+++***@@@ ad_value is %fV\r\n",ad_value);
        printf("start WaterReadData() is %d\r\n",WaterReadData());    //WaterReadData()的初始值是1。没有水时WaterReadData()的值是1，有水时逐渐从1变为0。
        //没有水时WaterReadData()的值是1，读取到的电压值在3.29V附近。当有水滴接触传感器时，随着水滴的浸入扩散、传感器的电压值会变小，临界值大约在1.51V附近，
        //在小于等于1.51V时WaterReadData()的值会变为0，然后执行Near the water!、会亮红灯、蜂鸣器响。

        watervolume = ad_value;
        printf("+++***@@@ watervolume is %f\r\n", watervolume);   //float类型精确到小数点后6位数

        //修改为WaterReadData() == 0会先执行Far the water!，在小于等于1.51V时Near the water!、会亮红灯、蜂鸣器响。
        //修改为WaterReadData() == 1会先执行Near the water!，在大于1.51V会亮红灯、蜂鸣器响。
		if(WaterReadData() == 0)
        {
            printf("Near the water!\n");
            //printf("ad_value:%2.2fV\n",ad_value);     //临界值是1.51V           
            cmdBeepStatus = ON;
            printf("cmdBeepStatusON is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);
            //BeepStatusSet(ON);
            LedWarnStatusSet(cmdBeepStatus);
        }
		else
        {
			printf("Far the water!\n");
            //printf("ad_value:%2.2fV\n",ad_value);
            cmdBeepStatus = OFF;
            printf("cmdBeepStatusOFF is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);
            //BeepStatusSet(OFF);
            LedWarnStatusSet(cmdBeepStatus);
        }

        printf("end WaterReadData() is %d\r\n",WaterReadData());
        printf("cmdBeepStatus is %d\r\n",cmdBeepStatus);
        //printf("threshold is %f\r\n",threshold);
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



