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
#include "BH1750.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "6209f0a6c7fb24029b11d672_Lamp167"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud

#define NFC_DEVICE_ID_LEN 50
#define NFC_DEVICE_PWD_LEN 50


static int cmdLampStatus;
static int dutycycle;

int cmdLampCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Lamp Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        //if(strcmp(ret.value.valueString,"ON")){
        cmdLampStatus = ON;
        //dutycycle=100;
    }else{
        cmdLampStatus = OFF;
        dutycycle=0;
    }
    return 0;
}

//新增
int cmdPwmLedCallback(FuncValue_t ret)
{   
        dutycycle=ret.value.valueInt;
        if(cmdLampStatus==OFF){
            dutycycle=0;
        }
        return 0;
    
    // //RaiseLog(LOG_LEVEL_INFO,"Dutycycle:%d",ret.value.valueInt);
    // dutycycle=ret.value.valueInt;
    // return 0;
}



static bool keyStatus = false;
void keycallback(char* arg){
    keyStatus = true;
    return;
}


void IotMainTaskEntry(void* argument)
{
    int ret;
    float Lux;
    int isLamp_ON = 0;

    ret = BoardInit();
    if (ret != 0) {
        printf("Board Init failed!\r\n");
        return;
    }

    initKey(keycallback);
    // IOT_ScheduleInit();

    // BOARD_InitWifi();
    osDelay(300);
    ret = microBitSL(&Lux);
    // RaiseLog(LOG_LEVEL_INFO,"Lux data:%.2f\r\n", Lux);
    // NanWifiConnect(keyStatus);
    // cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);

    // Cloud_Servic* service = cloud_createService("SmartLamp",NULL);
    // cloud_createAndAppendProprety(service,"LampStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdLampStatus); 
    // cloud_createAndAppendProprety(service,"LightIntensity",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&Lux);

    // CmdNode* cmdLampCtrl = cloud_createCmd("SetLampStatus");
    // CmdParam* paraBeep = cloud_createAndAppendPara(cmdLampCtrl,"LampStatus",Cloud_String,cmdLampCallback);
    // printf("******------*******%s,%s*********--***\r\n",*paraBeep,*cmdLampCtrl);

    // CmdNode* cmdPwmLedCtrl = cloud_createCmd("SetLampDutyCycle");   //新增
    // //CmdParam* paraPwmLed = cloud_createAndAppendPara(cmdPwmLedCtrl,"DutyCycle",Cloud_String,cmdPwmLedCallback); //新增（有错、类型不对，无法运行）
    // CmdParam* paraPwmLed = cloud_createAndAppendPara(cmdPwmLedCtrl,"DutyCycle",Cloud_Int,cmdPwmLedCallback);   //新增
    // printf("**********+++****%s,%s**********++***\r\n",*cmdPwmLedCtrl,*paraPwmLed);


    printf("=================================================\r\n");
    printf("************* smart Lamp_demo ***********\r\n");
    printf("DeviceID is :%s\r\n",CLOUD_DEVICE_ID);
    printf("=================================================\r\n");
    
        
    for(;;)
    {
        // ret = microBitSL(&Lux);
        // if (ret != 0) {
        //     RaiseLog(LOG_LEVEL_ERR,"Lamp Read Data failed!\r\n");
        //     continue;
        // }
        // RaiseLog(LOG_LEVEL_INFO,"Lux data:%.2f\r\n", Lux);
ret = microBitSL(&Lux);        
if(ret>20)
{
    LightStatusSet(ON);

}else{
    LightStatusSet(OFF);
}
        //Lux=100;
        // if (Lux < 20) {
        //     isLamp_ON = cmdLampStatus & ON;
        //     //printf("cmdLampStatus is %d,ON is %d,isLamp_ON is %d\r\n",cmdLampStatus,ON,isLamp_ON);
        //     LightStatusSet(isLamp_ON);
        //     //PwmLedSet(isLamp_ON);    //新增

        // } else { 
        //     isLamp_ON = cmdLampStatus | OFF;
        //     LightStatusSet(isLamp_ON);      // cmd has the max perminssion
           
        //     printf("cmdLampStatus is %d,OFF is %d,isLamp_ON is %d\r\n",cmdLampStatus,OFF,isLamp_ON);         

        // }


        // osDelay(100);

        // printf("***&&&+++ dutycycle is %d\r\n",dutycycle);
        // if((dutycycle>0 && dutycycle<100) && (isLamp_ON == 1))
        // {
        //     PwmLedSet(dutycycle);
        //     //printf("Pwm Led \r\n");
        // }

        // PwmLedSet(cmdLampStatus , dutycycle);     
        // osDelay(100);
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



