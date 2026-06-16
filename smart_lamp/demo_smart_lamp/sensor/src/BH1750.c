/*
 * Copyright (c) 2020  Jinan Bosai Network Technology Co., Ltd.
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

#include "BH1750.h"
#include "cmsis_os2.h"
#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_i2c.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


#define WIFI_IOT_IO_FUNC_GPIO_0_I2C1_SDA 6
#define WIFI_IOT_IO_FUNC_GPIO_1_I2C1_SCL 6
#define WIFI_IOT_IO_FUNC_GPIO_7_GPIO 0
#define WIFI_IOT_I2C_IDX_1 1

//新增
#define WIFI_IOT_IO_NAME_GPIO_7 7
#define WIFI_IOT_PWM_PORT_PWM0 0
#define WIFI_IOT_IO_FUNC_GPIO_7_PWM0_OUT 5


/***************************************************************
 * 函数名称: GpioInit
 * 说    明: GPIO初始化
 * 参    数: 无
 * 返 回 值: 无
 ***************************************************************/
static void GpioInit(void)
{
//    IoTGpioInit(7);
//    IoTGpioSetFunc(7, WIFI_IOT_IO_FUNC_GPIO_7_GPIO);
//    IoTGpioSetDir(7, IOT_GPIO_DIR_OUT); //设置GPIO_7为输出模式
    // IoTGpioInit(7);                                      //初始化GPIO_7
    // IoTGpioSetFunc(7, WIFI_IOT_IO_FUNC_GPIO_7_PWM0_OUT); //设置GPIO_7引脚复用功能为PWM
    // IoTGpioSetDir(7, IOT_GPIO_DIR_OUT);                  //设置GPIO_7引脚为输出模式
    // IoTPwmInit(WIFI_IOT_PWM_PORT_PWM0);                                        //初始化PWM2端口
    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_7);                                      //初始化GPIO_7
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_7, WIFI_IOT_IO_FUNC_GPIO_7_PWM0_OUT); //设置GPIO_7引脚复用功能为PWM
    IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_7, IOT_GPIO_DIR_OUT);                  //设置GPIO_7引脚为输出模式
    IoTPwmInit(WIFI_IOT_PWM_PORT_PWM0);                                        //初始化PWM0端口
    printf("GPIO init...\r\n");
    IoTGpioInit(0);
    IoTGpioSetFunc(0, WIFI_IOT_IO_FUNC_GPIO_0_I2C1_SDA); // GPIO_0复用为I2C1_SDA
    IoTGpioInit(1);
    IoTGpioSetFunc(1, WIFI_IOT_IO_FUNC_GPIO_1_I2C1_SCL); // GPIO_1复用为I2C1_SCL
    IoTI2cInit(WIFI_IOT_I2C_IDX_1, 400000);              /* baudrate: 400kbps */
    printf("GPIO init...OK\r\n");

}

//新增
// void PwmLedInit(void)
// {
//     IoTGpioInit(LED_GPIO);
//     IoTGpioSetFunc(LED_GPIO, IOT_GPIO_FUNC_GPIO_7_GPIO);
//     IoTGpioSetDir(LED_GPIO, IOT_GPIO_DIR_OUT); //设置GPIO_7为输出模式

//     IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_2);                                      //初始化GPIO_2
//     IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_2, WIFI_IOT_IO_FUNC_GPIO_2_PWM2_OUT); //设置GPIO_2引脚复用功能为PWM
//     IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_2, IOT_GPIO_DIR_OUT);                  //设置GPIO_2引脚为输出模式
//     IoTPwmInit(WIFI_IOT_PWM_PORT_PWM2);                                        //初始化PWM2端口
//     IoTGpioInit(0);
//    IoTGpioSetFunc(0, WIFI_IOT_IO_FUNC_GPIO_0_I2C1_SDA); // GPIO_0复用为I2C1_SDA
//    IoTGpioInit(1);
//    IoTGpioSetFunc(1, WIFI_IOT_IO_FUNC_GPIO_1_I2C1_SCL); // GPIO_1复用为I2C1_SCL
//    IoTI2cInit(WIFI_IOT_I2C_IDX_1, 400000);              /* baudrate: 400kbps */
// }




/***************************************************************
 * 函数名称: InitBH1750
 * 说    明: 写命令初始化BH1750
 * 参    数: 无
 * 返 回 值: 0 成功; -1 失败
 ***************************************************************/
