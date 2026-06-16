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

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include "cmsis_os2.h"
#include "hi_adc.h"
#include "hi_io.h"
#include "iot_gpio.h"
#include "HiSpark_WiFi_IoT_DCL_VER.h"

#define ADC_CHANNEL_3 3
#define ADC_CHANNEL_4 4
#define GPIO_IDX_9 9

#define GPIO_IDX_11 11
#define GPIO_IDX_12 12
#define ADC_VREF_VOL 1.8
#define ADC_COEFFICIENT 4
#define ADC_RATIO 4096
#define HUMAN_CHECK_LEVEL 1800



void RedLightStatusSet(Status status){
    if (status == ON) {
        IoTGpioSetOutputVal(GPIO_IDX_9, IOT_GPIO_VALUE1); // 设置GPIO输出高电平点亮LED灯
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(GPIO_IDX_9,IOT_GPIO_VALUE0); // 设置GPIO输出低电平点亮LED灯
    }
}

void GreenLightStatusSet(Status status){
    if (status == ON) {
        IoTGpioSetOutputVal(GPIO_IDX_11, IOT_GPIO_VALUE1); // 设置GPIO输出高电平点亮LED灯
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(GPIO_IDX_11,IOT_GPIO_VALUE0); // 设置GPIO输出低电平点亮LED灯
    }
}

void BlueLightStatusSet(Status status){
    if (status == ON) {
        IoTGpioSetOutputVal(GPIO_IDX_12, IOT_GPIO_VALUE1); // 设置GPIO输出高电平点亮LED灯
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(GPIO_IDX_12,IOT_GPIO_VALUE0); // 设置GPIO输出低电平点亮LED灯
    }
}

int PHO_RES_CHECK(void){
    unsigned short data = 0;
    hi_adc_read(HI_ADC_CHANNEL_4, &data, HI_ADC_EQU_MODEL_8, HI_ADC_CUR_BAIS_DEFAULT, 0xff);
    if(data > HUMAN_CHECK_LEVEL){
        return 0;
    } else {
        return 1;
    }
}

int REL_CHECK(void){
    unsigned short data = 0;
    hi_adc_read(HI_ADC_CHANNEL_3, &data, HI_ADC_EQU_MODEL_8, HI_ADC_CUR_BAIS_DEFAULT, 0xff);
    if(data > HUMAN_CHECK_LEVEL){
        return 0;
    } else {
        return 1;
    }
}

void IoT_DCL_VER_Init(void){
    
    /*GPIO10 GPIO控制红灯*/
    IoTGpioDeinit(GPIO_IDX_9);
    hi_io_set_func(HI_IO_NAME_GPIO_9, HI_IO_FUNC_GPIO_9_GPIO);
    IoTGpioSetDir(GPIO_IDX_9, IOT_GPIO_DIR_OUT);

    /*GPIO12 GPIO控制蓝灯*/
    IoTGpioDeinit(GPIO_IDX_11);
    hi_io_set_func(HI_IO_NAME_GPIO_12, HI_IO_FUNC_GPIO_12_GPIO);
    IoTGpioSetDir(GPIO_IDX_11, IOT_GPIO_DIR_OUT);

    /*GPIO11 GPIO控制绿灯*/
    IoTGpioDeinit(GPIO_IDX_12);
    hi_io_set_func(HI_IO_NAME_GPIO_11, HI_IO_FUNC_GPIO_11_GPIO);
    IoTGpioSetDir(GPIO_IDX_12, IOT_GPIO_DIR_OUT);


    RedLightStatusSet(OFF);
    BlueLightStatusSet(OFF);
    GreenLightStatusSet(OFF);
}
