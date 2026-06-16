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

#include <stdio.h>
#include <string.h>

#include "L76K.h"
#include "sanjiaohanshu.h"

#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_pwm.h"
#include "iot_uart.h"

//#include "libm.h"
//#include "math.h"
//#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"


#include <math.h>
#include <stdint.h>



#define WIFI_IOT_PWM_PORT_PWM1 1
#define WIFI_IOT_IO_FUNC_GPIO_8_PWM1_OUT 5
#define WIFI_IOT_IO_FUNC_GPIO_7_GPIO 0

#define BEEP_GPIO 8
#define LED_GPIO 14
#define RESET_GPIO 7
#define STANDBY_GPIO 13
#define WIFI_IOT_UART_IDX_1 1

gps_msg gpsmsg;
static unsigned char gps_uart[1000];


/***************************************************************
 * 函数名称: BoardInit
 * 说    明: 初始化扩展板
 * 参    数: 无
 * 返 回 值: 无
 ***************************************************************/
void BoardInit(void)
{
    uint32_t ret;
    
    IoTGpioInit(BEEP_GPIO);
    IoTGpioSetFunc(BEEP_GPIO, IOT_GPIO_FUNC_GPIO_8_GPIO);
    IoTGpioSetDir(BEEP_GPIO, IOT_GPIO_DIR_OUT); //设置GPIO_8为输出模式

    IoTGpioInit(LED_GPIO);
    IoTGpioSetFunc(LED_GPIO, IOT_GPIO_FUNC_GPIO_14_GPIO);
    IoTGpioSetDir(LED_GPIO, IOT_GPIO_DIR_OUT); //设置GPIO_14为输出模式
    
    IoTGpioInit(RESET_GPIO);
    IoTGpioSetFunc(RESET_GPIO, IOT_GPIO_FUNC_GPIO_7_GPIO);
    IoTGpioSetDir(RESET_GPIO, IOT_GPIO_DIR_OUT); //设置GPIO_7为输出模式
    IoTGpioSetOutputVal(RESET_GPIO, 0);

    IoTGpioInit(STANDBY_GPIO);
    IoTGpioSetFunc(STANDBY_GPIO, IOT_GPIO_FUNC_GPIO_13_GPIO);
    IoTGpioSetDir(STANDBY_GPIO, IOT_GPIO_DIR_OUT); //设置GPIO_13为输出模式
    IoTGpioSetOutputVal(STANDBY_GPIO, 0);


    IotUartAttribute uart_attr = {

        // baud_rate: 9600
        .baudRate = 9600,

        // data_bits: 8bits
        .dataBits = 8,
        .stopBits = 1,
        .parity = 0,
    };

    // Initialize uart driver
    ret = IoTUartInit(WIFI_IOT_UART_IDX_1, &uart_attr);
    if (ret != IOT_SUCCESS) {
        printf("Failed to init uart! Err code = %d\n", ret);
        return;
    }
}

/***************************************************\
* 函数名称: NMEA_Comma_Pos
*	函数功能：从buf里面得到第cx个逗号所在的位置
*	输入值：
*	返回值：0~0xFE，代表逗号所在位置的便宜
*				 	0xFF，代表不存在第cx个逗号
\***************************************************/

uint8_t NMEA_Comma_Pos(uint8_t* buf, uint8_t cx)
{
    uint8_t* p = buf;
    while (cx) {
        if (*buf == '*' || *buf < ' ' || *buf > 'z')
            return 0xFF;
        if (*buf == ',')
            cx--;
        buf++;
    }
    return buf - p;
}
/***************************************************\
* 函数名称: NMEA_Pow
*	函数功能：返回m的n次方值
*	输入值：底数m和指数n
*	返回值：m^n
\***************************************************/
uint32_t NMEA_Pow(uint8_t m, uint8_t n)
{
    uint32_t result = 1;
    while (n--)
        result *= m;
    return result;
}
/***************************************************\
* 函数名称: NMEA_Str2num
*	函数功能：str数字转换为（int）数字，以','或者'*'结束
*	输入值：buf，数字存储区
*				 	dx，小数点位数，返回给调用函数
*	返回值：转换后的数值
\***************************************************/
int NMEA_Str2num(uint8_t* buf, uint8_t* dx)
{
    uint8_t* p = buf;
    uint32_t ires = 0, fres = 0;
    uint8_t ilen = 0, flen = 0, i;
    uint8_t mask = 0;
    int res;
    while (1) {
        if (*p == '-') {
            mask |= 0x02;
            p++;
        } //说明有负数
        if (*p == ',' || *p == '*')
            break; //遇到结束符
        if (*p == '.') {
            mask |= 0x01;
            p++;
        }                                //遇到小数点
        else if (*p > '9' || (*p < '0')) //数字不在0和9之内，说明有非法字符
        {
            ilen = 0;
            flen = 0;
            break;
        }
        if (mask & 0x01)
            flen++; //小数点的位数
        else
            ilen++; // str长度加一
        p++;        //下一个字符
    }
    if (mask & 0x02)
        buf++;                 //移到下一位，除去负号
    for (i = 0; i < ilen; i++) //得到整数部分数据
    {
        ires += NMEA_Pow(10, ilen - 1 - i) * (buf[i] - '0');
    }
    if (flen > 5)
        flen = 5; //最多取五位小数
    *dx = flen;
    for (i = 0; i < flen; i++) //得到小数部分数据
    {
        fres += NMEA_Pow(10, flen - 1 - i) * (buf[ilen + 1 + i] - '0');
    }
    res = ires * NMEA_Pow(10, flen) + fres;
    if (mask & 0x02)
        res = -res;
    return res;
}
/***************************************************\
* 函数名称: NMEA_BDS_GPRMC_Analysis
*	函数功能：解析GNRMC信息
*	输入值：gpsx,NMEA信息结构体
*				 buf：接收到的GPS数据缓冲区首地址
\***************************************************/
void NMEA_BDS_GPRMC_Analysis(gps_msg* gpsmsg, uint8_t* buf)
{
    uint8_t *p4, dx;
    uint8_t posx;
    uint32_t temp;
    float rs;
    p4 = (uint8_t*)strstr((const char*)buf, "$GNRMC"); //"$GPRMC",经常有&和GPRMC分开的情况,故只判断GPRMC.
    if (p4 != NULL) {
        posx = NMEA_Comma_Pos(p4, 3); //得到纬度
        if (posx != 0XFF) {
            temp = NMEA_Str2num(p4 + posx, &dx);
            gpsmsg->latitude_bd = temp / NMEA_Pow(10, dx + 2);                                              //得到°
            rs = temp % NMEA_Pow(10, dx + 2);                                                               //得到'
            gpsmsg->latitude_bd = gpsmsg->latitude_bd * NMEA_Pow(10, 5) + (rs * NMEA_Pow(10, 5 - dx)) / 60; //转换为°
        }
        posx = NMEA_Comma_Pos(p4, 4); //南纬还是北纬
        if (posx != 0XFF)
            gpsmsg->nshemi_bd = *(p4 + posx);
        posx = NMEA_Comma_Pos(p4, 5); //得到经度
        if (posx != 0XFF) {
            temp = NMEA_Str2num(p4 + posx, &dx);
            gpsmsg->longitude_bd = temp / NMEA_Pow(10, dx + 2);                                               //得到°
            rs = temp % NMEA_Pow(10, dx + 2);                                                                 //得到'
            gpsmsg->longitude_bd = gpsmsg->longitude_bd * NMEA_Pow(10, 5) + (rs * NMEA_Pow(10, 5 - dx)) / 60; //转换为°
        }
        posx = NMEA_Comma_Pos(p4, 6); //东经还是西经
        if (posx != 0XFF)
            gpsmsg->ewhemi_bd = *(p4 + posx);
    }
}

