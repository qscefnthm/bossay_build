
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "voice_switch.h"

#define OUT_GPIO 7

#define LED_GPIO 14

// #define CZ_GPIO 8    //新增插座
// #define KG_GPIO 13   //新增开关
#define TD_GPIO 8   //新增台灯
#define KT_GPIO 13    //新增空调

void BoardInit(void)
{
    IoTGpioInit(OUT_GPIO);
    IoTGpioSetFunc(OUT_GPIO, IOT_GPIO_FUNC_GPIO_7_GPIO);
    IoTGpioSetDir(OUT_GPIO, IOT_GPIO_DIR_IN); // 设置为输入模式

    IoTGpioInit(LED_GPIO);
    IoTGpioSetFunc(LED_GPIO, IOT_GPIO_FUNC_GPIO_14_GPIO);
    IoTGpioSetDir(LED_GPIO, IOT_GPIO_DIR_OUT); // 设置为输出模式

    IoTGpioInit(KT_GPIO);
    IoTGpioSetFunc(KT_GPIO, IOT_GPIO_FUNC_GPIO_13_GPIO);
    IoTGpioSetDir(KT_GPIO, IOT_GPIO_DIR_OUT); // 设置为输出模式

    // IoTGpioInit(CZ_GPIO);
    // IoTGpioSetFunc(CZ_GPIO, IOT_GPIO_FUNC_GPIO_8_GPIO);
    // IoTGpioSetDir(CZ_GPIO, IOT_GPIO_DIR_OUT); // 设置为输出模式

    // IoTGpioInit(KG_GPIO);
    // IoTGpioSetFunc(KG_GPIO, IOT_GPIO_FUNC_GPIO_13_GPIO);
    // IoTGpioSetDir(KG_GPIO, IOT_GPIO_DIR_OUT); // 设置为输出模式

    IoTGpioInit(TD_GPIO);
    IoTGpioSetFunc(TD_GPIO, IOT_GPIO_FUNC_GPIO_8_GPIO);
    IoTGpioSetDir(TD_GPIO, IOT_GPIO_DIR_OUT); // 设置为输出模式

}

/***************************************************************
* 函数名称: VoiceReadData
* 说    明: 读取数据
* 参    数: 无
* 返 回 值: 无
***************************************************************/
uint8_t VoiceReadData(void)
{
    IotGpioValue temp = { 0 };
    IoTGpioGetInputVal(OUT_GPIO, &temp);
    return temp;
}

uint8_t VoiceReadTDData(void)
{
    IotGpioValue temp = { 0 };
    IoTGpioGetInputVal(TD_GPIO, &temp);
    return temp;
}

uint8_t VoiceReadKTData(void)
{
    IotGpioValue temp = { 0 };
    IoTGpioGetInputVal(KT_GPIO, &temp);
    return temp;
}






/***************************************************************
 * 函数名称: LedStatusSet
 * 说    明: LED状态设置
 * 参    数: status,ENUM枚举的数据
 *									OFF,关
 *									ON,开
 * 返 回 值: 无
 ***************************************************************/
void LedStatusSet(SwitchStatus status)
{
    if (status == ON) {
        IoTGpioSetOutputVal(LED_GPIO, 1); // 设置输出高电平点亮灯
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(LED_GPIO, 0); // 设置输出低电平关闭灯
    }
}

//OpenKT=打开空调@已为您打开空调 GPIO_A27 高。CloseKT=关闭空调@已为您关闭空调 GPIO_A27 低。
void KTStatusSet(SwitchStatus status)
{
    if (status == ON) {
        IoTGpioSetOutputVal(KT_GPIO, 1); // 设置输出高电平打开空调
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(KT_GPIO, 0); // 设置输出低电平关闭空调
    }
}


//OpenTD=打开台灯@已为您打开台灯 GPIO_A26 高。CloseTD=关闭台灯@已为您关闭台灯 GPIO_A26 低。
void TDStatusSet(SwitchStatus status)
{
    if (status == ON) {
        IoTGpioSetOutputVal(TD_GPIO, 1); // 设置输出高电平打开
    }

    if (status == OFF) {
        IoTGpioSetOutputVal(TD_GPIO, 0); // 设置输出低电平关闭
    }
}


void VoiceSwitchSet(SwitchStatus TDStatus)
{
    // printf("Send commands and parameters from the cloud.cmdLedStatus is %d,cmdTDStatus is %d\r\n",LedStatusSet,TDStatusSet);
    printf("Send commands and parameters from the cloud,cmdTDStatus is %d\r\n",TDStatus);
    
    // if((LedStatusSet == ON) || (TDStatusSet == ON))
    if(TDStatus == ON)
    {
        // IoTGpioSetOutputVal(LED_GPIO, 1); 
        // IoTGpioSetOutputVal(TD_GPIO, 1);
        LedStatusSet(ON);
        TDStatusSet(ON);
    } else {
        // IoTGpioSetOutputVal(LED_GPIO, 0); 
        // IoTGpioSetOutputVal(TD_GPIO, 0);
        LedStatusSet(OFF);
        TDStatusSet(OFF);
    }
}



// //OpenCZ=打开插座@插座已打开 GPIO_A26 高。CloseCZ=关闭插座@插座已关闭 GPIO_A26 低。
// void CZStatusSet(SwitchStatus status)
// {
//     if (status == ON) {
//         IoTGpioSetOutputVal(CZ_GPIO, 1); // 设置输出高电平打开插座
//     }

//     if (status == OFF) {
//         IoTGpioSetOutputVal(CZ_GPIO, 0); // 设置输出低电平关闭插座
//     }
// }

// //OpenKG=打开开关@已打开开关 GPIO_A27 高。CloseKG=关闭开关@已关闭开关 GPIO_A27 低。
// void KGStatusSet(SwitchStatus status)
// {
//     if (status == ON) {
//         IoTGpioSetOutputVal(KG_GPIO, 1); // 设置输出高电平打开开关
//     }

//     if (status == OFF) {
//         IoTGpioSetOutputVal(KG_GPIO, 0); // 设置输出低电平关闭开关
//     }
// }


