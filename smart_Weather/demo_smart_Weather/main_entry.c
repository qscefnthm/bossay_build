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
#include "WATHER.h"
#include "dht21.h"      //补增，原始文件忘记添加
#include "bmp280.h"     //补增，原始文件忘记添加

#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "63809127e0dd6929d6d9ffaa_Weather166"   // user need to change it according to the device id in cloud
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


//新增开始
static int cmdBeepStatus;
static float temperatureThreshold;
static float humidityThreshold;
static float pressureThreshold;
static float altiudeThreshold;
static float temperature;
static float humidity;
static float pressure;
static float altiude;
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


int cmdTemperatureThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Temperature_Threshold is :%f",ret.value.valueDouble);
    temperatureThreshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& temperatureThreshold is :%f\r\n", temperatureThreshold);
    // if(cmdBeepStatus==OFF){
    //     temperatureThreshold=0;
    // }
    return 0;
    
    // RaiseLog(LOG_LEVEL_INFO,"Temperature_Threshold:%d",ret.value.valueInt);
    // temperatureThreshold=ret.value.valueInt;
    // printf("$$$$$$$&&&&&&& temperatureThreshold is :%d\r\n", temperatureThreshold);
    // return 0;
}

int cmdHumidityThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Humidity_Threshold is :%f",ret.value.valueDouble);
    humidityThreshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& humidityThreshold is :%f\r\n", humidityThreshold);
    return 0;
}

int cmdPressureThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Pressure_Threshold is :%f",ret.value.valueDouble);
    pressureThreshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& pressureThreshold is :%f\r\n", pressureThreshold);
    return 0;
}

int cmdAltiudeThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Altiude_Threshold is :%f",ret.value.valueDouble);
    altiudeThreshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& altiudeThreshold is :%f\r\n", altiudeThreshold);
    return 0;
}

//新增结束



