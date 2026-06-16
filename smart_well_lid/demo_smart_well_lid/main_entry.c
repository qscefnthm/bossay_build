/*
 * Copyright (c) 2022 Jinan Bosai Network Technology Co., LTD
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
#include "MPU6050.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "62b6afd26b9813541d4e38ea_Lamp01"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud

#define NFC_DEVICE_ID_LEN 50
#define NFC_DEVICE_PWD_LEN 50

int well_lid_callback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"ret Cmd:%s",ret.value.valueString);
    return 0;
}

static bool keyStatus = false;
void keycallback(char* arg){
    keyStatus = true;
    return;
}

void IotMainTaskEntry(void* argument)
{
    MPU6050Data data;
    uint8_t well_lid_Turned = 0,ret;
    int X = 0, Y = 0, Z = 0;

    ret = BoardInit();
    if (ret != 0) {
        printf("Mpu BoardInit failed!\r\n");
        return;
    }

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);

    Cloud_Servic* service = cloud_createService("wellLid_Service",NULL);
    cloud_createAndAppendProprety(service,"well_lid_Turned",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&well_lid_Turned);
    cloud_createAndAppendProprety(service,"roll",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&data.Accel[0]);
    cloud_createAndAppendProprety(service,"pitch",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&data.Accel[1]);
    cloud_createAndAppendProprety(service,"yaw",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&data.Accel[2]);

    CmdNode* cmdUnsafe = cloud_createCmd("Cmd_UnSafe");
    CmdParam* paraBeep = cloud_createAndAppendPara(cmdUnsafe,"Beep",Cloud_String,well_lid_callback);

    printf("=================================================\r\n");
    printf("************* smart_well_lid_demos **************\r\n");
    printf("=================================================\r\n");
    for(;;)
    {
        ret = MPU6050ReadData(&data);
        if (ret != 0) {
            printf("MPU6050 Read Data failed!\r\n");
            continue;
        }
        if (X == 0 && Y == 0 && Z == 0) {
            X = (int)data.Accel[0];
            Y = (int)data.Accel[1];
            Z = (int)data.Accel[2];
        } else {
            if (X + 100 < data.Accel[0] || X - 100 > data.Accel[0] || Y + 100 < data.Accel[1] ||
                Y - 100 > data.Accel[1] || Z + 100 < data.Accel[2] || Z - 100 > data.Accel[2]) {
                well_lid_Turned = 1;
                LedD1StatusSet(ON);
                LedD2StatusSet(OFF);

            } else {
                well_lid_Turned = 0;
                LedD1StatusSet(OFF);
                LedD2StatusSet(ON);
            }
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



