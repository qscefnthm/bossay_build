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
#include "st02d.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "63809285e0dd6929d6da0000_TouchAlarm166"   // user need to change it according to the device id in cloud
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
static int LeftStatus;
static int RightStatus;
static int cmdBeepStatus;

int cmdButtonLeftStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"ButtonLeftStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        LeftStatus = ON;
    }else{
        LeftStatus = OFF;
    }
    return 0;
}

int cmdButtonRightStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"ButtonRightStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        RightStatus = ON;
    }else{
        RightStatus = OFF;
    }
    return 0;
}

int cmdBeepCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Beep Status Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdBeepStatus = ON;
    }else{
        cmdBeepStatus = OFF;
    }
    return 0;
}
//新增结束


void IotMainTaskEntry(void* argument)
{

    // ST02D_Init();
    // Button_Left_Read_Data(Beep_Alarm);
    // Button_Right_Read_Data(Beep_Alarm);
    // while (1)
    // {
    //     osEventFlagsWait(evt_id, FLAGS_MSK1, osFlagsWaitAny, osWaitForever);
    //     BeepStatusSet(ON);
    //     LedWarnStatusSet(ON);
    //     osDelay(300);
    //     BeepStatusSet(OFF);
    //     LedWarnStatusSet(OFF);
    // }
    //ST02D_Init();
    // Button_Left_Read_Data(Beep_Alarm);
    // Button_Right_Read_Data(Beep_Alarm);

    ST02D_Init();
    osDelay(300);

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);


    Cloud_Servic* service = cloud_createService("TouchDetection",NULL);
    cloud_createAndAppendProprety(service,"ButtonLeftStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&LeftStatus);   
    cloud_createAndAppendProprety(service,"ButtonRightStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&RightStatus);   
    cloud_createAndAppendProprety(service,"BeepStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdBeepStatus);  

    CmdNode* cmdButtonLeftStatusCtrl = cloud_createCmd("SetButtonLeftStatus");
    CmdParam* paraButtonLeftStatus = cloud_createAndAppendPara(cmdButtonLeftStatusCtrl,"ButtonLeftStatus",Cloud_String,cmdButtonLeftStatusCallback);
    printf("*****&&*******%s,%s*******\r\n",*cmdButtonLeftStatusCtrl,*paraButtonLeftStatus);

    CmdNode* cmdButtonRightStatusCtrl = cloud_createCmd("SetButtonRightStatus");
    CmdParam* paraButtonRightStatus = cloud_createAndAppendPara(cmdButtonRightStatusCtrl,"ButtonRightStatus",Cloud_String,cmdButtonRightStatusCallback);
    printf("***$$$$$*******%s,%s***$$$**\r\n",*cmdButtonRightStatusCtrl,*paraButtonRightStatus);

    CmdNode* cmdBeepCtrl = cloud_createCmd("SetBeepStatus");
    CmdParam* paraBeep = cloud_createAndAppendPara(cmdBeepCtrl,"BeepStatus",Cloud_String,cmdBeepCallback);
    printf("****@@@*******%s,%s*****@@**\r\n",*cmdBeepCtrl,*paraBeep); 


    printf("=================================================\r\n");
    printf("************* smart_TouchAlarm_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {
   

        // ad_value = GetVoltage();
        // printf("start WaterReadData() is %d\r\n",WaterReadData());    //WaterReadData()的初始值是1

        // //修改为WaterReadData() == 0会先执行Far the water!，在小于等于1.51V时Near the water!、会亮红灯、蜂鸣器响。
        // //修改为WaterReadData() == 1会先执行Near the water!，在大于1.51V会亮红灯、蜂鸣器响。
		// if(WaterReadData() == 0)
        // {
        //     printf("Near the water!\n");
        //     printf("ad_value:%2.2fV\n",ad_value);
        //     //临界值是1.51V
        //     cmdBeepStatus = ON;
        //     printf("cmdBeepStatusON is %d\r\n",cmdBeepStatus);
        //     BeepStatusSet(cmdBeepStatus);
        //     //BeepStatusSet(ON);
        //     LedWarnStatusSet(cmdBeepStatus);
        // }
		// else
        // {
		// 	printf("Far the water!\n");
        //     printf("ad_value:%2.2fV\n",ad_value);
        //     cmdBeepStatus = OFF;
        //     printf("cmdBeepStatusOFF is %d\r\n",cmdBeepStatus);
        //     BeepStatusSet(cmdBeepStatus);
        //     //BeepStatusSet(OFF);
        //     LedWarnStatusSet(cmdBeepStatus);
        // }


        printf("start Button_Left_Read_Data() is %d\r\n",Button_Left_Read_Data());    //没有左手触碰时Button_Left_Read_Data()的值是1，有左手触碰时的值是0
        printf("start Button_Right_Read_Data() is %d\r\n",Button_Right_Read_Data());    //没有右手触碰时Button_Right_Read_Data()的值是1
        //if(Button_Left_Read_Data() == 0 | Button_Right_Read_Data() == 0)
        if((Button_Left_Read_Data() == 0) && (Button_Right_Read_Data() == 1))
        {
            cmdBeepStatus = ON;
            LeftStatus = ON;
            RightStatus = OFF;
            printf("cmdBeepStatusON is %d,LeftStatusON is %d,RightStatusOFF is %d\r\n",cmdBeepStatus,LeftStatus,RightStatus);
            BeepStatusSet(cmdBeepStatus);
            LedWarnStatusSet(cmdBeepStatus);  
        }
        else if((Button_Left_Read_Data() == 1) && (Button_Right_Read_Data() == 0))
        {
            cmdBeepStatus = ON;
            LeftStatus = OFF;
            RightStatus = ON;
            printf("cmdBeepStatusON is %d,LeftStatusOFF is %d,RightStatusON is %d\r\n",cmdBeepStatus,LeftStatus,RightStatus);
            BeepStatusSet(cmdBeepStatus);
            LedWarnStatusSet(cmdBeepStatus);  
        }
        else if((Button_Left_Read_Data() == 0) && (Button_Right_Read_Data() == 0))
        {
            cmdBeepStatus = ON;
            LeftStatus = ON;
            RightStatus = ON;
            printf("cmdBeepStatusON is %d,LeftStatusON is %d,RightStatusON is %d\r\n",cmdBeepStatus,LeftStatus,RightStatus);
            BeepStatusSet(cmdBeepStatus);
            LedWarnStatusSet(cmdBeepStatus); 
        }
		else
        {
            cmdBeepStatus = OFF;
            LeftStatus = OFF;
            RightStatus = OFF;
            printf("cmdBeepStatusOFF is %d,LeftStatusOFF is %d,RightStatusOFF is %d\r\n",cmdBeepStatus,LeftStatus,RightStatus);
            BeepStatusSet(cmdBeepStatus);
            LedWarnStatusSet(cmdBeepStatus);
        }

        printf("end Button_Left_Read_Data() is %d\r\n",Button_Left_Read_Data());   
        printf("end Button_Right_Read_Data() is %d\r\n",Button_Right_Read_Data());  
        //printf("cmdBeepStatus is %d\r\n",cmdBeepStatus);
        printf("cmdBeepStatus is %d,LeftStatus is %d,RightStatus is %d\r\n",cmdBeepStatus,LeftStatus,RightStatus);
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