static int InitBH1750(void)
{
    int ret;
    uint8_t send_data[1] = {0x01};
    ret = IoTI2cWrite(WIFI_IOT_I2C_IDX_1, (BH1750_ADDR << 1) | 0x00, send_data, 1);
    if (ret != 0) {
        printf("===== Error: I2C write ret = 0x%x! =====\r\n", ret);
        return -1;
    }
    return 0;
}

/***************************************************************
 * 函数名称: StartBH1750
 * 说    明: 启动BH1750
 * 参    数: 无
 * 返 回 值: 0 成功; -1 失败
 ***************************************************************/
static int StartBH1750(void)
{
    int ret;
    uint8_t send_data[1] = {0x10};
    ret = IoTI2cWrite(WIFI_IOT_I2C_IDX_1, (BH1750_ADDR << 1) | 0x00, send_data, 1);
    if (ret != 0) {
        printf("===== Error: I2C write ret = 0x%x! =====\r\n", ret);
        return -1;
    }
    return 0;
}
/***************************************************************
 * 函数名称: E53SC1Init
 * 说    明: 初始化E53_SC1
 * 参    数: 无
 * 返 回 值: 0 成功; -1 失败
 ***************************************************************/
int BoardInit(void)
{
    int ret;
    GpioInit();
    ret = InitBH1750();
    // if (ret != 0) {
    //     return -1;
    // }
    return 0;
}
/***************************************************************
 * 函数名称: BH1750ReadData
 * 说    明: 测量光照强度
 * 参    数: data,光照强度数据指针
 * 返 回 值: 0 成功; -1 失败
 ***************************************************************/
int microBitSL(float* data)
{
    int ret;
    int result;
    ret = StartBH1750(); // 启动传感器采集数据
    if (ret != 0) {
        printf("Start BH1750 failed!\r\n");
        return -1;
    }
    usleep(180000);
    uint8_t recv_data[2] = {0};
    ret = IoTI2cRead(WIFI_IOT_I2C_IDX_1, (BH1750_ADDR << 1) | 0x01, recv_data, 2); // 读取传感器数据
    if (ret != 0) {
        return -1;
    }
    printf("recevie data is :%x,%x\r\n",recv_data[0],recv_data[1]);
    *data = (float)(((recv_data[0] << 8) + recv_data[1]) / 1.2); //合成数据，即光照数据
    return 0;
}
/***************************************************************
 * 函数名称: LightStatusSet
 * 说    明: 灯状态设置
 * 参    数: status,ENUM枚举的数据
 *									OFF,关灯
 *									ON,开灯
 * 返 回 值: 无
 ***************************************************************/

void LightStatusSet(SwitchStatus status)
{
    // if (status == ON) {
    //     //IoTGpioSetOutputVal(7, 1); //设置GPIO_7输出高电平点亮LED灯
    //     IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, 50, 4000); //输出PWM波
    // }
    // if (status == OFF) {
    //     //IoTGpioSetOutputVal(7, 0); //设置GPIO_7输出低电平点亮LED灯
    //     IoTPwmStop(WIFI_IOT_PWM_PORT_PWM0);
    // }

    if (status == ON) {
        IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, 99, 4000); //输出PWM波
    }
    if (status == OFF) {
        IoTPwmStop(WIFI_IOT_PWM_PORT_PWM0);
    }
}


//新增
void PwmLedSet(int lampStatus,int dutycycle)
{
    printf("@@@$$$$ dutycycle is %d\r\n",dutycycle);
    
    if(lampStatus == OFF){
        IoTPwmStop(WIFI_IOT_PWM_PORT_PWM0);
    }
    else if(lampStatus == ON){

        if(dutycycle>0 && dutycycle<100){
            IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, dutycycle, 4000);  //输出PWM波
        }
        else if(dutycycle==0){
            IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, 50, 4000);  //在手机应用页面点击开灯的瞬间是50亮度。在手机应用端点击开灯之后，但是没有点击亮度、亮度还是关灯时候的0。此功能是把开发板灯光强制设置为50亮度。
        } 
        else if(dutycycle==100){
            IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, 99, 4000);  //手机应用页面亮度范围是从0到100。硬件电路最大能实现99亮度，因此应用页面显示的是100亮度、但是开发板灯光实际是99亮度。
        }
        else {
            IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, 50, 4000);  //超出0到100范围的数值，硬件电路不能实现对应数值的亮度。因此强制设置为50亮度。
        }

        //IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, dutycycle, 4000);

        // if(dutycycle==0){
        //     IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, 99, 4000);
        // }
        // else if(dutycycle>0 && dutycycle<100){
        //     IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, dutycycle, 4000);  //输出PWM波
        // }    
    }
}


