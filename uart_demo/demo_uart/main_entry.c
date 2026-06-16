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
#include "iot_uart.h"

#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"


// #define CONFIG_TASK_MAIN_STACKSIZE 0x2000
// #define CONFIG_TASK_MAIN_PRIOR 25

// #define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
// #define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
// #define CLOUD_DEVICE_ID "638092ede0dd6929d6da000b_Logistics11"   // user need to change it according to the device id in cloud
// #define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud


// #define NFC_DEVICE_ID_LEN 50
// #define NFC_DEVICE_PWD_LEN 50

// typedef struct{
//     char* nfc_dev_id[NFC_DEVICE_ID_LEN];
//     char* nfc_dev_pwd[NFC_DEVICE_PWD_LEN];
//     osTimerId_t timeID;
// }AppCtrl_t;


// static bool keyStatus = false;
// void keycallback(char* arg){
//     keyStatus = true;
//     return;
// }


#define UART_TASK_STACK_SIZE 1024 * 8
#define UART_TASK_PRIO 25
#define UART_BUFF_SIZE 1000

static const char *data = "Hello, World!\r\n";

#define WIFI_IOT_UART_IDX_1 1


static void UART_Task(void)
{
    uint8_t uart_buff[UART_BUFF_SIZE] = {0};
    uint8_t *uart_buff_ptr = uart_buff;
    uint32_t ret;

    IotUartAttribute uart_attr = {
        // baud_rate: 9600
        // .baudRate = 9600,
        .baudRate = 115200,
        // data_bits: 8bits
        .dataBits = 8,
        .stopBits = 1,
        .parity = 0,
    };

    // Initialize uart driver
    ret = IoTUartInit(WIFI_IOT_UART_IDX_1, &uart_attr);

    if (ret != IOT_SUCCESS) {
        printf("Failed to init uart! Err code = %d\n", ret);
        return;
    }


    //     BoardInit();
//     osDelay(300);

//     initKey(keycallback);
//     IOT_ScheduleInit();
//     BOARD_InitWifi();
//     osDelay(300);


    printf("UART Test Start\n");
    while (1)
    {
        printf("=======================================\r\n");
        printf("*************UART_example**************\r\n");
        printf("=======================================\r\n");

        //通过串口1发送数据
        // IoTUartWrite(WIFI_IOT_UART_IDX_1, (unsigned char *)data, strlen(data));

        //通过串口1接收数据
        IoTUartRead(WIFI_IOT_UART_IDX_1, uart_buff_ptr, UART_BUFF_SIZE);

        printf("Uart1 read data:%s", uart_buff_ptr);
        // printf("Uart1 read data:%d", uart_buff_ptr);
        usleep(1000000);
    }
}


static void UART_ExampleEntry(void)
{

    osThreadAttr_t attr;

    attr.name = "UART_Task";
    attr.attr_bits = 0U;
    attr.cb_mem = NULL;
    attr.cb_size = 0U;
    attr.stack_mem = NULL;
    attr.stack_size = UART_TASK_STACK_SIZE;
    attr.priority = UART_TASK_PRIO;

    if (osThreadNew((osThreadFunc_t)UART_Task, NULL, &attr) == NULL)
    {
        printf("[ADCExample] Falied to create UART_Task!\n");
    }
}

APP_FEATURE_INIT(UART_ExampleEntry);












// #include "iot_cloud.h"
// #include "iot_boardled.h"
// #include "iot_boardbutton.h"
// #include "iot_wifi.h"
// #include "iot_netcfg.h"
// #include "iot_sntp.h"
// #include "ohos_init.h"
// #include <stdio.h>
// #include <string.h>
// #include <ctype.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include <cmsis_os2.h>
// #include <stdbool.h>
// #include "kv_store.h"
// #include "iot_schedule.h"
// #include "network_config_service.h"
// #include "iot_netcfg_nan.h"
// #include "iot_uart.h"

// #include "hi_reset.h"
// //#include "math.h"


// #define CONFIG_TASK_MAIN_STACKSIZE 0x2000
// #define CONFIG_TASK_MAIN_PRIOR 25

// #define CONFIG_CLOUD_DEFAULT_SERVERIP "121.36.42.100"   // Huawei cloud service ip
// #define CONFIG_CLOUD_DEFAULT_SERVERPORT "1883"          // // Huawei cloud service port
// #define CLOUD_DEVICE_ID "638092ede0dd6929d6da000b_Logistics68"   // user need to change it according to the device id in cloud
// #define CLOUD_DEVICE_PWD "12345678"  // user need to change it according to the device pwd in cloud


// #define NFC_DEVICE_ID_LEN 50
// #define NFC_DEVICE_PWD_LEN 50

// typedef struct{
//     char* nfc_dev_id[NFC_DEVICE_ID_LEN];
//     char* nfc_dev_pwd[NFC_DEVICE_PWD_LEN];
//     osTimerId_t timeID;
// }AppCtrl_t;


// static bool keyStatus = false;
// void keycallback(char* arg){
//     keyStatus = true;
//     return;
// }


// void IotMainTaskEntry(void* argument)
// {

//     BoardInit();
//     osDelay(300);

//     initKey(keycallback);
//     IOT_ScheduleInit();
//     BOARD_InitWifi();
//     osDelay(300);
    

//     printf("=================================================\r\n");
//     printf("************* smart_Logistics_example ***********\r\n");

//     for(;;)
//     {
   
//         // IoTUartRead(WIFI_IOT_UART_IDX_1, gps_uart, 1000);  
//         // printf("+++***@@@ GPSLongitude is %f\r\n",GPSLongitude);   //float类型精确到小数点后6位数
//         // printf("+++***@@@ GPSLatitude is %f\r\n",GPSLatitude);

       
//     }

// }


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
// APP_FEATURE_INIT(EntryMain);



