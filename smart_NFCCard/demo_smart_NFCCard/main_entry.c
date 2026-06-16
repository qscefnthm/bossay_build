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
#include "pn532_hi3861.h"
#include "pn532.h"
#include "OLED_I2C.h"

#define CONFIG_TASK_MAIN_STACKSIZE 0x2000
#define CONFIG_TASK_MAIN_PRIOR 25

#define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
#define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
#define CLOUD_DEVICE_ID "63809142e0dd6929d6d9ffad_NFCCard166"   // user need to change it according to the device id in cloud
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

typedef unsigned char   UChar;
UChar HexToAscii(UChar c){
	if(c > 9){
		return (c+55);     // 16进制 0A 对应的ascii 'A'，两者相差55  -- 可以比照ascii表理解
	}else{
		return (c+48);     // 16进制 01 对应的ascii '1'  两者相差48  -- 可以比照ascii表理解
	}
}

// static UChar hexData[4];
// int nfcmain(){
// 	UChar temp;
// 	UChar data[32] = {0};
// 	for(int i = 0; i < sizeof(hexData); i++){
// 		temp = hexData[i] & 0xf0;   // 取16进制数高位放到 HexToAscii 函数中转成字符
// 		*(data + i*3) = HexToAscii(temp >> 4);
// 		temp = hexData[i] & 0x0f;   // 取16进制数低位放到 HexToAscii 函数中转成字符
// 		*(data + i*3 + 1) = HexToAscii(temp);
// 		*(data + i*3 + 2) = ' ';  // 添加空格进行区分
// 	}
// 	printf("string is %s.\n",data);
// 	//return 0;
// }
//新增结束


void IotMainTaskEntry(void* argument)
{
    //unsigned char ReadNFCDate[200];
    uint8_t ReadNFCDate[4];     //换成char类型、输出的数据不准确         
    uint8_t ReadNFCDate2[4];

    UChar hexData[4];
    UChar temp;
	UChar NFCReadData[32] = {0};
  	
    uint8_t buff[255];
    uint8_t uid[MIFARE_UID_MAX_LENGTH];    //读取的是Mifare Classic 卡（随附的蓝色水滴形卡片,S50的钥匙卡）。读取的卡片内容例如：a0 02 af 22
    int32_t uid_len = 0;
    PN532 pn532;
    
    BoardInit();
    osDelay(100);         

    initKey(keycallback);
    IOT_ScheduleInit();
    BOARD_InitWifi();
    osDelay(300);
    NanWifiConnect(keyStatus);
    cloud_CloudInit(CLOUD_DEVICE_ID,CLOUD_DEVICE_PWD,CONFIG_CLOUD_DEFAULT_SERVERIP,CONFIG_CLOUD_DEFAULT_SERVERPORT);

    
    PN532_I2C_Init(&pn532);
    PN532_GetFirmwareVersion(&pn532, buff);
    if (PN532_GetFirmwareVersion(&pn532, buff) == PN532_STATUS_OK) {
        printf("Found PN532 with firmware version: %d.%d\r\n", buff[1], buff[2]);
    } else {
        //return -1;
        printf("PN532_GetFirmwareVersion(&pn532, buff) == PN532_STATUS_ERROR\r\n");
    }
    PN532_SamConfiguration(&pn532);
    printf("Waiting for RFID/NFC card...\r\n");



    Cloud_Servic* service = cloud_createService("NFCCardDetection",NULL); 
    cloud_createAndAppendProprety(service,"ReadDate",IOT_PROFILE_KEY_DATATYPE_STRING,(void*)&NFCReadData);     //IOT_PROFILE_KEY_DATATYPE_STRING
    // cloud_createAndAppendProprety(service,"PLAYStatus",IOT_PROFILE_KEY_DATATYPE_INT,(void*)&cmdPLAYStatus);
   

    // CmdNode* cmdPLAYStatusCtrl = cloud_createCmd("SetPLAYStatus");
    // CmdParam* paraPLAYStatus = cloud_createAndAppendPara(cmdPLAYStatusCtrl,"PLAYStatus",Cloud_String,cmdPLAYStatusCallback);
    // printf("******&&*******%s,%s********\r\n",*cmdPLAYStatusCtrl,*paraPLAYStatus);

    printf("=================================================\r\n");
    printf("************* smart_NFCCard_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {
       
        printf("start RFID/NFC card ***$$$###$$$$$\r\n");

        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
        // Check if a card is available to read
        uid_len = PN532_ReadPassiveTarget(&pn532, uid, PN532_MIFARE_ISO14443A, 1000);
        if (uid_len == PN532_STATUS_ERROR) {      //No card found;More than one card detected;Found card with unexpectedly long UID.return PN532_STATUS_ERROR.
            printf("PN532 Read Passive Target Fail\r\n");

            //NFCReadData[32] = NULL;

        } else {
            printf("Found card with UID: ");
            for (uint8_t i = 0; i < uid_len; i++) {
                printf("%02x ", uid[i]);
            }
            printf("\r\n");

            memcpy(ReadNFCDate,uid,sizeof(ReadNFCDate));

            printf("ReadNFCDate: ");
            for (uint8_t j = 0; j < sizeof(ReadNFCDate); j++) {
                printf("%02x ", ReadNFCDate[j]);
            }
            printf("\r\n");


            // printf("ReadNFCDate2: ");
            // for (int m = 0; m < 4; m++) {
            //     ReadNFCDate2[m]=ReadNFCDate[3-m];
            //     printf("%02x ", ReadNFCDate2[m]);
            // }
            // printf("\r\n");

            memcpy(hexData,ReadNFCDate,sizeof(hexData));
            for(int i = 0; i < sizeof(hexData); i++){
		        temp = hexData[i] & 0xf0;   // 取16进制数高位放到 HexToAscii 函数中转成字符
		        *(NFCReadData + i*3) = HexToAscii(temp >> 4);
		        temp = hexData[i] & 0x0f;   // 取16进制数低位放到 HexToAscii 函数中转成字符
		        *(NFCReadData + i*3 + 1) = HexToAscii(temp);
		        *(NFCReadData + i*3 + 2) = ' ';  // 添加空格进行区分
	        }
            printf("NFCReadData string is %s\n",NFCReadData);
            
            osDelay(100);
            cloud_uploadService(service);

        }
        
        printf("end RFID/NFC card ***$$$###@@@@\r\n");  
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



