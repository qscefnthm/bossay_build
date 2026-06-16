#include "elevator.h"
#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_i2c.h"
#include "iot_adc.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


#define LED1 12
#define LED2 7
#define LED3 14
#define LED4 10
#define LED5 13

#define OUT_GPIO 2

/***************************************************************
 * 函数名称: BoardInit
 * 说    明: GPIO初始化
 * 参    数: 无
 * 返 回 值: 无
 ***************************************************************/
void BoardInit(void)
{
    IoTGpioInit(LED1);
    IoTGpioSetFunc(LED1, IOT_GPIO_FUNC_GPIO_12_GPIO);
    IoTGpioSetDir(LED1, IOT_GPIO_DIR_OUT); //设置为输出模式

    IoTGpioInit(LED2);
    IoTGpioSetFunc(LED2, IOT_GPIO_FUNC_GPIO_7_GPIO);
    IoTGpioSetDir(LED2, IOT_GPIO_DIR_OUT); //设置为输出模式

    IoTGpioInit(LED3);
    IoTGpioSetFunc(LED3, IOT_GPIO_FUNC_GPIO_14_GPIO);
    IoTGpioSetDir(LED3, IOT_GPIO_DIR_OUT); //设置为输出模式

    IoTGpioInit(LED4);
    IoTGpioSetFunc(LED4, IOT_GPIO_FUNC_GPIO_10_GPIO);
    IoTGpioSetDir(LED4, IOT_GPIO_DIR_OUT); //设置为输出模式

    IoTGpioInit(LED5);
    IoTGpioSetFunc(LED5, IOT_GPIO_FUNC_GPIO_13_GPIO);
    IoTGpioSetDir(LED5, IOT_GPIO_DIR_OUT); //设置为输出模式


    IoTGpioInit(OUT_GPIO);
    IoTGpioSetFunc(OUT_GPIO, IOT_GPIO_FUNC_GPIO_2_GPIO);
    IoTGpioSetDir(OUT_GPIO, IOT_GPIO_DIR_IN); // 设置为输入模式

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
* 函数名称: ElevatorReadData
* 说    明: 读取数据
* 参    数: 无
* 返 回 值: 无
***************************************************************/
uint8_t ElevatorReadData(void)
{
    IotGpioValue temp = {0};
    IoTGpioGetInputVal(OUT_GPIO,&temp);
    return temp;
}


/***************************************************************
 * 函数名称: ElevatorStatusSet
 * 说    明: 电梯状态设置
 * 参    数: status,ENUM枚举的数据
 *									OFF,关
 *									ON,开
 * 返 回 值: 无
 ***************************************************************/
void ElevatorStatusSet(SwitchStatus status)
{
    if (status == ON) {
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 1); 
        IoTGpioSetOutputVal(LED3, 1); 
        IoTGpioSetOutputVal(LED4, 1); 
        IoTGpioSetOutputVal(LED5, 1);  
        osDelay(20);
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 0); 
        IoTGpioSetOutputVal(LED3, 1); 
        IoTGpioSetOutputVal(LED4, 1); 
        IoTGpioSetOutputVal(LED5, 1);  
        osDelay(20);
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 0); 
        IoTGpioSetOutputVal(LED3, 0); 
        IoTGpioSetOutputVal(LED4, 1); 
        IoTGpioSetOutputVal(LED5, 1);  
        osDelay(20);
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 0); 
        IoTGpioSetOutputVal(LED3, 0); 
        IoTGpioSetOutputVal(LED4, 0); 
        IoTGpioSetOutputVal(LED5, 1);  
        osDelay(20); 
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 0); 
        IoTGpioSetOutputVal(LED3, 0); 
        IoTGpioSetOutputVal(LED4, 0); 
        IoTGpioSetOutputVal(LED5, 0);  

    }

    if (status == OFF) {      
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 0); 
        IoTGpioSetOutputVal(LED3, 0); 
        IoTGpioSetOutputVal(LED4, 0); 
        IoTGpioSetOutputVal(LED5, 1);
        osDelay(20);
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 0); 
        IoTGpioSetOutputVal(LED3, 0); 
        IoTGpioSetOutputVal(LED4, 1); 
        IoTGpioSetOutputVal(LED5, 1);
        osDelay(20);
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 0); 
        IoTGpioSetOutputVal(LED3, 1); 
        IoTGpioSetOutputVal(LED4, 1); 
        IoTGpioSetOutputVal(LED5, 1);  
        osDelay(20);
        IoTGpioSetOutputVal(LED1, 0);
        IoTGpioSetOutputVal(LED2, 1); 
        IoTGpioSetOutputVal(LED3, 1); 
        IoTGpioSetOutputVal(LED4, 1); 
        IoTGpioSetOutputVal(LED5, 1);  
        osDelay(20); 
        IoTGpioSetOutputVal(LED1, 1);
        IoTGpioSetOutputVal(LED2, 1); 
        IoTGpioSetOutputVal(LED3, 1); 
        IoTGpioSetOutputVal(LED4, 1); 
        IoTGpioSetOutputVal(LED5, 1);   
    }
}




