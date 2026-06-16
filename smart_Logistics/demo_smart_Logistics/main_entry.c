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
#include "L76K.h"
#include "OLED_I2C.h"

//#include "math.h"


#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "638092ede0dd6929d6da000b_Logistics166"   // user need to change it according to the device id in cloud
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
static int goodsStatus;
static float GPSLongitude;
static float GPSLatitude;
int cmdBeepCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Beep Status Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdBeepStatus = ON;
    }else{
        cmdBeepStatus = OFF;
        //Temperature = 0;
    }
    return 0;
}

int cmdGoodsStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"GoodsStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        goodsStatus = ON;
    }else{
        goodsStatus = OFF;
    }
    return 0;
}

int cmdLongitudeCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Longitude is :%f",ret.value.valueDouble);
    GPSLongitude=ret.value.valueDouble;
    //printf("$$$$$$$&&&&&&& GPSLongitude is :%f\r\n", GPSLongitude);
    // if(cmdBeepStatus==OFF){
    //     GPSLongitude=0;
    // }
    return 0;
    
    // RaiseLog(LOG_LEVEL_INFO,"Longitude:%d",ret.value.valueInt);
    // GPSLongitude=ret.value.valueInt;
    // printf("$$$$$$$&&&&&&& GPSLongitude is :%d\r\n", GPSLongitude);
    // return 0;
}

int cmdLatitudeCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Latitude is :%f",ret.value.valueDouble);
    GPSLatitude=ret.value.valueDouble;
    //printf("$$$$$$$&&&&&&& GPSLatitude is :%f\r\n", GPSLatitude);
    // if(cmdBeepStatus==OFF){
    //     GPSLatitude=0;
    // }
    return 0;
    
    // RaiseLog(LOG_LEVEL_INFO,"Latitude:%d",ret.value.valueInt);
    // GPSLatitude=ret.value.valueInt;
    // printf("$$$$$$$&&&&&&& GPSLatitude is :%d\r\n", GPSLatitude);
    // return 0;
}
//新增结束


void IotMainTaskEntry(void* argument)
{
    L76Data data;
    //double distance;
    float distance;

    BoardInit();
    osDelay(300);

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);


    Cloud_Servic* service = cloud_createService("GPSDetection",NULL);  
    //cloud_createAndAppendProprety(service,"Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&threshold);   
    cloud_createAndAppendProprety(service,"BeepStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdBeepStatus); 
    cloud_createAndAppendProprety(service,"GoodsStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&goodsStatus);
    cloud_createAndAppendProprety(service,"Longitude",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&GPSLongitude);
    cloud_createAndAppendProprety(service,"Latitude",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&GPSLatitude);

    CmdNode* cmdBeepCtrl = cloud_createCmd("SetBeepStatus");
    CmdParam* paraBeep = cloud_createAndAppendPara(cmdBeepCtrl,"BeepStatus",Cloud_String,cmdBeepCallback);
    printf("****&&*******%s,%s******\r\n",*cmdBeepCtrl,*paraBeep);

    CmdNode* cmdGoodsStatusCtrl = cloud_createCmd("SetGoodsStatus");
    CmdParam* paraGoodsStatus = cloud_createAndAppendPara(cmdGoodsStatusCtrl,"GoodsStatus",Cloud_String,cmdGoodsStatusCallback);
    printf("***@@****%s,%s********\r\n",*cmdGoodsStatusCtrl,*paraGoodsStatus);

    // CmdNode* cmdLongitudeCtrl = cloud_createCmd("SetLongitude");   
    // CmdParam* paraLongitude = cloud_createAndAppendPara(cmdLongitudeCtrl,"Longitude",Cloud_Double,cmdLongitudeCallback);   
    // printf("**Longitude+++****%s,%s**********++***\r\n",*cmdLongitudeCtrl,*paraLongitude); 

    // CmdNode* cmdLatitudeCtrl = cloud_createCmd("SetLatitude");   
    // CmdParam* paraLatitude = cloud_createAndAppendPara(cmdLatitudeCtrl,"Latitude",Cloud_Double,cmdLatitudeCallback);   
    // printf("***Latitude**+++***%s,%s******++***\r\n",*cmdLatitudeCtrl,*paraLatitude); 


    // CmdNode* cmdThresholdCtrl = cloud_createCmd("SetThreshold");   
    // CmdParam* paraThreshold = cloud_createAndAppendPara(cmdThresholdCtrl,"Threshold",Cloud_Double,cmdThresholdCallback);   
    // printf("**********+++****%s,%s**********++***\r\n",*cmdThresholdCtrl,*paraThreshold); 


    printf("=================================================\r\n");
    printf("************* smart_Logistics_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {
   
        // printf("+++***@@@ Temperature is %f\r\n", Temperature);
        // printf("+++***@@@ threshold is %f\r\n",threshold);

        L76ReadData(&data);
        printf("*********Longitude Value is  %.5f\r\n", data.Longitude);  //最多精确到小数点后5位数
        printf("*********Latitude Value is  %.5f\r\n", data.Latitude);

        GPSLongitude = data.Longitude;
        GPSLatitude = data.Latitude;
        printf("+++***@@@ GPSLongitude is %f\r\n",GPSLongitude);   //float类型精确到小数点后6位数
        printf("+++***@@@ GPSLatitude is %f\r\n",GPSLatitude);

        distance = GPSDistance(36.653611,117.080833,GPSLatitude,GPSLongitude);  //已知两个点的经纬度，计算两个点之间的距离，单位是km。float类型精确到小数点后6位数。
        //distance = 2.0368;
        printf("+++***@@@ distance is %f km\r\n",distance);

		//通过手机指南针查询到当前工位是在北纬36°39′13″(36.653611°),东经117°4′51″(117.080833°)
        //
        //if((GPSLongitude == 0) && (GPSLatitude == 0))
        //货物超出0.01km的范围则货物状态不正常(关闭)，亮红灯、蜂鸣器亮

        if(distance < 0.01)  
        {
            cmdBeepStatus = OFF;
            goodsStatus = ON;
            printf("cmdBeepStatusOFF is %d,goodsStatusON is %d\r\n",cmdBeepStatus,goodsStatus);
            BeepStatusSet(cmdBeepStatus);
            LedWarnStatusSet(cmdBeepStatus);
        }
		else
        {
            cmdBeepStatus = ON;
            goodsStatus = OFF;
            printf("cmdBeepStatusON is %d,goodsStatusOFF is %d\r\n",cmdBeepStatus,goodsStatus);
            BeepStatusSet(cmdBeepStatus);
            LedWarnStatusSet(cmdBeepStatus);
        }


        // {

        //     cmdBeepStatus = ON;
        //     printf("cmdBeepStatusON is %d\r\n",cmdBeepStatus);
        //     BeepStatusSet(cmdBeepStatus);
        //     //BeepStatusSet(ON);
        //     LedWarnStatusSet(cmdBeepStatus);
        // }
		// else
        // {

        //     cmdBeepStatus = OFF;
        //     printf("cmdBeepStatusOFF is %d\r\n",cmdBeepStatus);
        //     BeepStatusSet(cmdBeepStatus);
        //     //BeepStatusSet(OFF);
        //     LedWarnStatusSet(cmdBeepStatus);
        // }

        //printf("cmdBeepStatus is %d\r\n",cmdBeepStatus);
        printf("cmdBeepStatus is %d,goodsStatus is %d\r\n",cmdBeepStatus,goodsStatus);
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



