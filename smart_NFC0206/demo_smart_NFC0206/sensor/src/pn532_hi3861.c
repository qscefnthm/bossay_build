#include "pn532_hi3861.h"
#include "cmsis_os2.h"
#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_i2c.h"
#include "iot_i2c_ex.h"

#include "iot_uart.h"

// #include "stm32f1xx_hal.h"
// #include "main.h"
// #include "pn532_stm32f1.h"

#define _I2C_ADDRESS                    0x48
#define _I2C_TIMEOUT                    10



#define _UART_READY                      0x01


//
#define RESET_GPIO 14
#define WIFI_IOT_UART_IDX_1 1
void BoardInit(void)
{
    uint32_t ret;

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
//


int PN532_Reset(void)
{
    IoTGpioSetOutputVal(RESET_GPIO, 1);
    osDelay(100);
    IoTGpioSetOutputVal(RESET_GPIO, 0);
    osDelay(500);
    IoTGpioSetOutputVal(RESET_GPIO, 1);
    osDelay(100);
    
    printf("end PN532_Reset end\r\n");

    return PN532_STATUS_OK;
}


/**************************************************************************
 * Reset and Log implements
 **************************************************************************/
// int PN532_Reset(void) {
//     HAL_GPIO_WritePin(PN532_RST_GPIO_Port, PN532_RST_Pin, GPIO_PIN_SET);
//     HAL_Delay(100);
//     HAL_GPIO_WritePin(PN532_RST_GPIO_Port, PN532_RST_Pin, GPIO_PIN_RESET);
//     HAL_Delay(500);
//     HAL_GPIO_WritePin(PN532_RST_GPIO_Port, PN532_RST_Pin, GPIO_PIN_SET);
//     HAL_Delay(100);
//     return PN532_STATUS_OK;
// }

void PN532_Log(const char* log) {
    printf("%s\r\n", log);
}

void PN532_Init(PN532* pn532) {
    //PN532_SPI_Init(pn532);
    PN532_UART_Init(pn532);
}
/**************************************************************************
 * End: Reset and Log implements
 **************************************************************************/


/**************************************************************************
 * UART     //新增
 **************************************************************************/
void uartread(uint8_t* data, uint16_t count) {
    IoTUartRead(WIFI_IOT_UART_IDX_1, data, count);
}

void uartwrite(uint8_t* data, uint16_t count) {
    IoTUartWrite(WIFI_IOT_UART_IDX_1, data, count);
}

int PN532_UART_ReadData(uint8_t* data, uint16_t count) {
    //uint8_t status[] = {0x00};
    uint8_t frame[count + 1];
    // uart_read(status, sizeof(status));
    // if (status[0] != PN532_I2C_READY) {
    //     return PN532_STATUS_ERROR;
    // }
    uartread(frame, count + 1);
    for (uint8_t i = 0; i < count; i++) {
        data[i] = frame[i + 1];
    }

    printf("end PN532_UART_ReadData end\r\n");

    return PN532_STATUS_OK;
}

int PN532_UART_WriteData(uint8_t *data, uint16_t count) {
    uartwrite(data, count);

    printf("end PN532_UART_WriteData end\r\n");

    return PN532_STATUS_OK;
}

bool PN532_UART_WaitReady(uint32_t timeout) 
{
    printf("start PN532_UART_WaitReady start\r\n");

    uint8_t status[] = { 0x00 };
    uint32_t tickstart = osKernelGetTickCount();
    while (osKernelGetTickCount() - tickstart < timeout) {
        uartread(status, sizeof(status));
        if (status[0] == _UART_READY) {
            return true;
        } else {
            osDelay(5);
        }
    }

    printf("end PN532_UART_WaitReady end\r\n");
    return false;
}

// int PN532_UART_Wakeup(void) {
//     // TODO
//     printf("PN532_UART_Wakeup\r\n");
//     // HAL_GPIO_WritePin(PN532_REQ_GPIO_Port, PN532_REQ_Pin, GPIO_PIN_SET);
//     // HAL_Delay(100);
//     // HAL_GPIO_WritePin(PN532_REQ_GPIO_Port, PN532_REQ_Pin, GPIO_PIN_RESET);
//     // HAL_Delay(100);
//     // HAL_GPIO_WritePin(PN532_REQ_GPIO_Port, PN532_REQ_Pin, GPIO_PIN_SET);
//     // HAL_Delay(500);

//     return PN532_STATUS_OK;
// }

int PN532_UART_Wakeup(void) {
    printf("start PN532_UART_Wakeup start\r\n");

    // Send any special commands/data to wake up PN532
    uint8_t data[] = {0x55, 0x55, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x03, 0xFD, 0xD4, 0x14, 0x01, 0x17, 0x00};
    //write(fd, data, sizeof(data));
 
    IoTUartWrite(WIFI_IOT_UART_IDX_1, data, sizeof(data));

    printf("end PN532_UART_Wakeup end\r\n");

    osDelay(50);
    return PN532_STATUS_OK;
}


void PN532_UART_Init(PN532* pn532) {
    printf("start PN532_UART_Init start\r\n");

    // init the pn532 functions
    pn532->reset =  PN532_Reset;
    pn532->read_data = PN532_UART_ReadData;
    pn532->write_data = PN532_UART_WriteData;
    pn532->wait_ready = PN532_UART_WaitReady;
    pn532->wakeup = PN532_UART_Wakeup;
    pn532->log = PN532_Log;

    // hardware wakeup
    pn532->wakeup();

    printf("end PN532_UART_Init end\r\n");
}
/**************************************************************************
 * End: UART
 **************************************************************************/









// #include "pn532_hi3861.h"
// #include "cmsis_os2.h"
// #include "iot_errno.h"
// #include "iot_gpio.h"
// #include "iot_gpio_ex.h"
// #include "iot_i2c.h"
// #include "iot_i2c_ex.h"

// #define RESET_GPIO 14
// #define WIFI_IOT_I2C_IDX_1 1

// #define _I2C_ADDRESS                    0x48

// #define WIFI_IOT_IO_FUNC_GPIO_0_I2C1_SDA 6
// #define WIFI_IOT_IO_FUNC_GPIO_1_I2C1_SCL 6
// #define WIFI_IOT_I2C_IDX_1 1

// #define WIFI_IOT_IO_NAME_GPIO_0 0
// #define WIFI_IOT_IO_NAME_GPIO_1 1

// /***************************************************************
//  * 函数名称: BoardInit
//  * 说    明:  Board初始化
//  * 参    数: 无
//  * 返 回 值: 无
//  ***************************************************************/
// void BoardInit(void)
// {
//     IoTGpioInit(RESET_GPIO);
//     IoTGpioSetFunc(RESET_GPIO, IOT_GPIO_FUNC_GPIO_14_GPIO);
//     IoTGpioSetDir(RESET_GPIO, IOT_GPIO_DIR_OUT); 

//     IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_0);
//     IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_0, WIFI_IOT_IO_FUNC_GPIO_0_I2C1_SDA); // GPIO_0复用为I2C1_SDA
//     IoTGpioInit(WIFI_IOT_IO_NAME_GPIO_1);
//     IoTGpioSetFunc(WIFI_IOT_IO_NAME_GPIO_1, WIFI_IOT_IO_FUNC_GPIO_1_I2C1_SCL); // GPIO_1复用为I2C1_SCL
//     IoTI2cInit(WIFI_IOT_I2C_IDX_1, 400000);              /* baudrate: 400kbps */
// }

// /**************************************************************************
//  * Reset and Log implements
//  **************************************************************************/
// int PN532_Reset(void)
// {
//     IoTGpioSetOutputVal(RESET_GPIO, 1);
//     osDelay(100);
//     IoTGpioSetOutputVal(RESET_GPIO, 0);
//     osDelay(500);
//     IoTGpioSetOutputVal(RESET_GPIO, 1);
//     osDelay(100);
//     return PN532_STATUS_OK;
// }

// void PN532_Log(const char* log)
// {
//     printf("%s\r\n", log);
// }

// /**************************************************************************
//  * End: Reset and Log implements
//  **************************************************************************/

// /**************************************************************************
//  * I2C
//  **************************************************************************/
// void I2cRead(uint8_t* data, uint16_t count)
// {
//     IoTI2cRead(WIFI_IOT_I2C_IDX_1, (_I2C_ADDRESS << 1) | 0x01, data, count);

// }

// void I2cWrite(uint8_t* data, uint16_t count)
// {
//     IoTI2cWrite(WIFI_IOT_I2C_IDX_1, (_I2C_ADDRESS << 1) | 0x00, data, count);

// }

// int PN532_I2C_ReadData(uint8_t* data, uint16_t count)
// {
//     uint8_t status[] = { 0x00 };
//     uint8_t frame[count + 1];
//     I2cRead(status, sizeof(status));
//     if (status[0] != PN532_I2C_READY) {
//         return PN532_STATUS_ERROR;
//     }
//     I2cRead(frame, count + 1);
//     for (uint8_t i = 0; i < count; i++) {
//         data[i] = frame[i + 1];
//     }
//     return PN532_STATUS_OK;
// }

// int PN532_I2C_WriteData(uint8_t *data, uint16_t count)
// {
//     I2cWrite(data, count);
//     return PN532_STATUS_OK;
// }

// bool PN532_I2C_WaitReady(uint32_t timeout)
// {
//     uint8_t status[] = { 0x00 };
//     uint32_t tickstart = osKernelGetTickCount();
//     while (osKernelGetTickCount() - tickstart < timeout) {
//         I2cRead(status, sizeof(status));
//         if (status[0] == PN532_I2C_READY) {
//             return true;
//         } else {
//             osDelay(5);
//         }
//     }
//     return false;
// }

// int PN532_I2C_Wakeup(void)
// {
// // TODO

//     return PN532_STATUS_OK;
// }

// void PN532_I2C_Init(PN532* pn532)
// {
//     BoardInit();
//     // init the pn532 functions
//     pn532->reset = PN532_Reset;
//     pn532->read_data = PN532_I2C_ReadData;
//     pn532->write_data = PN532_I2C_WriteData;
//     pn532->wait_ready = PN532_I2C_WaitReady;
//     pn532->wakeup = PN532_I2C_Wakeup;
//     pn532->log = PN532_Log;

//     // hardware wakeup
//     pn532->wakeup();
// }
// /**************************************************************************
//  * End: I2C
//  **************************************************************************/


