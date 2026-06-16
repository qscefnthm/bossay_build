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
#define CLOUD_DEVICE_ID "63809306379b9f242471bd09_ManholeCover166"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud

#define NFC_DEVICE_ID_LEN 50
#define NFC_DEVICE_PWD_LEN 50


static bool keyStatus = false;
void keycallback(char* arg){
    keyStatus = true;
    return;
}

static int well_lidTurned;

int well_lid_callback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"well_lid_Turned cmd:%s",ret.value.valueString);
    if((strcmp(ret.value.valueString,"ON"))==0){
        well_lidTurned = ON;
    }else{
        well_lidTurned = OFF;
        //Temperature = 0;
    }
    return 0;
}


void IotMainTaskEntry(void* argument)
{
    MPU6050Data data;
    uint8_t well_lid_Turned = 0,ret;
    int X = 0, Y = 0, Z = 0;

    // int well_lid_Turned = 0;
    // int ret;
    int roll,pitch,yaw;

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

    //pitch是围绕X轴旋转，也叫做俯仰角;yaw是围绕Y轴旋转，也叫偏航角;roll是围绕Z轴旋转，也叫翻滚角
    Cloud_Servic* service = cloud_createService("CoverDetection",NULL);
    cloud_createAndAppendProprety(service,"well_lid_Turned",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&well_lidTurned);
    cloud_createAndAppendProprety(service,"roll",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&roll);
    cloud_createAndAppendProprety(service,"pitch",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&pitch);
    cloud_createAndAppendProprety(service,"yaw",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&yaw);

    CmdNode* cmdWellLidTurned = cloud_createCmd("SetWellLidTurned");
    CmdParam* paraWellLidTurned = cloud_createAndAppendPara(cmdWellLidTurned,"well_lid_Turned",Cloud_String,well_lid_callback);

    printf("=================================================\r\n");
    printf("************* smart_ManholeCover_demos **************\r\n");
    printf("=================================================\r\n");
    for(;;)
    {
        ret = MPU6050ReadData(&data);
        if (ret != 0) {
            printf("MPU6050 Read Data failed!\r\n");
            continue;
        }
        
        roll = data.Accel[0];
        pitch = data.Accel[1];
        yaw = data.Accel[2];
        
        printf("start data.Accel[0] is %d,data.Accel[1] is %d,data.Accel[2] is %d\r\n",data.Accel[0],data.Accel[1],data.Accel[2]);
        //printf("start roll is %d,pitch is %d,yaw is %d\r\n",roll,pitch,yaw);
        //printf("start X is %d,Y is %d,Z is %d\r\n",X,Y,Z);

        if (X == 0 && Y == 0 && Z == 0) {
            X = (int)data.Accel[0];
            Y = (int)data.Accel[1];
            Z = (int)data.Accel[2];
            //printf("start X is %d,Y is %d,Z is %d\r\n",X,Y,Z);
        } else {
            if (X + 100 < data.Accel[0] || X - 100 > data.Accel[0] || Y + 100 < data.Accel[1] ||
                Y - 100 > data.Accel[1] || Z + 100 < data.Accel[2] || Z - 100 > data.Accel[2]) 
            {
                well_lidTurned = OFF;
                LedRedStatusSet(ON);
                LedBlueStatusSet(well_lidTurned);

            } else {
                well_lidTurned = ON;
                LedRedStatusSet(OFF);
                LedBlueStatusSet(well_lidTurned);
            }
        }

        //printf("cmdBeepStatus is %d\r\n",cmdBeepStatus);
        //printf("end X is %d,Y is %d,Z is %d\r\n",X,Y,Z);
        printf("end data.Accel[0] is %d,data.Accel[1] is %d,data.Accel[2] is %d\r\n",data.Accel[0],data.Accel[1],data.Accel[2]);
        printf("end roll is %d,pitch is %d,yaw is %d\r\n",roll,pitch,yaw);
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



