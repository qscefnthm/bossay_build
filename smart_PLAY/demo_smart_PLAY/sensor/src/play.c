/*
 * Copyright (c) 2020 Nanjing Xiaoxiongpai Intelligent Technology Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "play.h"
#include <stdio.h>
#include <string.h>

#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_pwm.h"
#include "iot_uart.h"


#define WIFI_IOT_UART_IDX_1 1


/***************************************************************
 * 函数名称: BoardInit
 * 说    明: 初始化扩展板
 * 参    数: 无
 * 返 回 值: 无
 ***************************************************************/
void BoardInit(void)
{
    uint32_t ret;

    IotUartAttribute uart_attr = {

        // baud_rate: 9600
        .baudRate = 9600,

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
}



// int PLAYControl(char* cmdData)
// {
//     printf("***************cmdData is %s\r\n",cmdData);
//     if((strcmp(cmdData,"PLAY"))==0){
//         //*cmdPLAY="A2\r\n";
//         IoTUartWrite(WIFI_IOT_UART_IDX_1, "A2\r\n", 4);
//         return 0;
//     }
//     else if((strcmp(cmdData,"PAUSE"))==0){
//         IoTUartWrite(WIFI_IOT_UART_IDX_1, "A3\r\n", 4);
//         return 0;
//     }
//     else if((strcmp(cmdData,"LASTSong"))==0){
//         IoTUartWrite(WIFI_IOT_UART_IDX_1, "A5\r\n", 4);
//         return 0;
//     }
//     else if((strcmp(cmdData,"NEXTSong"))==0){
//         IoTUartWrite(WIFI_IOT_UART_IDX_1, "A6\r\n", 4);
//         return 0;
//     }
//     else if((strcmp(cmdData,"Volume_UP"))==0){
//         IoTUartWrite(WIFI_IOT_UART_IDX_1, "B0\r\n", 4);
//         return 0;
//     }
//     else if((strcmp(cmdData,"Volume_DOWN"))==0){
//         IoTUartWrite(WIFI_IOT_UART_IDX_1, "B1\r\n", 4);
//         return 0;
//     }
// }



int PLAYControl(char* cmdData)
{
    printf("*************cmdData is %s\r\n",cmdData);
    if(cmdData != NULL)
    {
        if(strlen(cmdData) == 0){
            printf("@@@###$$$*** strlen(cmdData) == 0\r\n");
        }else{
            if((strcmp(cmdData,"PLAY"))==0){
            //*cmdPLAY="A2\r\n";
                IoTUartWrite(WIFI_IOT_UART_IDX_1, "A2\r\n", 5);
                return 0;
            }
            else if((strcmp(cmdData,"PAUSE"))==0){
                IoTUartWrite(WIFI_IOT_UART_IDX_1, "A3\r\n", 5);
                return 0;
            }
            else if((strcmp(cmdData,"LASTSong"))==0){
                IoTUartWrite(WIFI_IOT_UART_IDX_1, "A5\r\n", 5);
                return 0;
            }
            else if((strcmp(cmdData,"NEXTSong"))==0){
                IoTUartWrite(WIFI_IOT_UART_IDX_1, "A6\r\n", 5);
                return 0;
            }
            else if((strcmp(cmdData,"Volume_UP"))==0){
                IoTUartWrite(WIFI_IOT_UART_IDX_1, "B0\r\n", 5);
                return 0;
            }
            else if((strcmp(cmdData,"Volume_DOWN"))==0){
                IoTUartWrite(WIFI_IOT_UART_IDX_1, "B1\r\n", 5);
                return 0;
            }
        }        
    }else{
        printf("@@@###$$$*** cmdData == NULL\r\n");
    }

    //IoTUartWrite(WIFI_IOT_UART_IDX_1, *cmdData, sizeof(*cmdData));

}



// void PLAYControl(string* cmdData)
// {
//     //通过串口1接收数据
//     switch(*cmdData){
//         // case play:
//         // IoTUartWrite(WIFI_IOT_UART_IDX_1, "A2\r\n", 4);
//         // break;
//         // case pause;
//         // IoTUartWrite(WIFI_IOT_UART_IDX_1, "A3\r\n", 4);
//         case "PLAY":
//                 IoTUartWrite(WIFI_IOT_UART_IDX_1, "A2\r\n", 4);
//                 break;
//         case "PAUSE":
//                 IoTUartWrite(WIFI_IOT_UART_IDX_1, "A3\r\n", 4);
//                 break;
//         case "LASTSong":
//                 IoTUartWrite(WIFI_IOT_UART_IDX_1, "A5\r\n", 4);
//                 break;
//         case "NEXTSong":
//                 IoTUartWrite(WIFI_IOT_UART_IDX_1, "A6\r\n", 4);
//                 break;
//         case "Volume_UP":
//                 IoTUartWrite(WIFI_IOT_UART_IDX_1, "B0\r\n", 4);
//                 break;
//         case "Volume_DOWN":
//                 IoTUartWrite(WIFI_IOT_UART_IDX_1, "B1\r\n", 4);
//                 break;
//         default: 
//                 break;     

//     }

// }

    // IoTUartWrite(WIFI_IOT_UART_IDX_1, (string*)PLAYdata, strlen(PLAYdata));
    // IoTUartWrite(WIFI_IOT_UART_IDX_1, (string*)PAUSEdata, strlen(PAUSEdata));
    // IoTUartWrite(WIFI_IOT_UART_IDX_1, (string*)LASTSongdata, strlen(LASTSongdata));
    // IoTUartWrite(WIFI_IOT_UART_IDX_1, (string*)NEXTSongdata, strlen(NEXTSongdata));
    // IoTUartWrite(WIFI_IOT_UART_IDX_1, (string*)Volume_UPdata, strlen(Volume_UPdata));
    // IoTUartWrite(WIFI_IOT_UART_IDX_1, (string*)Volume_DOWNdata, strlen(Volume_DOWNdata));


// static const char* PLAYdata = "A2\r\n";
// static const char* PAUSEdata = "A3\r\n";
// static const char* LASTSongdata = "A5\r\n";
// static const char* NEXTSongdata = "A6\r\n";
// static const char* Volume_UPdata = "B0\r\n";
// static const char* Volume_DOWNdata = "B1\r\n";

/***************************************************************
 * 函数名称: PLAY
 * 说    明: 播放音乐。通信机制是JR6001语音模块作为从机处理，上电默认等待状态，所有播放操作由主机（手动按下对应的按键）发起。
 * 参    数: 无
 * 返 回 值: 无
 ***************************************************************/
// void PLAY(void)
// {
//     //通过串口1接收数据
//     IoTUartWrite(WIFI_IOT_UART_IDX_1, (unsigned char*)PLAYdata, strlen(PLAYdata));
// }

// //PAUSE 暂停
// void PAUSE(void)
// {
//     //通过串口1接收数据
//     IoTUartWrite(WIFI_IOT_UART_IDX_1, (unsigned char*)PAUSEdata, strlen(PAUSEdata));
// }

// //LASTSong  上一曲
// void LASTSong(void)
// {
//     IoTUartWrite(WIFI_IOT_UART_IDX_1, (unsigned char*)LASTSongdata, strlen(LASTSongdata));
// }

// //NEXTSong  下一曲
// void NEXTSong(void)
// {
//     IoTUartWrite(WIFI_IOT_UART_IDX_1, (unsigned char*)NEXTSongdata, strlen(NEXTSongdata));
// }

// //Volume_UP 调高音量
// void Volume_UP(void)
// {
//     IoTUartWrite(WIFI_IOT_UART_IDX_1, (unsigned char*)Volume_UPdata, strlen(Volume_UPdata));
// }

// //Volume_DOWN 调低音量
// void Volume_DOWN(void)
// {
//     IoTUartWrite(WIFI_IOT_UART_IDX_1, (unsigned char*)Volume_DOWNdata, strlen(Volume_DOWNdata));
// }


