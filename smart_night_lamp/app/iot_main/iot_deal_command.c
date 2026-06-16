/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <cmsis_os2.h>
#include <unistd.h> 
#include "lwip/sockets.h"
#include "HiSpark_WiFi_IoT_DCL_VER.h"
#include "oled_ssd1306.h"

extern int new_fd,sock_fd,is_accepted;
extern osMutexId_t g_mutexId;
int light_status = 0;
char recvbuf[512];
int set_time;


/**************************************************
 * 任务：deal_command_task
 * 命令处理任务
 * ***********************************************/
int deal_command_task(void)
{
    osMutexAcquire(g_mutexId, osWaitForever);
    OledInit();
    OledFillScreen(0);

    char temp[32] = {0};
    //客户端地址信息
	struct sockaddr_in client_sock;
	int sin_size;
    while (1)
    {
        
        printf("start accept\n");
        //显示初始化
        memset(temp,0,sizeof(temp));
        snprintf(temp,sizeof(temp),"LIGHT_STATUS");
        OledShowString(0,0,temp,1);


        //调用accept函数从队列中
        sin_size = sizeof(struct sockaddr_in);

        if ((new_fd = accept(sock_fd, (struct sockaddr *)&client_sock, (socklen_t *)&sin_size)) == -1)
        {
            perror("accept");
        }
        printf("accept succeed\n");
        is_accepted = 1;
    while (1)
     {
        bzero(recvbuf, sizeof(recvbuf));
        //接收数据,并根据命令对相应的设备执行控制命令
         if (recv(new_fd, recvbuf, sizeof(recvbuf), 0) < 0)
        {
                 memset(temp,0,sizeof(temp));
                snprintf(temp,sizeof(temp),"recv error");
                OledShowString(50,4,temp,1);
                printf("recv error\n");
                close(new_fd);
                is_accepted = 0;
                break;
        }
                else
            {
                if (NULL != strstr(recvbuf, "Red_Light"))
                {
                    //开启灯
                    if (NULL != strstr(recvbuf, "ON"))
                    {
                        memset(temp,0,sizeof(temp));
                        snprintf(temp,sizeof(temp),"Red_Light:ON");
                        OledShowString(0,2,temp,1);
                        RedLightStatusSet(ON);
                        light_status = 1;
                        printf("Red_Light On!\n");
                    }
                    //关闭灯
                else if (NULL != strstr(recvbuf, "OFF"))
                    {
                        memset(temp,0,sizeof(temp));
                        snprintf(temp,sizeof(temp),"Red_Light:OFF");
                        OledShowString(0,2,temp,1);
                        RedLightStatusSet(OFF);
                        light_status = 0;
                        printf("Red_Light Off!\n");
                    }
                }
                if (NULL != strstr(recvbuf, "Green_Light"))
                {
                    //开启灯
                    if (NULL != strstr(recvbuf, "ON"))
                    {
                        memset(temp,0,sizeof(temp));
                        snprintf(temp,sizeof(temp),"Green_Light:ON");
                        OledShowString(0,2,temp,1);
                        GreenLightStatusSet(ON);
                        light_status = 1;
                        printf("Green_Light On!\n");

                    }
                    //关闭灯
                    else if (NULL != strstr(recvbuf, "OFF"))
                    {
                        memset(temp,0,sizeof(temp));
                        snprintf(temp,sizeof(temp),"Green_Light:OFF");
                        OledShowString(0,2,temp,1);
                        GreenLightStatusSet(OFF);
                        light_status = 0;
                        printf("Green_Light Off!\n");
                    }
                } 
                if (NULL != strstr(recvbuf, "Blue_Light"))
                {
                    //开启灯
                    if (NULL != strstr(recvbuf, "ON"))
                    {
                        memset(temp,0,sizeof(temp));
                        snprintf(temp,sizeof(temp),"Blue_Light:ON");
                        OledShowString(0,2,temp,1);
                        BlueLightStatusSet(ON);
                        light_status = 1;
                        printf("Blue_Light On!\n");

                    }
                    //关闭灯
                    else if (NULL != strstr(recvbuf, "OFF"))
                    {
                        memset(temp,0,sizeof(temp));
                        snprintf(temp,sizeof(temp),"Blue_Light:OFF");
                        OledShowString(0,2,temp,1);
                        BlueLightStatusSet(OFF);
                        light_status = 0;
                        printf("Blue_Light Off!\n");
                    }
                } 
            } 
        }
    }
    osMutexRelease(g_mutexId);
}
