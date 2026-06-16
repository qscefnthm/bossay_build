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
#include "MQ5.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "62b6a4be6b9813541d4e3799_Lamp01"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud

#define NFC_DEVICE_ID_LEN 50
#define NFC_DEVICE_PWD_LEN 50


int cmdBeepCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Beep Cmd:%s",ret.value.valueString);
    return 0;
}

int cmdLEDCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"LED Cmd:%s",ret.value.valueString);
    return 0;
}



/* if user want to enable the schedule control could disable comment below  */

// int scheduleCallback(FuncValue_t value)
// {
//     switch(value.type)
//     {
//     case Cloud_Int:
//     break;
//     case Cloud_Double:
//     break;
//     case Cloud_String:
//     break;
//     default:
//     break;
//     }
//     return 0;
// }

static bool keyStatus = false;
void keycallback(char* arg){
    keyStatus = true;
    return;
}

void IotMainTaskEntry(void* argument)
{
    BoardInit();
    //Sensor calibration
    osDelay(100);        
    MQ5PPMCalibration();  
    initKey(keycallback);
    
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);
    
    float MQ5_value = 0;

    Cloud_Servic* service = cloud_createService("MQ5_SERVICE",NULL);
    cloud_createAndAppendProprety(service,"MQ5_value",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&MQ5_value);
    
    CmdNode* cmdControlBeep = cloud_createCmd("MQ5ControlBeep");
    CmdNode* cmdControlLED = cloud_createCmd("MQ5ControlLED");

    cloud_createAndAppendPara(cmdControlBeep,"Beep",Cloud_String,cmdBeepCallback);
    cloud_createAndAppendPara(cmdControlLED,"LED",Cloud_String,cmdLEDCallback);


    /* if user want to en able the schedule control could disable comment below  */
    // ScheduleInit();
    // CmdControl ctrl_0 = {
    //     .param = paraBeep,
    //     .value.valueString = "ON",
    // };
    // CmdControl ctrl_1 = {
    //     .param = paraBeep,
    //     .value.valueString = "OFF",
    // };
    // ScheduleCtrl_t* shd_OpenDoor =  cloud_createSchedule("OpenBeep",0xff,18,55,30,1440,ctrl_0);
    // ScheduleCtrl_t* shd_CloseDoor =  cloud_createSchedule("CloseBeep",0xff,18,55,30,30,ctrl_1);

    for(;;)
    { 
        if(GetMQ5PPM(&MQ5_value) != 0){
            RaiseLog(LOG_LEVEL_INFO,"Failed to get the MQ5PPM!");
            continue;
        }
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



