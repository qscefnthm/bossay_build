#include "CART.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"


#define OUT_GPIO 13
#define LED_SAFE_GPIO 7
#define LED_WARN_GPIO 14
//#define BEEP_GPIO 8
#define CAR_GPIO 8

#define GPIO_0 10
#define GPIO_1 12



void BoardInit(void)
{   
    IoTGpioInit(OUT_GPIO);
    IoTGpioSetFunc(OUT_GPIO, IOT_GPIO_FUNC_GPIO_13_GPIO);
    IoTGpioSetDir(OUT_GPIO, IOT_GPIO_DIR_IN); // 设置GPIO_8为输入模式

    IoTGpioInit(LED_SAFE_GPIO);
    IoTGpioSetFunc(LED_SAFE_GPIO, IOT_GPIO_FUNC_GPIO_7_GPIO);
    IoTGpioSetDir(LED_SAFE_GPIO, IOT_GPIO_DIR_OUT); // 设置为输出模式

    IoTGpioInit(LED_WARN_GPIO);
    IoTGpioSetFunc(LED_WARN_GPIO, IOT_GPIO_FUNC_GPIO_14_GPIO);
    IoTGpioSetDir(LED_WARN_GPIO, IOT_GPIO_DIR_OUT); // 设置为输出模式

    // IoTGpioInit(BEEP_GPIO);
    // IoTGpioSetFunc(BEEP_GPIO, IOT_GPIO_FUNC_GPIO_8_GPIO);
    // IoTGpioSetDir(BEEP_GPIO, IOT_GPIO_DIR_OUT); 

    IoTGpioInit(CAR_GPIO);
    IoTGpioSetFunc(CAR_GPIO, IOT_GPIO_FUNC_GPIO_8_GPIO);
    IoTGpioSetDir(CAR_GPIO, IOT_GPIO_DIR_OUT); 
}


float GetDistance(void) 
{
    static unsigned long start_time = 0, time = 0;
    float distance = 0.0;
    IotGpioValue value = IOT_GPIO_VALUE0;
    unsigned int flag = 0;
    IoTWatchDogDisable();

    // hi_io_set_func(GPIO_8, GPIO_FUNC);
    IoTGpioInit(GPIO_0);
    IoTGpioSetFunc(GPIO_0, IOT_GPIO_FUNC_GPIO_10_GPIO);
    IoTGpioSetDir(GPIO_0, IOT_GPIO_DIR_IN);

    IoTGpioInit(GPIO_1);
    IoTGpioSetFunc(GPIO_1, IOT_GPIO_FUNC_GPIO_12_GPIO);
    IoTGpioSetDir(GPIO_1, IOT_GPIO_DIR_OUT);
    IoTGpioSetOutputVal(GPIO_1, IOT_GPIO_VALUE1);
    hi_udelay(20);     //CNcomment:延时时间（单位：μs）。CNend
    IoTGpioSetOutputVal(GPIO_1, IOT_GPIO_VALUE0);

    while (1) {
        IoTGpioGetInputVal(GPIO_0, &value);
        if ((value == IOT_GPIO_VALUE1) && (flag == 0)) {
            start_time = hi_get_us();  //Obtains the system time (unit: us).CNcomment:获取系统时间（单位：us）。CNend
            flag = 1;
        }
        if ((value == IOT_GPIO_VALUE0) && (flag == 1)) {
            time = hi_get_us() - start_time;
            start_time = 0;
            break;
        }
    }

    printf("time is %d\r\n",time);   //time的单位是us    
    //distance = time * 0.034 / 2;  //原有的公式，有错误。距离值为：(高电平时间*340m/s)/2
    //distance = time * 0.00034 / 2;  //距离值为：(高电平时间*340m/s)/2  1us=0.00034m  distance的单位是m float类型精确到小数点后6位

    if(1 < time < 66000)
    {
        printf("The measurement cycle is in the correct range!\r\n");
        distance = time * 0.00034 / 2;
    }
    else
    {
        printf("The measurement cycle is not in the correct range!\r\n");
    }

    return distance;
}


/***************************************************************
* 函数名称: Car_Read_Data
* 说    明: 读取数据
* 参    数: 无
* 返 回 值: 无
***************************************************************/
// uint8_t Car_Read_Data(void)
// {
//     IotGpioValue temp = {0};
//     IoTGpioGetInputVal(OUT_GPIO,&temp);
//     return temp;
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
//         IoTGpioSetOutputVal(BEEP_GPIO, 1); // 设置GPIO_8输出高电平点亮灯
//     }
//     if (status == OFF) {
//         IoTGpioSetOutputVal(BEEP_GPIO, 0); // 设置GPIO_8输出低电平关闭灯
//     }
// }


/***************************************************************
 * 函数名称: CarStatusSet
 * 说    明: Car状态设置
 * 参    数: status,ENUM枚举的数据
 *									OFF,关
 *									ON,开
 * 返 回 值: 无
 ***************************************************************/
void CarStatusSet(SwitchStatus status)
{
    if (status == ON) {
        IoTGpioSetOutputVal(CAR_GPIO, 1); // 设置GPIO_8输出
    }
    if (status == OFF) {
        IoTGpioSetOutputVal(CAR_GPIO, 0); // 设置GPIO_8输出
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
        IoTGpioSetOutputVal(LED_WARN_GPIO, 1); // 设置输出高电平点亮灯
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(LED_WARN_GPIO, 0); // 设置输出低电平关闭灯
    }
}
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
        IoTGpioSetOutputVal(LED_SAFE_GPIO, 1); // 设置输出高电平点亮灯
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(LED_SAFE_GPIO, 0); // 设置输出低电平关闭灯
    }
}
