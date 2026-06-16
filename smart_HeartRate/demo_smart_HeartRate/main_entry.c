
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
#include "max30102.h"
#include "cmsis_os2.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
//#define CLOUD_DEVICE_ID "62b6baa44c7c4e3646b781cb_Lamp01"   // user need to change it according to the device id in cloud
#define CLOUD_DEVICE_ID "6380906b379b9f242471bca8_HeartRate166" 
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
uint32_t aun_ir_buffer[500]; //IR LED sensor data
int32_t n_ir_buffer_length;    //data length
uint32_t aun_red_buffer[500];    //Red LED sensor data
int32_t n_sp02; //SPO2 value
int8_t ch_spo2_valid;   //indicator to show if the SP02 calculation is valid
int32_t n_heart_rate;   //heart rate value
int8_t  ch_hr_valid;    //indicator to show if the heart rate calculation is valid
uint8_t uch_dummy;
#define MAX_BRIGHTNESS 255

static int cmdBeepStatus;
static int threshold;
// static int heartRate;
// static int sp02;
int cmdBeepCallback(FuncValue_t ret)
{
    RaiseLog(LOG_LEVEL_INFO,"Beep Status Cmd:%s",ret.value.valueString); 
    if((strcmp(ret.value.valueString,"ON"))==0){
        cmdBeepStatus = ON;
    }else{
        cmdBeepStatus = OFF;
        //CH2ODensity = 0;
    }
    return 0;
}


int cmdThresholdCallback(FuncValue_t ret)
{   
    RaiseLog(LOG_LEVEL_INFO,"Threshold is :%d",ret.value.valueInt);
    threshold=ret.value.valueInt;
    printf("$$$$$$$&&&&&&& threshold is :%d\r\n", threshold);
    // if(cmdBeepStatus==OFF){
    //     threshold=0;
    // }
    return 0;
}
//新增结束




