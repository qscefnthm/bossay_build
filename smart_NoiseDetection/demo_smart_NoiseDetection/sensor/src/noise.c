#include "noise.h"
#include "iot_adc.h"
#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// //新增
// #define WIFI_IOT_IO_NAME_GPIO_14 14
// #define WIFI_IOT_PWM_PORT_PWM0 0
// #define WIFI_IOT_IO_FUNC_GPIO_14_PWM0_OUT 5

#define WIFI_IOT_IO_NAME_GPIO_7 7
#define WIFI_IOT_IO_NAME_GPIO_8 8


#define WIFI_IOT_IO_NAME_GPIO_14 14

#define OUT_GPIO 12



void BoardInit(void)
{   
    IoTGpioInit(OUT_GPIO);
    IoTGpioSetFunc(OUT_GPIO, IOT_GPIO_FUNC_GPIO_12_GPIO);
    IoTGpioSetDir(OUT_GPIO, IOT_GPIO_DIR_IN); // 设置GPIO_12为输出模式

    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_7);
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_7, IOT_GPIO_FUNC_GPIO_7_GPIO);
    IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_7, IOT_GPIO_DIR_OUT); // 设置GPIO_7为输出模式

    // IoTGpioInit(13);
    // IoTGpioSetFunc(13, IOT_GPIO_FUNC_GPIO_13_GPIO);
    // IoTGpioSetDir(13, IOT_GPIO_DIR_IN); // 设置GPIO_13为输出模式

    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_14);
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_14, IOT_GPIO_FUNC_GPIO_14_GPIO);
    IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_14, IOT_GPIO_DIR_OUT);

    // IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_8);
    // IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_8, IOT_GPIO_FUNC_GPIO_8_GPIO);
    // IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_8, IOT_GPIO_DIR_OUT);


    // IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_14);                                      //初始化GPIO_14
    // IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_14, WIFI_IOT_IO_FUNC_GPIO_14_PWM0_OUT); //设置GPIO_14引脚复用功能为PWM
    // IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_14, IOT_GPIO_DIR_OUT);                  //设置GPIO_14引脚为输出模式
    // IoTPwmInit(WIFI_IOT_PWM_PORT_PWM0);                                        //初始化PWM0端口
}

/***************************************************************
* 函数名称: GetVoltage
* 说    明: 获取电压值函数
* 参    数: 无
*								
* 返 回 值: 无
***************************************************************/
float GetVoltage(void)
{
    unsigned int ret;
    unsigned short data;

    ret = IoTAdcRead(6, &data, IOT_ADC_EQU_MODEL_8, IOT_ADC_CUR_BAIS_DEFAULT, 0xff);
    if (ret != IOT_SUCCESS)
    {
        printf("ADC Read Fail\n");
    }
    return (float)data * 1.8 * 4 / 4096.0;
}

/***************************************************************
* 函数名称: NoiseReadData
* 说    明: 读取数据
* 参    数: 无
* 返 回 值: 无
***************************************************************/
uint8_t NoiseReadData(void)
{
    IotGpioValue temp = {0};
    IoTGpioGetInputVal(OUT_GPIO,&temp);
    return temp;
}


int GetSoundData(float* VoicedValue)
{
    unsigned int ret;
    unsigned short data;
    float voltage;

    ret = IoTAdcRead(6, &data, IOT_ADC_EQU_MODEL_8, IOT_ADC_CUR_BAIS_DEFAULT, 0xff);
    if (ret != 0) {
        printf("ADC Read Fail\n");
        return -1;
    }
    voltage = (float)data * 1.8 * 4 / 4096.0;
    *VoicedValue = 20*(log10(voltage/1));   //计算公式I(dBV)=20*(log10(U/1V))。计算dBV所用到的标准电压值为1V，这是在标准电阻为1000Ω的情况下计算出来的。使用电压作为被测量，选择1V作为基准值。
    return 0;
}


/***************************************************************
 * 函数名称: GetMQ5PPM
 * 说    明: 获取PPM函数
 * 参    数: ppm 烟雾浓度
 * 返 回 值: 0 成功; -1 失败
 ***************************************************************/
// int GetMQ5PPM(float* ppm)
// {
//     unsigned int ret;
//     unsigned short data;
//     float voltage, RS;

//     ret = IoTAdcRead(5, &data, IOT_ADC_EQU_MODEL_8, IOT_ADC_CUR_BAIS_DEFAULT, 0xff);
//     if (ret != 0) {
//         printf("ADC Read Fail\n");
//         return -1;
//     }
//     voltage = (float)data * 1.8 * 4 / 4096.0;
//     RS = (5 - voltage) / voltage * RL;     //计算RS
//     *ppm = 613.9f * pow(RS / R0, -2.074f); //计算ppm
//     return 0;
// }

/***************************************************************
 * 函数名称: MQ5PPMCalibration
 * 说    明: 传感器校准函数
 * 参    数: 无
 * 返 回 值: 无
 ***************************************************************/
// void MQ5PPMCalibration(void)
// {
//     float voltage = GetVoltage();
//     float RS = (5 - voltage) / voltage * RL;
//     R0 = RS / pow(CAL_PPM / 613.9f, 1 / -2.074f);
// }


/***************************************************************
 * 函数名称: BeepStatusSet
 * 说    明: Beep状态设置
 * 参    数: status,ENUM枚举的数据
 *									OFF,关
 *									ON,开
 * 返 回 值: 无
 ***************************************************************/
// void BeepStatusSet(SwitchStatus status)
// {
//     if (status == ON) {
//         IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_8, 1); // 设置GPIO_8输出高电平点亮灯
//     }
//     if (status == OFF) {
//         IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_8, 0); // 设置GPIO_8输出低电平关闭灯
//     }
// }


/***************************************************************
 * 函数名称: LedSafeStatusSet
 * 说    明: LED_Safe状态设置
 * 参    数: status,ENUM枚举的数据
 *									OFF,关
 *									ON,开
 * 返 回 值: 无
 ***************************************************************/
void LedSafeStatusSet(SwitchStatus status)
{
    if (status == ON) {  
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_14, 1); // 设置GPIO_7输出高电平点亮灯
    }
    if (status == OFF) {
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_14, 0); // 设置GPIO_7输出低电平关闭灯
    }
}


/***************************************************************
 * 函数名称: LedWarnStatusSet
 * 说    明: LED_Warn状态设置
 * 参    数: status,ENUM枚举的数据
 *									OFF,关
 *									ON,开
 * 返 回 值: 无
 ***************************************************************/
void LedWarnStatusSet(SwitchStatus status)
{
    if (status == ON) {
        //printf("****LedWarnStatusSet ON start+++++*****\r\n");
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_7, 1); // 设置GPIO_14输出高电平点亮灯
        //IoTPwmStart(WIFI_IOT_PWM_PORT_PWM0, 50, 4000); //输出PWM波
    }

    if (status == OFF) {   
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_7, 0); // 设置GPIO_14输出低电平关闭灯
        //IoTPwmStop(WIFI_IOT_PWM_PORT_PWM0);
        //printf("****LedWarnStatusSet OFF+++++*****\r\n");
    }
}

