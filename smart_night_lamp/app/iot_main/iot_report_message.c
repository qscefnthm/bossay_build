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


#include <unistd.h> 
#include "cmsis_os2.h"
#include "lwip/sockets.h"
#include "profile_package.h"
#include "HiSpark_WiFi_IoT_DCL_VER.h"

extern int new_fd,sock_fd,light_status;
int is_accepted;
/**************************************************
 * deal_report_msg
 * 处理数据，并使用TCP协议上报数据
 * ***********************************************/
static void deal_report_msg()
{
    char *msg;
    uint8_t ret;
    profile_service_t    service;
    profile_kv_t         light;


    //配置要发送的数据
    service.event_time = NULL;
    service.service_id = "smart_night_lamp";
    service.service_property = &light;
    service.nxt = NULL;

    light.key = "light";
    light.value = light_status?"ON":"OFF";
    light.type = PROFILE_VALUE_STRING;
    light.nxt = NULL;

    //打包数据
    msg = profile_package_propertyreport(&service);
    
    //发送数据
    if(send(new_fd, msg, strlen(msg), 0) < 0)
    {
        printf("send error\n");
        close(new_fd);
    }
    return;
}

/**************************************************
 * 任务：report_message_task
 * 处理拓展板任务
 * ***********************************************/
int report_message_task(void)
{
    struct sockaddr_in client_sock;
    while(1){
        if(PHO_RES_CHECK() == 0){
            if(REL_CHECK() == 0){
                RedLightStatusSet(ON);
                BlueLightStatusSet(ON);
                GreenLightStatusSet(ON);
                osDelay(500);
                RedLightStatusSet(OFF);
                BlueLightStatusSet(OFF);
                GreenLightStatusSet(OFF);
            }
        }

        if(is_accepted == 1){
            deal_report_msg();  
        }
        osDelay(100);
    }
return 0;
}