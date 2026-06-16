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



#include "iot_boardled.h"
#include "iot_boardbutton.h"
#include "iot_wifi.h"

#include "iot_sntp.h"
#include "ohos_init.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <cmsis_os2.h>
#include <stdbool.h>

#include "iot_schedule.h"
#include "pn532_hi3861.h"
#include "pn532.h"



void EntryMain()
{
    unsigned char NFCDate[200];
    
    uint8_t buff[255];
    uint8_t uid[MIFARE_UID_MAX_LENGTH];
    int32_t uid_len = 0;
    PN532 pn532;
    
    //BoardInit();
    //osDelay(100);         

    
    // PN532_I2C_Init(&pn532);
    printf("Hello!\r\n");

    // PN532_text();
    // PN532_UART_Wakeup();
    // PN532_UART_Wakeup2();
    // PN532_UART_Wakeup3();
    // PN532_UART_Wakeup4();

    // rfid_activity();
    // find_card();
    // printf("end ***$$$###@@@@\r\n");






    // PN532_UART_Init(&pn532);
    PN532_Init(&pn532);
    //PN532_GetFirmwareVersion(&pn532, buff);
    if (PN532_GetFirmwareVersion(&pn532, buff) == PN532_STATUS_OK) {
        printf("Found PN532 with firmware version: %d.%d\r\n", buff[1], buff[2]);
    } else {
        // return -1;
        printf("PN532_GetFirmwareVersion(&pn532, buff) == PN532_STATUS_ERROR\r\n");
    }
    PN532_SamConfiguration(&pn532);
    printf("Waiting for RFID/NFC card...\r\n");



    printf("=================================================\r\n");
    printf("************* smart_NFCCard_example ***********\r\n");
    printf("=================================================\r\n");
    for(;;)
    {

        printf("start ***$$$###$$$$$\r\n");

        //PN532_text();

        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
        //Check if a card is available to read

        //uid_len = PN532_ReadPassiveTarget(&pn532, uid, PN532_MIFARE_ISO14443A, 1000);
        uid_len = PN532_ReadPassiveTarget(&pn532, uid, PN532_MIFARE_ISO14443A);
        if (uid_len == PN532_STATUS_ERROR) {
            printf("PN532 Read Passive Target Fail");
        } else {
            printf("Found card with UID: ");
            for (uint8_t i = 0; i < uid_len; i++) {
                printf("%02x ", uid[i]);
            }
            printf("\r\n");
        }

        printf("end ***$$$###@@@@\r\n");  

        osDelay(100);

    }

}


// static void EntryMain(void)
// {
//     osThreadAttr_t attr;
//     RaiseLog(LOG_LEVEL_INFO, "DATA:%s Time:%s \r\n", __FUNCTION__, __DATE__, __TIME__);
//     // Create the IoT Main task
//     attr.attr_bits = 0U;
//     attr.cb_mem = NULL;
//     attr.cb_size = 0U;
//     attr.stack_mem = NULL;
//     attr.stack_size = CONFIG_TASK_MAIN_STACKSIZE;
//     attr.priority = CONFIG_TASK_MAIN_PRIOR;
//     attr.name = "IoTMain";
//     (void) osThreadNew((osThreadFunc_t)IotMainTaskEntry, NULL, (const osThreadAttr_t *)&attr);

//     return;
// }
APP_FEATURE_INIT(EntryMain);



