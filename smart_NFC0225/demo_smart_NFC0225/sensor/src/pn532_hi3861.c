
#include "pn532_hi3861.h"
#include "cmsis_os2.h"
#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_i2c.h"
#include "iot_i2c_ex.h"

#define RESET_GPIO 14
#define WIFI_IOT_I2C_IDX_1 1

#define _I2C_ADDRESS                    0x48

#define WIFI_IOT_IO_FUNC_GPIO_0_I2C1_SDA 6
#define WIFI_IOT_IO_FUNC_GPIO_1_I2C1_SCL 6
#define WIFI_IOT_I2C_IDX_1 1

#define WIFI_IOT_IO_NAME_GPIO_0 0
#define WIFI_IOT_IO_NAME_GPIO_1 1

/***************************************************************
 * 函数名称: BoardInit
 * 说    明:  Board初始化
 * 参    数: 无
 * 返 回 值: 无
 ***************************************************************/
void BoardInit(void)
{
    IoTGpioInit(RESET_GPIO);
    IoTGpioSetFunc(RESET_GPIO, IOT_GPIO_FUNC_GPIO_14_GPIO);
    IoTGpioSetDir(RESET_GPIO, IOT_GPIO_DIR_OUT); 

    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_0);
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_0, WIFI_IOT_IO_FUNC_GPIO_0_I2C1_SDA); // GPIO_0复用为I2C1_SDA
    IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_1);
    IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_1, WIFI_IOT_IO_FUNC_GPIO_1_I2C1_SCL); // GPIO_1复用为I2C1_SCL
    IoTI2cInit(WIFI_IOT_I2C_IDX_1, 400000);              /* baudrate: 400kbps */
}

/**************************************************************************
 * Reset and Log implements
 **************************************************************************/
int PN532_Reset(void)
{
    IoTGpioSetOutputVal(RESET_GPIO, 1);
    osDelay(100);
    IoTGpioSetOutputVal(RESET_GPIO, 0);
    osDelay(500);
    IoTGpioSetOutputVal(RESET_GPIO, 1);
    osDelay(100);
    return PN532_STATUS_OK;
}

void PN532_Log(const char* log)
{
    printf("%s\r\n", log);
}

/**************************************************************************
 * End: Reset and Log implements
 **************************************************************************/

/**************************************************************************
 * I2C
 **************************************************************************/
void I2cRead(uint8_t* data, uint16_t count)
{
    //IoTI2cRead(WIFI_IOT_I2C_IDX_1, (_I2C_ADDRESS << 1) | 0x01, data, count);
    IoTI2cRead(WIFI_IOT_I2C_IDX_1, _I2C_ADDRESS , data, count);

}

void I2cWrite(uint8_t* data, uint16_t count)
{
    //IoTI2cWrite(WIFI_IOT_I2C_IDX_1, (_I2C_ADDRESS << 1) | 0x00, data, count);
    IoTI2cWrite(WIFI_IOT_I2C_IDX_1, _I2C_ADDRESS, data, count);

}

int PN532_I2C_ReadData(uint8_t* data, uint16_t count)
{
    uint8_t status[] = { 0x00 };
    uint8_t frame[count + 1];
    I2cRead(status, sizeof(status));
    if (status[0] != PN532_I2C_READY) {
        return PN532_STATUS_ERROR;
    }
    I2cRead(frame, count + 1);
    for (uint8_t i = 0; i < count; i++) {
        data[i] = frame[i + 1];
    }
    return PN532_STATUS_OK;
}

int PN532_I2C_WriteData(uint8_t *data, uint16_t count)
{
    I2cWrite(data, count);
    return PN532_STATUS_OK;
}

bool PN532_I2C_WaitReady(uint32_t timeout)
{
    uint8_t status[] = { 0x00 };
    uint32_t tickstart = osKernelGetTickCount();
    while (osKernelGetTickCount() - tickstart < timeout) {
        I2cRead(status, sizeof(status));
        if (status[0] == PN532_I2C_READY) {
            return true;
        } else {
            osDelay(5);
        }
    }
    return false;
}

int PN532_I2C_Wakeup(void)
{
// TODO

    return PN532_STATUS_OK;
}

void PN532_I2C_Init(PN532* pn532)
{
    //BoardInit();
    // init the pn532 functions
    pn532->reset = PN532_Reset;
    pn532->read_data = PN532_I2C_ReadData;
    pn532->write_data = PN532_I2C_WriteData;
    pn532->wait_ready = PN532_I2C_WaitReady;
    pn532->wakeup = PN532_I2C_Wakeup;
    pn532->log = PN532_Log;

    // hardware wakeup
    pn532->wakeup();
}
/**************************************************************************
 * End: I2C
 **************************************************************************/