void IotMainTaskEntry(void* argument)
{
    BMP280_HandleTypedef bmp280;  
    uint16_t dht_temperature;
	uint16_t dht_humidity;
    //float pressure, temperature, altiude,humidity;

    BoardInit();
    bmp280_init_default_params(&bmp280.params);
    	while (!bmp280_init(&bmp280, &bmp280.params)) {
		printf("BMP280 initialization failed\n");
	}
    DHT21_Init();

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);
    

    // Cloud_Servic* service = cloud_createService("Weather_service",NULL);
    // cloud_createAndAppendProprety(service,"temperatire_status",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&temperature);
    // cloud_createAndAppendProprety(service,"pressure_status",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&pressure);
    // cloud_createAndAppendProprety(service,"asl_status",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&asl);
    // cloud_createAndAppendProprety(service,"humidity_status",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&humidity);


    Cloud_Servic* service = cloud_createService("WeatherDetection",NULL);
    cloud_createAndAppendProprety(service,"BeepStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdBeepStatus);
    cloud_createAndAppendProprety(service,"Temperature",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&temperature);
    cloud_createAndAppendProprety(service,"Humidity",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&humidity);
    cloud_createAndAppendProprety(service,"Pressure",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&pressure);
    cloud_createAndAppendProprety(service,"Altiude",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&altiude);
    cloud_createAndAppendProprety(service,"Temperature_Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&temperatureThreshold);   
    cloud_createAndAppendProprety(service,"Humidity_Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&humidityThreshold);   
    cloud_createAndAppendProprety(service,"Pressure_Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&pressureThreshold);   
    cloud_createAndAppendProprety(service,"Altiude_Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&altiudeThreshold);    

    CmdNode* cmdBeepCtrl = cloud_createCmd("SetBeepStatus");
    CmdParam* paraBeep = cloud_createAndAppendPara(cmdBeepCtrl,"BeepStatus",Cloud_String,cmdBeepCallback);
    printf("******----&&*******%s,%s*********--***\r\n",*cmdBeepCtrl,*paraBeep);


    CmdNode* cmdTemperatureThresholdCtrl = cloud_createCmd("SetTemperature_Threshold");   
    CmdParam* paraTemperatureThreshold = cloud_createAndAppendPara(cmdTemperatureThresholdCtrl,"Temperature_Threshold",Cloud_Double,cmdTemperatureThresholdCallback);   
    printf("**********+++****%s,%s**********++***\r\n",*cmdTemperatureThresholdCtrl,*paraTemperatureThreshold); 

    CmdNode* cmdHumidityThresholdCtrl = cloud_createCmd("SetHumidity_Threshold");   
    CmdParam* paraHumidityThreshold = cloud_createAndAppendPara(cmdHumidityThresholdCtrl,"Humidity_Threshold",Cloud_Double,cmdHumidityThresholdCallback);   
    printf("**********+++****%s,%s**********++***\r\n",*cmdHumidityThresholdCtrl,*paraHumidityThreshold); 

    CmdNode* cmdPressureThresholdCtrl = cloud_createCmd("SetPressure_Threshold");   
    CmdParam* paraPressureThreshold = cloud_createAndAppendPara(cmdPressureThresholdCtrl,"Pressure_Threshold",Cloud_Double,cmdPressureThresholdCallback);   
    printf("**********+++****%s,%s**********++***\r\n",*cmdPressureThresholdCtrl,*paraPressureThreshold); 

    CmdNode* cmdAltiudeThresholdCtrl = cloud_createCmd("SetAltiude_Threshold");   
    CmdParam* paraAltiudeThreshold = cloud_createAndAppendPara(cmdAltiudeThresholdCtrl,"Altiude_Threshold",Cloud_Double,cmdAltiudeThresholdCallback);   
    printf("**********+++****%s,%s**********++***\r\n",*cmdAltiudeThresholdCtrl,*paraAltiudeThreshold); 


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
    printf("=======================================\r\n");
    printf("************* demo_smart_Weather ***********\r\n");
    printf("=======================================\r\n");
    for(;;)
    {
        DHT21_onewire(&dht_temperature,&dht_humidity);
		humidity = (float)dht_humidity/10;
        // if(humidity>80) BeepStatusSet(ON);
        // else BeepStatusSet(OFF);
        // while (!bmp280_read_float(&bmp280, &temperature, &pressure, &asl)) {
        //     RaiseLog(LOG_LEVEL_INFO,"Temperature/pressure reading failed\n");
        // }

        //if(humidity>humidityThreshold)
        // if(humidity>80)
        // {
        //     cmdBeepStatus = ON;
        //     printf("cmdBeepStatusON is %d\r\n",cmdBeepStatus);
        //     BeepStatusSet(cmdBeepStatus);

        // }
        // else
        // {
        //     cmdBeepStatus = OFF;
        //     printf("cmdBeepStatusOFF is %d\r\n",cmdBeepStatus);
        //     BeepStatusSet(cmdBeepStatus);
        // }
		// printf("temperature=%d\r\n",dht_temperature);
		// printf("humidity=%d\r\n",dht_humidity);

        //读取温度、气压、海拔数据，学员自行补充
        while (!bmp280_read_float(&bmp280, &temperature, &pressure, &altiude)) 
        {
            printf("Temperature/pressure reading failed\n");
        }
        printf("temperature: %.2f C\r\nhumidity: %.2f %%\r\npressure: %.2f hPa\r\naltiude: %.2f m\r\n",temperature,humidity,pressure,altiude);
        //12月22日14:41办公室的数据是temperature: 29.11 C，humidity: 99.90 %，pressure: 1012.02 hPa，altiude: -17.45 m

        
        if((humidity>humidityThreshold)||(temperature>temperatureThreshold)||(pressure>pressureThreshold)||(altiude>altiudeThreshold))
        //if(humidity>80)
        {
            cmdBeepStatus = ON;
            printf("cmdBeepStatusON is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);

        }
        else
        {
            cmdBeepStatus = OFF;
            printf("cmdBeepStatusOFF is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);
        }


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



