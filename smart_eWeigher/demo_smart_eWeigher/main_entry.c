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
#include "weigher.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "6380917e379b9f242471bcb9_eWeigher166"   // user need to change it according to the device id in cloud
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
static int cmdWeigherStatus;
static float threshold;
static float weighervalue;
int cmdWeigherStatusCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"WeigherStatus Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdWeigherStatus = ON;
    }else{
        cmdWeigherStatus = OFF;
        //Temperature = 0;
    }
    return 0;
}


int cmdThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Threshold is :%f",ret.value.valueDouble);
    threshold=ret.value.valueDouble;
    printf("$$$$$$$&&&&&&& threshold is :%f\r\n", threshold);
    // if(cmdWeigherStatus==OFF){
    //     threshold=0;
    // }
    return 0;
    
    // RaiseLog(LOG_LEVEL_INFO,"Threshold:%d",ret.value.valueInt);
    // threshold=ret.value.valueInt;
    // printf("$$$$$$$&&&&&&& threshold is :%d\r\n", threshold);
    // return 0;
}
//新增结束


void IotMainTaskEntry(void* argument)
{
    float ad_value;
    int temp;

    BoardInit();
    osDelay(100);

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);


    Cloud_Servic* service = cloud_createService("WeigherDetection",NULL);
    cloud_createAndAppendProprety(service,"WeigherStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdWeigherStatus);
    cloud_createAndAppendProprety(service,"WeigherValue",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&weighervalue);   
    //cloud_createAndAppendProprety(service,"Threshold",IOT_PROFILE_KEY_DATATYPE_FLOAT,(void*)&threshold);   
    

    CmdNode* cmdWeigherStatusCtrl = cloud_createCmd("SetWeigherStatus");
    CmdParam* paraWeigherStatus = cloud_createAndAppendPara(cmdWeigherStatusCtrl,"WeigherStatus",Cloud_String,cmdWeigherStatusCallback);
    printf("******----&&*******%s,%s*********--***\r\n",*cmdWeigherStatusCtrl,*paraWeigherStatus);


    // CmdNode* cmdThresholdCtrl = cloud_createCmd("SetThreshold");   
    // CmdParam* paraThreshold = cloud_createAndAppendPara(cmdThresholdCtrl,"Threshold",Cloud_Double,cmdThresholdCallback);   
    // printf("**********+++****%s,%s**********++***\r\n",*cmdThresholdCtrl,*paraThreshold); 


    printf("=================================================\r\n");
    printf("************* smart_eWeigher_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {   

        ad_value = GetVoltage();    //获取到的ADC采样电压值Uac，不是压力传感器的电压值。传感器的电压值等于3.3V减去ADC采样的电压值
        printf("+++***@@@ ad_value is %fV\r\n",ad_value);
        printf("start WeigherReadData() is %d\r\n",WeigherReadData());    //指的是从管脚读取的电平值，没有物体存在时WeigherReadData()的值是0，有物体施力时会逐渐从0变为1。
        //需要把所有同类型开发板上的滑动变阻器R3设置成统一的位置，当前设置的电压值Uin约为2V。当Uac>Uin时WeigherReadData()的值是1。
        //没有物体存在时WeigherReadData()的值是0，读取到的ADC采样电压值Uac在0.27V左右。当有物体接触压力传感器FSR406时，随着物体的压力增大、传感器的电压值会变小，因此ADC采样电压值会变大。
        //变化的临界值为已设置的Uin值，当ADC采样电压值大于Uin值时WeigherReadData()的值会变为1，然后执行Near the weight!、红色报警灯亮。

        temp = GetWeightData(&weighervalue);
        if (temp != 0) {
            printf("ADC Read Fail\n");
            continue;
            //return ;
        }
        //printf("+++***@@@ weighervalue is %fg\r\n", weighervalue);    //当有物体施力时才能输出weighervalue，没有物体存在时weighervalue等于0。单位是g。

		if(WeigherReadData() == 1)
        {
            printf("Near the weight!\n");
            printf("ad_value:%fV\n",ad_value);    //临界值大约在2V附近,大于2V会亮报警灯
            printf("+++***@@@ weighervalue is %fg\r\n", weighervalue);	//体重数值的单位是g。
            cmdWeigherStatus = ON;
            printf("cmdWeigherStatusON is %d\r\n",cmdWeigherStatus);
            LedWarnStatusSet(cmdWeigherStatus);
        }
		else
        {
			printf("Far the weight!\n");
            printf("ad_value:%fV\n",ad_value);
            weighervalue = 0;
            cmdWeigherStatus = OFF;
            printf("cmdWeigherStatusOFF is %d\r\n",cmdWeigherStatus);
            LedWarnStatusSet(cmdWeigherStatus);
        }

        printf("end WeigherReadData() is %d\r\n",WeigherReadData());
        printf("cmdWeigherStatus is %d\r\n",cmdWeigherStatus);
        //printf("threshold is %f\r\n",threshold);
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



