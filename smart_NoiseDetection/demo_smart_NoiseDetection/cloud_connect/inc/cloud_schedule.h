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

#ifndef __CLOUD_SCHEDULE_H__
#define __CLOUD_SCHEDULE_H__

#include "iot_schedule.h"
#include "cloud_communicate.h"

#include <stdbool.h>
#include <time.h>

#define CN_MAX_WEEKDAY 7
#define CN_MAX_SCHID 30


// #define CLOUD_SCHEDULE_MALLOC_EN true
// #if CLOUD_SCHEDULE_MALLOC_EN
#define CLOUD_SCHEDULE_NAME_LEN 15
// #else
// #define CLOUD_SCHEDULE_NAME_LEN 30
// #endif

typedef struct tm TIME;

typedef enum{
    SCHE_UPDATE = 0,
    SCHE_ADD,
    SCHE_DELELTE,
}SheduleUpdateOption;

typedef struct{
    CmdParam* param;
    CmdValue value;
}CmdControl;

typedef struct {
    uint8_t Days;         // the day which has 1001100 format
    uint8_t startHour;   // less than 24
    uint8_t startMinute; // less than 60
    uint8_t startSeconds;
    uint16_t duration;    // less than 1440
    CmdControl ctrl;
    char id[CLOUD_SCHEDULE_NAME_LEN];
    struct ScheduleCtrl_t* nxt;
}ScheduleCtrl_t;




void bindingScheduleToCmd(ScheduleCtrl_t* schedule,CmdNode* cmd,const char* name,ValueType type,cmdFuncCallback func);

void ScheduleInit();

void updataSchedule(ScheduleCtrl_t* shedule,SheduleUpdateOption option);


ScheduleCtrl_t* cloud_createSchedule(char* id,uint8_t wdays,uint8_t start_hour,uint8_t start_min,\
                                    uint8_t start_sec,uint16_t dur, CmdControl ctrl);
int cloud_updateSchedule(char* id,uint8_t wdays,uint8_t start_hour,uint8_t start_min,\
                                    uint8_t start_sec,uint16_t dur);
int cloud_deleteScheduleByID(const char* id);



#endif
