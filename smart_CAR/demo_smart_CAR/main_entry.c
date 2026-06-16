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
#include "CART.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "63809214e0dd6929d6d9ffcb_CAR166"   // user need to change it according to the device id in cloud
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
static int cmdCarStatus;
static float threshold;
static float distance;
int cmdCarStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"CarStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdCarStatus = ON;
    }else{
        cmdCarStatus = OFF;
        //distance = 0;
    }
    return 0;
}


// int cmdThresholdCallback(FuncValue_t ret)
// {   
//     RaiseLog(LOG_LEVEL_INFO,"Threshold is :%f",ret.value.valueDouble);
//     threshold=ret.value.valueDouble;
//     printf("$$$$$$$&&&&&&& threshold is :%f\r\n", threshold);
//     // if(cmdCarStatus==OFF){
//     //     threshold=0;
//     // }
//     return 0;
    
//     // RaiseLog(LOG_LEVEL_INFO,"Threshold:%d",ret.value.valueInt);
//     // threshold=ret.value.valueInt;
//     // printf("$$$$$$$&&&&&&& threshold is :%d\r\n", threshold);
//     // return 0;
// }
//新增结束


void IotMainTaskEntry(void* argument)
{

    //float distance;
    BoardInit();
    osDelay(100);         

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);


    Cloud_Servic* service = cloud_createService("CarDetection",NULL);  
    cloud_createAndAppendProprety(service,"CarStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdCarStatus);
    cloud_createAndAppendProprety(service,"Distance",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&distance);
    //cloud_createAndAppendProprety(service,"Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&threshold);

    CmdNode* cmdCarStatusCtrl = cloud_createCmd("SetCarStatus");
    CmdParam* paraCarStatus = cloud_createAndAppendPara(cmdCarStatusCtrl,"CarStatus",Cloud_String,cmdCarStatusCallback);
    printf("******&&*******%s,%s********\r\n",*cmdCarStatusCtrl,*paraCarStatus);


    // CmdNode* cmdThresholdCtrl = cloud_createCmd("SetThreshold");   
    // CmdParam* paraThreshold = cloud_createAndAppendPara(cmdThresholdCtrl,"Threshold",Cloud_Double,cmdThresholdCallback);   
    // printf("**********+++****%s,%s**********++***\r\n",*cmdThresholdCtrl,*paraThreshold); 


    printf("=================================================\r\n");
    printf("************* smart_CAR_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {

        distance = GetDistance();
        printf("***$$$### distance is %f\r\n", distance);
        //距离值为(高电平时间*340m/s)/2  1us=0.00034m  distance的单位是m float类型精确到小数点后6位
        //printf("threshold is %f\r\n",threshold);


		//if(distance < threshold)
        if(distance < 0.1)   
		{
            cmdCarStatus = ON;
            LedWarnStatusSet(cmdCarStatus);
            LedSafeStatusSet(OFF);
            printf("cmdCarStatusON is %d\r\n",cmdCarStatus);
		}
		else{
            cmdCarStatus = OFF;
            LedWarnStatusSet(cmdCarStatus);
            LedSafeStatusSet(ON);
            printf("cmdCarStatusOFF is %d\r\n",cmdCarStatus);
        }

        printf("cmdCarStatus is %d\r\n",cmdCarStatus);  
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



