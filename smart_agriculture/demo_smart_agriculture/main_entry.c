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
#include "DHT11.h"
#include "BH1750.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
//#define CLOUD_DEVICE_ID "62970e656c1cdc59a842551c_Lamp01"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_ID "637ec122e0dd6929d6d9d14d_Agriculture166"

#define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud

#define NFC_DEVICE_ID_LEN 50
#define NFC_DEVICE_PWD_LEN 50



static int cmdFanStatus;
static int cmdLEDStatus;
static int dht_temperature;
static int dht_humidity;
static int led_status;

static int temperatureThreshold;
static int humidityThreshold;
static float luxThreshold;
static int cmdGear;

int cmdFanStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"FanStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdFanStatus = ON;
    }else{
        cmdFanStatus = OFF;
        //cmdGear = 0;
    }
    return 0;
}
int cmdLEDStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"LEDStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdLEDStatus = ON;
    }else{
        cmdLEDStatus = OFF;
    }
    return 0;
}

int cmdGearCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Gear Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"1"))==0){
        cmdGear = 1;
    }
    else if((strcmp(ret.value.valueString,"0"))==0)
    {
        cmdGear = 0;
    }    
    else{
        cmdGear = 2;
    }
    return 0;
}

int cmdTemperatureThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Temperature_Threshold is :%d",ret.value.valueDouble);
    temperatureThreshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& temperatureThreshold is :%d\r\n", temperatureThreshold);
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
    RaiseLog(LOG_LEVEL_INFO,"Humidity_Threshold is :%d",ret.value.valueDouble);
    humidityThreshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& humidityThreshold is :%d\r\n", humidityThreshold);
    return 0;
}

int cmdLuxThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Lux_Threshold is :%f",ret.value.valueDouble);
    luxThreshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& luxThreshold is :%f\r\n", luxThreshold);
    return 0;
}



static bool keyStatus = false;
void keycallback(char* arg){
    keyStatus = true;
    return;
}

