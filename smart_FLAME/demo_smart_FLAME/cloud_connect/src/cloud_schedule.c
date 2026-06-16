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

#include "cloud_schedule.h"
#include "iot_demo_def.h"
#include "ohos_init.h"
#include <time.h>
#include <stdbool.h>
#include "iot_sntp.h"


#define TIMER_PERIOD 1      // [s]
#define SCHEDULE_TASK_SIZE 1024*6
#define SCHEDULE_TASK_PRIOR 25
#define CONFIG_LOCAL_TIMEZONE  8
#define ONE_MINUITE_SECONDS 60
#define ONE_HOUR_SECONDS 3600
#define ONE_DAY_SECOND_SECONDS 86400
#define SNTP_TIME_YEAR_OFFSET 1900
#define CONFIG_TASK_SCHEDULE_SIZE 0x1000
#define CONFIG_TASK_SCHEDULE_PRIOR 31


static time_t currentTime = 0;
static osTimerId_t osTimer_ID;
static ScheduleCtrl_t scheduleFirstNode = {
    .nxt = NULL,
};
static int oneHourSeconds = TIMER_PERIOD * 3600;
static int quarterMinuSeconds = TIMER_PERIOD * 15;

/**
 * @description: Bind the schedule to the command which is defined in cloud communicate
 * @param {ScheduleCtrl_t*} schedule
 * @param {CmdNode*} cmd
 * @param {char*} name
 * @param {ValueType} type
 * @param {cmdFuncCallback} func
 * @return {*}
 */
void bindingScheduleToCmd(ScheduleCtrl_t* schedule,CmdNode* cmd,const char* name,ValueType type,cmdFuncCallback func)
{
    CmdParam* para = &schedule->ctrl;
    strcpy(para->name,name);
    para->nxt = NULL;
    para->func = func;
    para->type = type;

    if(cmd->params == NULL){
        cmd->params = para;
        return para;
    }

    CmdParam* pTemp = cmd->params;
    while (pTemp->nxt != NULL){
        pTemp = pTemp->nxt;
    }
    pTemp->nxt = para;
    return para;
}

/**
 * @description: Get current time by sntp and up sync the local time
 * @param {*}
 * @return {*}
 */
TIME getAndUpdateCurrentTm()
{
    TIME time;
    if(SntpGetRtcTime(CONFIG_LOCAL_TIMEZONE, &time) != 0){
        RaiseLog(LOG_LEVEL_DEBUG,"Sync the time failed!");
                return *localtime(&currentTime);
    }
    currentTime = mktime(&time);
    return time;
}
/**
 * @description: Get start seconds in one day  interval: (0,86400)
 * @param {ScheduleCtrl_t*} schedule
 * @return {*}
 */
uint32_t getStartSecondsInDay(const ScheduleCtrl_t* schedule)
{
    return schedule->startHour * ONE_HOUR_SECONDS + schedule->startMinute * ONE_MINUITE_SECONDS + schedule->startSeconds;
}

/**
 * @description: Get end seconds in one day  interval: (0,86400)
 * @param {ScheduleCtrl_t*} schedule
 * @return {*}
 */
uint32_t getEndSecondsInDay(const ScheduleCtrl_t* schedule)
{
    return getStartSecondsInDay(schedule) + schedule->duration;
}


/**
 * @description: determine whether current time is in the time period of schedule
 * @param {ScheduleCtrl_t*} schedule
 * @return {*}
 */
bool isTimeToStartSchedule(const ScheduleCtrl_t* schedule)
{
    TIME ctime = getAndUpdateCurrentTm();
    uint8_t days = schedule->Days;

    uint8_t cday = ctime.tm_wday;
    uint8_t chour = ctime.tm_hour;
    uint8_t cmin = ctime.tm_min;
    uint8_t csec = ctime.tm_sec;
    RaiseLog(LOG_LEVEL_INFO,"%d%d%d%d",cday,chour,cmin,csec);
    uint32_t currentSecondInday = chour*ONE_HOUR_SECONDS + cmin*ONE_MINUITE_SECONDS + csec;
    //gdtr_TODO: check the format of tm_wday and change it
    if((days >> (cday)) & 0x01){ // today is in schedule
        if(currentSecondInday >= getStartSecondsInDay(schedule) &&\
         currentSecondInday <= getEndSecondsInDay(schedule)){
             RaiseLog(LOG_LEVEL_INFO,"is execute time of schedule");
             return true;
         }
    }
    RaiseLog(LOG_LEVEL_INFO," is not execute time of schedule");
    return false;
}

/**
 * @description: The local timer callback every a quarter minuite
 * @param {void*} argument
 * @return {*}
 */
void scheduleTimeCallback(void* argument)
{
    currentTime++;
    quarterMinuSeconds -= TIMER_PERIOD;
}