/***************************************************************
 * 函数名称: L76ReadData
 * 说    明: 获取经纬度信息
 * 参    数: 无
 * 返 回 值: 无
 ***************************************************************/
void L76ReadData(L76Data* ReadData)
{
    //通过串口1接收数据
    IoTUartRead(WIFI_IOT_UART_IDX_1, gps_uart, 1000);
    NMEA_BDS_GPRMC_Analysis(&gpsmsg, (uint8_t*)gps_uart); //分析字符串
    ReadData->Longitude = (float)((float)gpsmsg.longitude_bd / 100000);
    ReadData->Latitude = (float)((float)gpsmsg.latitude_bd / 100000);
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
        IoTGpioSetOutputVal(BEEP_GPIO, 1); // 设置GPIO_7输出高电平点亮灯
    }
    if (status == OFF) {
        IoTGpioSetOutputVal(BEEP_GPIO, 0); // 设置GPIO_7输出低电平关闭灯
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
        IoTGpioSetOutputVal(LED_GPIO, 1); // 设置输出高电平点亮灯
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(LED_GPIO, 0); // 设置输出低电平关闭灯
    }
}


double HaverSin(double theta)
{
    double v = MYsin(theta / 2);
    return v * v;
}
//haversine公式
double GPSDistance(double lata,double loga,double latb,double logb)
{
    double EARTH_RADIUS = 6371.0;
    double GPSPI = 3.14;
    double dis = 0;
    double lat_a = 0.0;
    double lat_b = 0.0;
    double log_a = 0.0;
    double log_b = 0.0;
    //用haversine公式计算球面两点间的距离。
    //转弧度
    lat_a = lata * GPSPI / 180;
    lat_b = latb * GPSPI / 180;
    log_a = loga * GPSPI / 180;
    log_b = logb * GPSPI / 180;
 
    //差值
    double vLon = fabs(log_a - log_b);
    double vLat = fabs(lat_a - lat_b);
 
    //h is the great circle distance in radians, great circle就是一个球体上的切面，它的圆心即是球心的一个周长最大的圆。
    double h = HaverSin(vLat) + MYcos(lat_a) * MYcos(lat_b) * HaverSin(vLon);
 
    dis = 2 * EARTH_RADIUS * MYsin(sqrt(h));
 
    return dis;
}





// #define PI 3.1415926535898

// double GPSsin(double x)
// {
//    double result=x,temp=x;
//    double den=x,fac=1;
//    int n=1,sign=1;
//    int errcnt;     //新增语句

//    int inta = (int)(x/(2*PI));
//    x = x-inta*2*PI;

//    result=temp=den=x;

//    while((temp>1e-10)||(temp<-1e-10))        
//    {
//        n++;fac*=n;den*=x;
//        n++;fac*=n;den*=x;
//        temp=den/fac;sign=-sign;
//        result=sign>0?result+temp:result-temp;
//    }

//    if(fabs(result)<1e-20)
//    	errcnt++;

//    return result;
// }


// double GPScos(double x)
// {
//    double result=1.0,temp=1.0;
//    double den=1,fac=1;
//    int n=0,sign=1;
//    int errcnt;     //新增语句

//    int inta = (int)(x/(2*PI));
//    x = x-inta*2*PI;

//    while((temp>1e-10)||(temp<-1e-10))        
//    {
//        n++;fac*=n;den*=x;
//        n++;fac*=n;den*=x;
//        temp=den/fac;sign=-sign;
//        result=sign>0?result+temp:result-temp;
//    }

//    if(fabs(result)<1e-20)
//    	errcnt++;

//    return result;
// }