void IotMainTaskEntry(void* argument)
{
    int ret;
    int temp;
    // uint8_t dht_temperature;
	// uint8_t dht_humidity;
    float Lux;
    // int temperature_temp=0;
    // int humidity_temp=0;
    // // temperature_temp = dht_temperature;
    // // humidity_temp = dht_humidity;


    ret = BoardInit();
    if (ret != 0) {
        RaiseLog(LOG_LEVEL_INFO,"Board Init failed!\r\n");
        return;
    }

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);


    Cloud_Servic* service = cloud_createService("SmartAgriculture",NULL);
    cloud_createAndAppendProprety(service,"FanStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdFanStatus);
    cloud_createAndAppendProprety(service,"LEDStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdLEDStatus);
    cloud_createAndAppendProprety(service,"Temperature",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&dht_temperature);
    cloud_createAndAppendProprety(service,"Humidity",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&dht_humidity);
    cloud_createAndAppendProprety(service,"Lux",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&Lux);
    cloud_createAndAppendProprety(service,"Temperature_Threshold",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&temperatureThreshold);   
    cloud_createAndAppendProprety(service,"Humidity_Threshold",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&humidityThreshold);   
    cloud_createAndAppendProprety(service,"Lux_Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&luxThreshold); 
    cloud_createAndAppendProprety(service,"Gear",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdGear);

    CmdNode* cmdFanStatusCtrl = cloud_createCmd("SetFanStatus");
    CmdParam* paraFanStatus = cloud_createAndAppendPara(cmdFanStatusCtrl,"FanStatus",Cloud_String,cmdFanStatusCallback);
    printf("******+++******%s,******+++******%s\r\n",*paraFanStatus,*cmdFanStatusCtrl);
    CmdNode* cmdLEDStatusCtrl = cloud_createCmd("SetLEDStatus");
    CmdParam* paraLEDStatus = cloud_createAndAppendPara(cmdLEDStatusCtrl,"LEDStatus",Cloud_String,cmdLEDStatusCallback);
    printf("******###******%s,******###******%s\r\n",*paraLEDStatus,*cmdLEDStatusCtrl);

    CmdNode* cmdGearCtrl = cloud_createCmd("SetGear");
    CmdParam* paraGear = cloud_createAndAppendPara(cmdGearCtrl,"Gear",Cloud_String,cmdGearCallback);
    printf("******###******%s,******###******%s\r\n",*paraGear,*cmdGearCtrl);

    CmdNode* cmdTemperatureThresholdCtrl = cloud_createCmd("SetTemperature_Threshold");   
    CmdParam* paraTemperatureThreshold = cloud_createAndAppendPara(cmdTemperatureThresholdCtrl,"Temperature_Threshold",Cloud_Double,cmdTemperatureThresholdCallback);   
    printf("**********+++****%s,%s**********++***\r\n",*cmdTemperatureThresholdCtrl,*paraTemperatureThreshold); 

    CmdNode* cmdHumidityThresholdCtrl = cloud_createCmd("SetHumidity_Threshold");   
    CmdParam* paraHumidityThreshold = cloud_createAndAppendPara(cmdHumidityThresholdCtrl,"Humidity_Threshold",Cloud_Double,cmdHumidityThresholdCallback);   
    printf("**********+++****%s,%s**********++***\r\n",*cmdHumidityThresholdCtrl,*paraHumidityThreshold); 

    CmdNode* cmdLuxThresholdCtrl = cloud_createCmd("SetLux_Threshold");   
    CmdParam* paraLuxThreshold = cloud_createAndAppendPara(cmdLuxThresholdCtrl,"Lux_Threshold",Cloud_Double,cmdLuxThresholdCallback);   
    printf("**********+++****%s,%s**********++***\r\n",*cmdLuxThresholdCtrl,*paraLuxThreshold); 
    

    printf("=================================================\r\n");
    printf("************** smart agriculture demo ***********\r\n");
    printf("=================================================\r\n");


    for(;;)
    {
        DHT11_Read_Data(&dht_temperature,&dht_humidity);
        temp = BH1750ReadData(&Lux);
        if (temp != 0) {
            RaiseLog(LOG_LEVEL_INFO,"Board read data failed!\r\n");
            continue;
        }
        RaiseLog(LOG_LEVEL_INFO,"Lux data:%.2f\r\n", Lux);
        RaiseLog(LOG_LEVEL_INFO,"temperature = %d\r\n",dht_temperature);
		RaiseLog(LOG_LEVEL_INFO,"humidity = %d\r\n",dht_humidity);

        //printf("******Lux data is %.2f,temperature is %.2f,humidity is %.2f\r\n",Lux,dht_temperature,dht_humidity);
        printf("Lux data is %.2f,temperature is %d,humidity is %d\r\n",Lux,dht_temperature,dht_humidity);
        
        if((dht_humidity>humidityThreshold)||(dht_temperature>temperatureThreshold)||(Lux>luxThreshold))
        {
            led_status = ON & cmdLEDStatus;
            LightStatusSet(led_status);
            printf("cmdLEDStatus is %d,ON is %d,led_status is %d\r\n",cmdLEDStatus,ON,led_status);

            cmdFanStatus = ON;
            cmdGear = 1;
            FanStatusSet(cmdFanStatus,cmdGear);
            printf("cmdFanStatus is %d,cmdGear is %d\r\n",cmdFanStatus,cmdGear);
        } else {
            led_status = OFF | cmdLEDStatus;
            LightStatusSet(led_status);
            printf("cmdLEDStatus is %d,OFF is %d,led_status is %d\r\n",cmdLEDStatus,OFF,led_status);

            cmdFanStatus = OFF;
            FanStatusSet(cmdFanStatus,cmdGear);
            printf("cmdFanStatus is %d,cmdGear is %d\r\n",cmdFanStatus,cmdGear);
        }
        
        //printf("Lux data is %.2f,temperature is %d,humidity is %d\r\n",Lux,dht_temperature,dht_humidity);
        // printf("cmdFanStatus is %d,cmdGear is %d\r\n",cmdFanStatus,cmdGear);
        // FanStatusSet(cmdFanStatus,cmdGear);



        // if (Lux < 20) 
        // {
        //     led_status = ON & cmdLEDStatus;
        //     LightStatusSet(led_status);
        //     printf("cmdLEDStatus is %d,ON is %d,led_status is %d\r\n",cmdLEDStatus,ON,led_status);
        // } else {
        //     led_status = OFF | cmdLEDStatus;
        //     LightStatusSet(led_status);
        //     printf("cmdLEDStatus is %d,OFF is %d,led_status is %d\r\n",cmdLEDStatus,OFF,led_status); 
        // }
        
        // //printf("Lux data is %.2f,temperature is %d,humidity is %d\r\n",Lux,dht_temperature,dht_humidity);
        // printf("cmdFanStatus is %d\r\n",cmdFanStatus);
        // FanStatusSet(cmdFanStatus,1);


        printf("Lux data is %.2f,temperature is %d,humidity is %d\r\n",Lux,dht_temperature,dht_humidity);

        //printf("Lux data is %f,temperature is %f,humidity is %f\r\n",Lux,dht_temperature,dht_humidity);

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

