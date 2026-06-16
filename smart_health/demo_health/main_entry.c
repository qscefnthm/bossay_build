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
#include "algorithm.h"
#include "OLED_I2C.h"
#include "max30102.h"


#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "62514df02d0897328703a9e0_Lamp01"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud

#define NFC_DEVICE_ID_LEN 50
#define NFC_DEVICE_PWD_LEN 50

typedef struct{
    char* nfc_dev_id[NFC_DEVICE_ID_LEN];
    char* nfc_dev_pwd[NFC_DEVICE_PWD_LEN];
    ScheduleCtrl_t schedule;
    osTimerId_t timeID;
}AppCtrl_t;



/* if user want to en able the schedule control could disable comment below  */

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
    uint16_t n_heart_rate, ch_hr_valid;
    int32_t n_spo2,ch_spo2_valid;
    n_heart_rate = ch_hr_valid = n_spo2 = ch_spo2_valid = 0;

    BoardInit();
    maxim_max30102_init();
    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);

    Cloud_Servic* service = cloud_createService("Health_Service",NULL);
    cloud_createAndAppendProprety(service,"n_heart_rate",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&n_heart_rate);
    cloud_createAndAppendProprety(service,"ch_hr_valid",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&ch_hr_valid);
    cloud_createAndAppendProprety(service,"n_spo2",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&n_spo2);
    cloud_createAndAppendProprety(service,"ch_spo2_valid",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&ch_spo2_valid);

    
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
        max30102_getRateSpo2(&n_heart_rate,&ch_hr_valid,&n_spo2,&ch_spo2_valid);
        RaiseLog(LOG_LEVEL_INFO,"%d\n %d\n  %d\n %d",n_heart_rate,ch_hr_valid,n_spo2,ch_spo2_valid);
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



