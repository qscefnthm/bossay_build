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
#include "hi_pwm.h"
#include "hi_gpio.h"
#include "hi_io.h"
#include "HiSpark_WiFi_IoT_SSL_VER.h"

#define PWM_FREQ 100

void RedLightStatusSet(Status status){
    if (status == ON) {
        hi_gpio_set_ouput_val(HI_GPIO_IDX_9, HI_GPIO_VALUE1); // 设置GPIO输出高电平点亮LED灯
    }

    if (status == OFF) {
        hi_gpio_set_ouput_val(HI_GPIO_IDX_9,HI_GPIO_VALUE0); // 设置GPIO输出低电平点亮LED灯
    }
   
}

void YellowLightStatusSet(Status status){
    if (status == ON) {
        hi_gpio_set_ouput_val(HI_GPIO_IDX_12, HI_GPIO_VALUE1); // 设置GPIO输出高电平点亮LED灯
    }

    if (status == OFF) {
        hi_gpio_set_ouput_val(HI_GPIO_IDX_12,HI_GPIO_VALUE0); // 设置GPIO输出低电平点亮LED灯
    }
}

void GreenLightStatusSet(Status status){
    if (status == ON) {
        hi_gpio_set_ouput_val(HI_GPIO_IDX_11, HI_GPIO_VALUE1); // 设置GPIO输出高电平点亮LED灯
    }

    if (status == OFF) {
        hi_gpio_set_ouput_val(HI_GPIO_IDX_11,HI_GPIO_VALUE0); // 设置GPIO输出低电平点亮LED灯
    }
}

void BeepStatusSet(Status status){
    if (status == ON) {
        hi_gpio_set_ouput_val(HI_GPIO_IDX_10,HI_GPIO_VALUE1); // 设置GPIO输出高电平启动蜂鸣器
    }

    if (status == OFF) {
        hi_gpio_set_ouput_val(HI_GPIO_IDX_10,HI_GPIO_VALUE0); // 设置GPIO输出低电平关闭蜂鸣器
    }
}


void IoT_SSL_VER_Init(void){
    
    hi_gpio_init();

    /*GPIO10 PWM1控制红灯*/
    hi_io_set_func(HI_IO_NAME_GPIO_10, HI_IO_FUNC_GPIO_10_GPIO);
    hi_gpio_set_dir(HI_GPIO_IDX_10, HI_GPIO_DIR_OUT);

    /*GPIO12 GPIO控制黄灯*/
    hi_io_set_func(HI_IO_NAME_GPIO_12, HI_IO_FUNC_GPIO_12_GPIO);
    hi_gpio_set_dir(HI_GPIO_IDX_12, HI_GPIO_DIR_OUT);

    /*GPIO11 GPIO控制绿灯*/
    hi_io_set_func(HI_IO_NAME_GPIO_11, HI_IO_FUNC_GPIO_11_GPIO);
    hi_gpio_set_dir(HI_GPIO_IDX_11, HI_GPIO_DIR_OUT);

    /*GPIO09 GPIO控制蜂鸣器*/
    hi_io_set_func(HI_IO_NAME_GPIO_9, HI_IO_FUNC_GPIO_9_GPIO);
    hi_gpio_set_dir(HI_IO_NAME_GPIO_9, HI_GPIO_DIR_OUT);

    RedLightStatusSet(OFF);
    GreenLightStatusSet(OFF);
    YellowLightStatusSet(OFF);
}
