#include "red.h"
#include "iot_adc.h"
#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define WIFI_IOT_IO_NAME_GPIO_12 12  // INT

#define WIFI_IOT_IO_NAME_GPIO_7 7   //LED
#define WIFI_IOT_IO_NAME_GPIO_8 8   //LED
#define WIFI_IOT_IO_NAME_GPIO_14 14

const int LogicH = 1;
const int LogicL = 0;

void BoardInit(void)
{   
    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_12);
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_12, IOT_GPIO_FUNC_GPIO_12_GPIO);
    IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_12, IOT_GPIO_DIR_OUT); // 设置GPIO_12为输入模式

    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_14);
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_14, IOT_GPIO_FUNC_GPIO_14_GPIO);
    IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_14, IOT_GPIO_DIR_OUT);

    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_8);
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_8, IOT_GPIO_FUNC_GPIO_8_GPIO);
    IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_8, IOT_GPIO_DIR_OUT);

    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_7);
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_7, IOT_GPIO_FUNC_GPIO_7_GPIO);
    IoTGpioSetDir(WIFI_IOT_IO_NAME_GPIO_7, IOT_GPIO_DIR_OUT);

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

    ret = IoTAdcRead(6, &data, IOT_ADC_EQU_MODEL_8,IOT_ADC_CUR_BAIS_DEFAULT, 0xff);
    if (ret != IOT_SUCCESS)
    {
        printf("ADC Read Fail\n");
    }
    return (float)data * 1.8 * 4  / 4096.0;
    
}

/***************************************************************
* 函数名称: MYLOG
* 说    明: 计算对数函数
* 参    数: 无
*								
* 返 回 值: 无
***************************************************************/
double MYLOG(double a)
{
   int N = 15;//取了前15+1项来估算
   int k,nk;
   double x,xx,y;
   x = (a-1)/(a+1);
   xx = x*x;
   nk = 2*N+1;
   y = 1.0/nk;
   for(k=N;k>0;k--)
   {
     nk = nk - 2;
     y = 1.0/nk+xx*y;
     
   }
   return 2.0*x*y;
   
}

/***************************************************************
* 函数名称: NTCReadData
* 说    明: 读取数据
* 参    数: 无
* 返 回 值: 无
***************************************************************/
float TEMP1(void)
{
	float volta;
	float Rt;
	float temp;
	
	const int Rp = 100000;
	const int Bx = 3950;
	const float T2 = (273.15+25);
   
	IoTGpioSetOutputVal (WIFI_IOT_IO_NAME_GPIO_12,LogicH);  //gpio12置高读取NTCADC采集的电压
    osDelay(50);
	volta=GetVoltage(); 					//NTCADC采集的电压
	Rt=(100000*volta)/(3.3-volta);	//NTC 电阻
	temp=(1/(MYLOG(Rt/Rp)/Bx+(1/T2)))-273.15+0.5;	//环境温度

    return temp ;

}

/***************************************************************
* 函数名称: TPReadData
* 说    明: 读取数据
* 参    数: 无
* 返 回 值: 无
***************************************************************/
float HUMAN(void)
{   
    float volta;
    float tempTP;
    float tempNTC;
    float comp;

    IoTGpioSetOutputVal (WIFI_IOT_IO_NAME_GPIO_12,LogicL);  //gpio12拉低读取TPADC采集的电压
    osDelay(50);   
    volta=GetVoltage();     //TPADC采集的电压
    tempNTC = TEMP1();
	comp = (tempNTC-25+20)/12;	//温度矫正
	tempTP = 15*(comp+((volta-1.2)*1000/510));	//人体温度 需要加上TPADC采集到的的电压
    return tempTP;
}
/***************************************************************
 * 函数名称: BeepStatusSet
 * 说    明: Beep状态设置
 * 参    数: status,ENUM枚举的数据
 *									OFF,关
 *									ON,开
 * 返 回 值: 无
 ***************************************************************/
void BeepStatusSet(SwitchStatus status)
{
    if (status == ON) {
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_8, 1); // 设置GPIO_8输出高电平开启蜂鸣器
    }
    if (status == OFF) {
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_8, 0); // 设置GPIO_8输出低电平关闭蜂鸣器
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
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_7, 1); // 设置GPIO_7输出高电平点亮灯
    }
    if (status == OFF) {
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_7, 0); // 设置GPIO_7输出低电平关闭灯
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
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_14, 1); // 设置GPIO_14输出高电平点亮灯
    }

    if (status == OFF) {   
        IoTGpioSetOutputVal(WIFI_IOT_IO_NAME_GPIO_14, 0); // 设置GPIO_14输出低电平关闭灯
    }
}