void scheduleThreadCallback(void* arguement)
{
    for(;;)
    {
        if(quarterMinuSeconds <= 0){
            ScheduleCtrl_t* ptr = scheduleFirstNode.nxt;
            FuncValue_t value;
            RaiseLog(LOG_LEVEL_INFO,"---------------------");
            while (ptr != NULL)
            {
                if(isTimeToStartSchedule(ptr)){
                    RaiseLog(LOG_LEVEL_INFO,"Start the schedule%s",ptr->id);
                    value.type = ptr->ctrl.param->type;
                    value.value = ptr->ctrl.value;
                    ptr->ctrl.param->func(value);
                }        
                ptr = ptr->nxt;
            }
            quarterMinuSeconds = 15*TIMER_PERIOD;
        }
        osDelay(40);
    }
}

/**
 * @description: Schedule initilize function
 * @param {ScheduleCtrl_t*} schedule
 * @return {*}
 */
void ScheduleInit()
{
    int ret;
    TIME time;
    SntpGetRtcTime(CONFIG_LOCAL_TIMEZONE, &time);
    if(ret != 0){
        RaiseLog(LOG_LEVEL_DEBUG,"Get Simple Network Time Protocol failed!");
        return;
    }
    currentTime = mktime(&time);
    
    RaiseLog(LOG_LEVEL_DEBUG,"Current time is:%d",currentTime);
    RaiseLog(LOG_LEVEL_INFO,"%4d.%2d.%2d %2d:%2d:%2d",time.tm_yday + SNTP_TIME_YEAR_OFFSET,time.tm_mon,time.tm_mday,\
                time.tm_hour,time.tm_min,time.tm_sec);
    osTimerAttr_t attr_timer;
    attr_timer.name = "scheduleTimer";
    attr_timer.cb_mem = NULL;
    attr_timer.cb_size = NULL;
    osTimer_ID = osTimerNew(scheduleTimeCallback,osTimerPeriodic,NULL,&attr_timer);
    osTimerStart(osTimer_ID,TIMER_PERIOD * 100);

    osThreadAttr_t attr_thread;
    attr_thread.attr_bits = 0U;
    attr_thread.cb_mem = NULL;
    attr_thread.cb_size = 0U;
    attr_thread.stack_mem = NULL;
    attr_thread.stack_size = CONFIG_TASK_SCHEDULE_SIZE;
    attr_thread.priority = CONFIG_TASK_SCHEDULE_PRIOR;
    attr_thread.name = "IoTMain";
    (void) osThreadNew((osThreadFunc_t)scheduleThreadCallback, NULL, (const osThreadAttr_t *)&attr_thread);

    return;
}

/**
 * @description: Create one schedule and put it to the scheduleFirstNode static variable which defined in this file
 * @param {*}
 * @return {*}
 */
ScheduleCtrl_t* cloud_createSchedule(char* id,uint8_t wdays,uint8_t start_hour,uint8_t start_min,\
                                    uint8_t start_sec,uint16_t dur, CmdControl ctrl)
{
    if(start_hour > 24 || start_min > 60 || start_sec > 60 || dur > 1440){
        RaiseLog(LOG_LEVEL_DEBUG,"Wrong format of schedule");
        return NULL;
    }

    ScheduleCtrl_t* schedule = malloc(sizeof(ScheduleCtrl_t));
    if(schedule == NULL){
        RaiseLog(LOG_LEVEL_ERR,"Malloc Schedule failed!");
        return schedule;
    }
    
    strcpy(schedule->id,id);
    schedule->ctrl = ctrl;
    schedule->Days  = wdays;
    schedule->startHour = start_hour;
    schedule->startMinute = start_min;
    schedule->startSeconds = start_sec;
    schedule->duration = dur;
    schedule->nxt = NULL;

    ScheduleCtrl_t* ptr = &scheduleFirstNode;
    while (ptr->nxt != NULL){
        ptr = ptr->nxt;
    }
    ptr->nxt = schedule;
    return schedule;
}

/**
 * @description: Delete the schedule
 * @param {char*} id
 * @return {*}
 */
int cloud_deleteScheduleByID(const char* id)
{
    ScheduleCtrl_t* ptr = &scheduleFirstNode;
    ScheduleCtrl_t* temp;
    while (ptr->nxt != NULL)
    { 
        temp = ptr->nxt;
        if(strcmp(temp->id,id) == 0){
            ptr = temp->nxt;
            free(temp);
            return 0;
        }
        ptr = ptr->nxt;
    }
    RaiseLog(LOG_LEVEL_DEBUG,"No %s in the schedule list",id);
    return -1;
}

/**
 * @description: update the schedule
 * @param {*}
 * @return {*}
 */
int cloud_updateSchedule(char* id,uint8_t wdays,uint8_t start_hour,uint8_t start_min,\
                                    uint8_t start_sec,uint16_t dur)
{
    ScheduleCtrl_t* ptr = scheduleFirstNode.nxt;
    while (ptr != NULL)
    {
        if(strcmp(ptr->id,id) == 0){
            ptr->Days = wdays;
            ptr->startHour = start_hour;
            ptr->startMinute = start_min;
            ptr->startSeconds = start_sec;
            ptr->duration = dur;
            return 0;
        }
        ptr = ptr->nxt;
    }
    RaiseLog(LOG_LEVEL_DEBUG,"No %s in the schedule list",id);
    return -1;
}