void IotMainTaskEntry(void* argument)
{
    //variables to calculate the on-board LED brightness that reflects the heartbeats
	uint32_t un_min, un_max, un_prev_data;  
	int i;
	int32_t n_brightness;
	float f_temp;
	uint8_t temp_num=0;
	uint8_t temp[6]={0,0,0,0,0,0};
	uint8_t str[100];
	uint8_t dis_hr=0,dis_spo2=0;

    // sp02 = n_sp02;
    // heartRate = n_heart_rate;


    BoardInit();
    osDelay(300);


    maxim_max30102_init();
	printf("\r\n MAX30102  init  \r\n");
    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);


	un_min=0x3FFFF;
	un_max=0;
	
	n_ir_buffer_length=500; //buffer length of 100 stores 5 seconds of samples running at 100sps
	//read the first 500 samples, and determine the signal range
    for(i=0;i<n_ir_buffer_length;i++)
    {
        while(GetInit()==1);   //wait until the interrupt pin asserts
        
		max30102_FIFO_ReadBytes(REG_FIFO_DATA,temp);
		aun_red_buffer[i] =  (long)((long)((long)temp[0]&0x03)<<16) | (long)temp[1]<<8 | (long)temp[2];    // Combine values to get the actual number
		aun_ir_buffer[i] = (long)((long)((long)temp[3] & 0x03)<<16) |(long)temp[4]<<8 | (long)temp[5];   // Combine values to get the actual number
            
        if(un_min>aun_red_buffer[i])
            un_min=aun_red_buffer[i];    //update signal min
        if(un_max<aun_red_buffer[i])
            un_max=aun_red_buffer[i];    //update signal max
        // printf("red=");
        // printf("%i", aun_red_buffer[i]);
        // printf(", ir=");
        // printf("%i\n\r", aun_ir_buffer[i]);
    }
	un_prev_data=aun_red_buffer[i];
	//calculate heart rate and SpO2 after first 500 samples (first 5 seconds of samples)
    maxim_heart_rate_and_oxygen_saturation(aun_ir_buffer, n_ir_buffer_length, aun_red_buffer, &n_sp02, &ch_spo2_valid, &n_heart_rate, &ch_hr_valid); 
	

    

    Cloud_Servic* service = cloud_createService("HeartRateDetection",NULL);
    cloud_createAndAppendProprety(service,"BeepStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdBeepStatus); 
    cloud_createAndAppendProprety(service,"HeartRate",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&n_heart_rate);
    cloud_createAndAppendProprety(service,"Sp02",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&n_sp02);
    // cloud_createAndAppendProprety(service,"HeartRate",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&heartRate);
    // cloud_createAndAppendProprety(service,"Sp02",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&sp02);   
    //cloud_createAndAppendProprety(service,"Threshold",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&threshold);   
  

    CmdNode* cmdBeepCtrl = cloud_createCmd("SetBeepStatus");
    CmdParam* paraBeep = cloud_createAndAppendPara(cmdBeepCtrl,"BeepStatus",Cloud_String,cmdBeepCallback);
    printf("******----&&*******%s,%s*********--***\r\n",*cmdBeepCtrl,*paraBeep);


    // CmdNode* cmdThresholdCtrl = cloud_createCmd("SetThreshold");   
    // CmdParam* paraThreshold = cloud_createAndAppendPara(cmdThresholdCtrl,"Threshold",Cloud_Int,cmdThresholdCallback);   
    // printf("**********+++****%s,%s**********++***\r\n",*cmdThresholdCtrl,*paraThreshold);   

    printf("=================================================\r\n");
    printf("************* smart_HeartRate_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {        
        i=0;
        un_min=0x3FFFF;
        un_max=0;
		
		//dumping the first 100 sets of samples in the memory and shift the last 400 sets of samples to the top
        for(i=100;i<500;i++)
        {
            aun_red_buffer[i-100]=aun_red_buffer[i];
            aun_ir_buffer[i-100]=aun_ir_buffer[i];
            
            //update the signal min and max
            if(un_min>aun_red_buffer[i])
            un_min=aun_red_buffer[i];
            if(un_max<aun_red_buffer[i])
            un_max=aun_red_buffer[i];
        }
		//take 100 sets of samples before calculating the heart rate.
        for(i=400;i<500;i++)
        {
            un_prev_data=aun_red_buffer[i-1];
            while(GetInit()==1);
			max30102_FIFO_ReadBytes(REG_FIFO_DATA,temp);
			aun_red_buffer[i] =  (long)((long)((long)temp[0]&0x03)<<16) | (long)temp[1]<<8 | (long)temp[2];    // Combine values to get the actual number
			aun_ir_buffer[i] = (long)((long)((long)temp[3] & 0x03)<<16) |(long)temp[4]<<8 | (long)temp[5];   // Combine values to get the actual number
         
            if(aun_red_buffer[i]>un_prev_data)
            {
                f_temp=aun_red_buffer[i]-un_prev_data;
                f_temp/=(un_max-un_min);
                f_temp*=MAX_BRIGHTNESS;
                n_brightness-=(int)f_temp;
                if(n_brightness<0)
                    n_brightness=0;
            }
            else
            {
                f_temp=un_prev_data-aun_red_buffer[i];
                f_temp/=(un_max-un_min);
                f_temp*=MAX_BRIGHTNESS;
                n_brightness+=(int)f_temp;
                if(n_brightness>MAX_BRIGHTNESS)
                    n_brightness=MAX_BRIGHTNESS;
            }
			//send samples and calculation result to terminal program through UART
			if(ch_hr_valid == 1 && n_heart_rate<120)//**/ ch_hr_valid == 1 && ch_spo2_valid ==1 && n_heart_rate<120 && n_sp02<101
			{
				dis_hr = n_heart_rate;
				dis_spo2 = n_sp02;
			}
			else
			{
				dis_hr = 0;
				dis_spo2 = 0;
			}

		}
        // for(i=0;i<500;i++){
		// 	printf("0x%02x,",aun_ir_buffer[i]);  
		// }
		// printf("\r\n");  
		// printf("--------0-0-----\r\n");
        // for(i=0;i<500;i++){
		// 	printf("0x%02x,",aun_red_buffer[i]);  
		// }
		// printf("\r\n");  
		// printf("--------0-0-----\r\n");
        maxim_heart_rate_and_oxygen_saturation(aun_ir_buffer, n_ir_buffer_length, aun_red_buffer, &n_sp02, &ch_spo2_valid, &n_heart_rate, &ch_hr_valid);
        printf("HR=%i, ", n_heart_rate); 
        printf("HRvalid=%i, ", ch_hr_valid);
        printf("SpO2=%i, ", n_sp02);
        printf("SPO2Valid=%i\r\n", ch_spo2_valid);
        //HRvalid=0时HR=-999,HRvalid=1时HR数值正常。SPO2Valid=0时SpO2=-999，SPO2Valid=1时SpO2数值正常。

        sleep(1);
		// //显示刷新
		// LED0=0;
		// if(dis_hr == 0 && dis_spo2 == 0)  //**dis_hr == 0 && dis_spo2 == 0
		// {
		// 	sprintf((char *)str,"HR:--- SpO2:--- ");//**HR:--- SpO2:--- 
		// }
		// else{
		// 	sprintf((char *)str,"HR:%3d SpO2:%3d ",dis_hr,dis_spo2);//**HR:%3d SpO2:%3d 
		// }
		// OLED_ShowString(0,0,str,16);
		// OLED_Fill(0,23,127,63,0);
		// //红光在上，红外在下
		// dis_DrawCurve(aun_red_buffer,20);
		// dis_DrawCurve(aun_ir_buffer,0);
		// OLED_Refresh_Gram();//更新显示到OLED


        printf("+++***@@@ n_sp02 is %d,n_heart_rate is %d\r\n", n_sp02,n_heart_rate);
        //printf("+++***@@@ sp02 is %d,heartRate is %d\r\n", sp02,heartRate);
        //printf("+++***@@@ threshold is %f\r\n",threshold);

        if (n_heart_rate > 100) {
        //if (n_heart_rate > threshold) {
            cmdBeepStatus = ON;
            printf("cmdBeepStatusON is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);
            LedSafeStatusSet(OFF);
            LedWarnStatusSet(ON);
        } else {
            cmdBeepStatus = OFF;
            printf("cmdBeepStatusOFF is %d\r\n",cmdBeepStatus);
            BeepStatusSet(cmdBeepStatus);
            LedSafeStatusSet(ON);
            LedWarnStatusSet(OFF);
        }

        printf("cmdBeepStatus is %d\r\n",cmdBeepStatus);
        //printf("threshold is %d\r\n",threshold);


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



