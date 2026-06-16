#include "pn532_hi3861.h"
#include "cmsis_os2.h"
#include "iot_errno.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_i2c.h"
#include "iot_i2c_ex.h"

#include "iot_uart.h"


// #include <sys/ioctl.h>
// #include <sys/types.h>
// #include <sys/stat.h>

// #include "stm32f1xx_hal.h"
// #include "main.h"
// #include "pn532_stm32f1.h"

// #define _I2C_ADDRESS                    0x48
// #define _I2C_TIMEOUT                    10

#define _UART_READY                      0x01

#define RESET_GPIO 14

#define WIFI_IOT_UART_IDX_1 1

static int fd = 1;


const char act[24]={0x55,0x55,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF,0x03,0xFD,0xD4,0x14,0x01,0x17,0x00};
const char actok[15]={0x00,0x00,0xFF,0x00,0xFF,0x00,0x00,0x00,0xFF,0x02,0xFE,0xD5,0x15,0x16,0x00};   //正确的响应结果
// const char actok[15]={0x00,0x00,0xFF,0x02,0xFF,0x03,0x04,0x05,0xFF,0x02,0xFE,0xD5,0x15,0x16,0x00};  //假定的有错的响应结果，测试使用
const char findcard[11]={0x00,0x00,0xFF,0x04,0xFC,0xD4,0x4A,0x01,0x00,0xE1,0x00};
char check[22]={0x00,0x00,0xFF,0x0F,0xF1,0xD4,0x40,0x01,0x60,0x07,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x90,0x1F,0x2A,0xA4,0x0D,0x00};
char writeblock6[28]={0x00,0x00,0xff,0x15,0xEB,0xD4,0x40,0x01,0xA0,0x06,0xD5,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x00};
char writeblock5[28]={0x00,0x00,0xff,0x15,0xEB,0xD4,0x40,0x01,0xA0,0x05,0xD5,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x00};
const char readblock6[12]={0x00,0x00,0xFF,0x05,0xfb,0xD4,0x40,0x01,0x30,0x06,0xB5,0x00};
const char readblock5[12]={0x00,0x00,0xFF,0x05,0xfb,0xD4,0x40,0x01,0x30,0x05,0xB6,0x00};
char UID[4];
char findcardback[50];
char recv_buf[15];
char recv_cardbuf[50];
uint8_t recva;
int receiveok = 0;
int writecard = 0;
char *studentid;



void BoardInit(void)
{
    uint32_t ret;

    // IoTGpioInit(RESET_GPIO);
    // IoTGpioSetFunc(RESET_GPIO, IOT_GPIO_FUNC_GPIO_14_GPIO);
    // IoTGpioSetDir(RESET_GPIO, IOT_GPIO_DIR_OUT); //设置GPIO_7为输出模式
    // IoTGpioSetOutputVal(RESET_GPIO, 0);


    IotUartAttribute uart_attr = {

        // baud_rate: 9600
        // .baudRate = 9600,
        .baudRate = 115200,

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

// void PN532_Log(const int* log) {
//     printf("%x\r\n", log);
// }


void PN532_Init(PN532* pn532) {
    //PN532_SPI_Init(pn532);
    // PN532_UART_Init(pn532);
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


//0420 new add
/*
 * serialDataAvail:
 *	Return the number of bytes of data avalable to be read in the serial port
 *********************************************************************************
 */

int serialDataAvail (const int fd)
{
  int result ;

//   if (ioctl (fd, FIONREAD, &result) == -1)
//     return -1 ;

  return result ;
}

/*
 * serialGetchar:
 *	Get a single character from the serial device.
 *	Note: Zero is a valid character and this function will time-out after
 *	10 seconds.
 *********************************************************************************
 */

int serialGetchar (const int fd)
{
  uint8_t x;

//   if (read (fd, &x, 1) != 1)
//     return -1 ;

  if (IoTUartRead(fd, &x, 1) != 1)
    return -1 ;
  return ((int)x) & 0xFF;
}


int PN532_UART_ReadData(uint8_t* data, uint16_t count) {
    // int index = 0;
    // int length = count; // length of frame (data[3]) might be shorter than the count
    // while (index < 4) {
    //     if (serialDataAvail(fd)) {
    //         data[index] = serialGetchar(fd);
    //         index++;
    //     } else {
    //         osDelay(5);
    //     }
    // }
    // if (data[3] != 0) {
    //     length = data[3] + 7;
    // }
    // while (index < length) {
    //     if (serialDataAvail(fd)) {
    //         data[index] = serialGetchar(fd);
    //         if (index == 3 && data[index] != 0) {
    //             length = data[index] + 7;
    //         }
    //         index++;
    //     } else {
    //         osDelay(5);
    //     }
    // }

    IoTUartRead(WIFI_IOT_UART_IDX_1, data, count);

    return PN532_STATUS_OK;
}

// int PN532_UART_WriteData(uint8_t *data, uint16_t count) {
//     // clear FIFO queue of UART
//     while (serialDataAvail(fd)) {
//         serialGetchar(fd);
//     }
//     write(fd, data, count);
//     return PN532_STATUS_OK;
// }

// bool PN532_UART_WaitReady(uint32_t timeout) {
//     struct timespec timenow;
//     struct timespec timestart;
//     clock_gettime(CLOCK_MONOTONIC, &timestart);
//     while (1) {
//         if (serialDataAvail(fd) > 0) {
//             return true;
//         } else {
//             delay(50);
//         }
//         clock_gettime(CLOCK_MONOTONIC, &timenow);
//         if ((timenow.tv_sec - timestart.tv_sec) * 1000 + \
//             (timenow.tv_nsec - timestart.tv_nsec) / 1000000 > timeout) {
//             break;
//         }
//     }
//     // Time out!
//     return false;
// }



// int PN532_UART_ReadData(uint8_t* data, uint16_t count) {

//     printf("PN532_UART_ReadData start\r\n");

//     uint8_t status[] = { 0x00 };
//     uint8_t frame[count + 1];
//     uartread(status, sizeof(status));
//     if (status[0] != _UART_READY ) {
//         return PN532_STATUS_ERROR;
//     }
//     uartread(frame, count + 1);
//     for (uint8_t i = 0; i < count; i++) {
//         data[i] = frame[i + 1];
//     }

//     return PN532_STATUS_OK;
// }

int PN532_UART_WriteData(uint8_t *data, uint16_t count) {
    printf("PN532_UART_WriteData start\r\n");

    //uartwrite(data, count);

    IoTUartWrite(WIFI_IOT_UART_IDX_1, data, count);
   
    return PN532_STATUS_OK;
}


bool PN532_UART_WaitReady(uint32_t timeout) 
{
    printf("PN532_UART_WaitReady start\r\n");

    uint8_t* data; 
    uint16_t count;
    //uint8_t status[] = { 0x00 };
    uint32_t tickstart = osKernelGetTickCount();
    IoTUartRead(WIFI_IOT_UART_IDX_1, data, count);
    while (osKernelGetTickCount() - tickstart < timeout) {
        //uartread(status, sizeof(status));

        // if (serialDataAvail(fd) > 0) {
        //     return true;
        // } else {
        //     osDelay(50);
        // }

        //IoTUartRead(WIFI_IOT_UART_IDX_1, data, count);

        if (count > 1) {
            return true;
        } else {
            osDelay(50);
        }

        // if (data != NULL) {
        //     return true;
        // } else {
        //     osDelay(50);
        // }

        // if (IoTUartRead(WIFI_IOT_UART_IDX_1, data, count) != NULL) {
        //     return true;
        // }

        // if (status[0] == _UART_READY) {
        //     return true;
        // } else {
        //     osDelay(5);
        // }
    }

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

int PN532_text(void) {
    printf("PN532_UART_Wakeup start\r\n");

    // Send any special commands/data to wake up PN532
    uint8_t data[] = {0x55, 0x55, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x03, 0xFD, 0xD4, 0x14, 0x01, 0x17, 0x00};//发送此帧用于唤醒模块
    uint8_t rv_buff[15];  //模块的响应帧，应该为：00 00 FF 00 FF 00 00 00 FF 02 FE D5 15 16 00。//串口接收，需要中断模式，启用DMA
    uint8_t data3[] = {0x00, 0x00, 0xFF, 0x04, 0xFC, 0xD4, 0x4A, 0x01, 0x00, 0xE1, 0x00};   //发送此帧用于探测Mifare Classic卡
    uint8_t data4[20];  //把卡贴近模块的线圈部分，模块会响应：00 00 FF 0C F4 D5 4B 01 01 00 04 08 04 XXXXXXXXXX 00，该帧中的XXXXXXXXXX是指4字节的卡ID和1字节的校验码。

    // int *p1 = data;
    // int *p2 = data2;
    //write(fd, data, sizeof(data));
 
    // IoTUartWrite(WIFI_IOT_UART_IDX_1, data, sizeof(data));
    PN532_UART_WriteData(data,24);

    // IoTUartRead(WIFI_IOT_UART_IDX_1, rv_buff, sizeof(rv_buff));
    //PN532_UART_ReadData(rv_buff,15);

    // IoTUartWrite(WIFI_IOT_UART_IDX_1, data3, sizeof(data3));
    //PN532_UART_WriteData(data3,11);

    // IoTUartRead(WIFI_IOT_UART_IDX_1, data4, sizeof(data4));
    //PN532_UART_ReadData(data4,20);

    printf("PN532_UART_Wakeup send Data: ");
    for(int i=0;i<24;i++){
        //printf("%d",*p1+i);
        //printf("PN532_UART_Wakeup send Data:%x\n", *p1+i);

        //printf("0x%02x ", data[i]);
        printf("0x%02X ", data[i]);
    }
    printf(" \r\n");

    // printf("PN532_UART_Wakeup received Data: ");
    // for(int j=0;j<15;j++){
    //     //printf("%d",*p2+i);
    //     //printf("PN532_UART_Wakeup received Data:%x\n", *p2+j);
    //     printf("0x%02X ", rv_buff[j]);
    // }
    // printf(" \r\n");


    // printf("PN532_UART_Wakeup send Data Mifare Classic Card: ");
    // for(int x=0;x<11;x++){
    //     printf("0x%02X ", data3[x]);
    // }
    // printf(" \r\n");

    // printf("PN532_UART_Wakeup received Data Mifare Classic Card: ");
    // for(int y=0;y<20;y++){
    //     printf("0x%02X ", data4[y]);
    // }
    // printf(" \r\n");


    // printf("***@@@ PN532_UART_Wakeup send Data:0x%x\r\n", data);
    // printf("***@@@ PN532_UART_Wakeup received Data:0x%x\r\n", rv_buff);

    // PN532_Log(&data);
    // PN532_Log(&rv_buff);

    printf("PN532_UART_Wakeup end\r\n");

    osDelay(500);
    return PN532_STATUS_OK;
}


int PN532_UART_Wakeup(void) {
    printf("PN532_UART_Wakeup start\r\n");

    // Send any special commands/data to wake up PN532
    uint8_t data[] = {0x55, 0x55, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x03, 0xFD, 0xD4, 0x14, 0x01, 0x17, 0x00};
    //write(fd, data, sizeof(data));
 
    IoTUartWrite(WIFI_IOT_UART_IDX_1, data, sizeof(data));

    osDelay(50);
    return PN532_STATUS_OK;
}

int PN532_UART_Wakeup2(void) {
    printf("PN532_UART_Wakeup2 start\r\n");

    uint8_t rv_buff[15];  //模块的响应帧，应该为：00 00 FF 00 FF 00 00 00 FF 02 FE D5 15 16 00。//串口接收，需要中断模式，启用DMA

    IoTUartRead(WIFI_IOT_UART_IDX_1, rv_buff, sizeof(rv_buff));
    printf("PN532_UART_Wakeup received Data: ");
    for(int j=0;j<15;j++){
    //printf("%d",*p2+i);
    //printf("PN532_UART_Wakeup received Data:%x\n", *p2+j);
        printf("0x%02X ", rv_buff[j]);
    }
    printf(" \r\n");
    usleep(10);
    

 
    // // IoTUartRead(WIFI_IOT_UART_IDX_1, rv_buff, sizeof(rv_buff));
    // printf("PN532_UART_Wakeup received Data: ");
    // for(int j=0;j<15;j++){
    //     //printf("%d",*p2+i);
    //     //printf("PN532_UART_Wakeup received Data:%x\n", *p2+j);
    //     printf("0x%02X ", rv_buff[j]);
    // }
    // printf(" \r\n");

    osDelay(50);
    return PN532_STATUS_OK;
}


int PN532_UART_Wakeup3(void) {
    printf("PN532_UART_Wakeup3 start\r\n");

    uint8_t data3[] = {0x00, 0x00, 0xFF, 0x04, 0xFC, 0xD4, 0x4A, 0x01, 0x00, 0xE1, 0x00};   //发送此帧用于探测Mifare Classic卡
 
    IoTUartWrite(WIFI_IOT_UART_IDX_1, data3, sizeof(data3));
    // printf("PN532_UART_Wakeup send Data Mifare Classic Card: ");
    // for(int x=0;x<11;x++){
    //     printf("0x%02X ", data3[x]);
    // }
    // printf(" \r\n");

    // osDelay(50);
    // return PN532_STATUS_OK;
}

int PN532_UART_Wakeup4(void) {
    printf("PN532_UART_Wakeup4 start\r\n");

    uint8_t data4[20];  //把卡贴近模块的线圈部分，模块会响应：00 00 FF 0C F4 D5 4B 01 01 00 04 08 04 XXXXXXXXXX 00，该帧中的XXXXXXXXXX是指4字节的卡ID和1字节的校验码。
 

    IoTUartRead(WIFI_IOT_UART_IDX_1, data4, sizeof(data4));
    printf("PN532_UART_Wakeup received Data Mifare Classic Card: ");
    for(int y=0;y<20;y++){
        printf("0x%02X ", data4[y]);
    }
    printf(" \r\n");
    usleep(10);

    osDelay(50);
    return PN532_STATUS_OK;
}



void PN532_UART_Init(PN532* pn532) {
    //printf("start PN532_UART_Init start\r\n");

    // init the pn532 functions
    pn532->reset =  PN532_Reset;
    pn532->read_data = PN532_UART_ReadData;
    pn532->write_data = PN532_UART_WriteData;
    //pn532->wait_ready = PN532_UART_WaitReady;
    pn532->wakeup = PN532_UART_Wakeup;
    pn532->log = PN532_Log;

// UART setup
    // fd = serialOpen("/dev/ttyS0", 115200);
    // if (fd < 0) {
    //     fprintf(stderr, "Unable to open serial device: %s\n", strerror(errno));
    //     return;
    // }
    // if (wiringPiSetupGpio() < 0) {  // using Broadcom GPIO pin mapping
    //     return;
    // }
    // pinMode(_RESET_PIN, OUTPUT);

    BoardInit();
    // hardware reset
    pn532->reset();
    // hardware wakeup
    pn532->wakeup();

    //printf("end PN532_UART_Init end\r\n");
}
/**************************************************************************
 * End: UART
 **************************************************************************/




// int rfid_activity()
// {
//     receiveok = 0;    
//     printf("Waiting to activity PN532...\n");
//     // HAL_UART_Transmit(&huart1,(uint8_t*)act, 24,5000);
//     IoTUartWrite(WIFI_IOT_UART_IDX_1, act, sizeof(act));

//     printf("PN532_UART_Wakeup send Data: ");
//     for(int i=0;i<24;i++){
//         printf("0x%02X ", act[i]);
//     }
//     printf(" \r\n");

//     while(receiveok==15);
//     // osal_task_sleep(10);
//     osDelay(10);
//     IoTUartRead(WIFI_IOT_UART_IDX_1, recv_buf, sizeof(actok));
//     if(strncmp(actok,recv_buf,receiveok)==0)
//     {
//         // HAL_UART_Transmit(&huart1,(uint8_t*)actok, 15,5000);
//         // IoTUartRead(WIFI_IOT_UART_IDX_1, recv_buf, sizeof(actok));
//         //模块的响应帧，应该为：00 00 FF 00 FF 00 00 00 FF 02 FE D5 15 16 00。//串口接收，需要中断模式，启用DMA

//         printf("PN532_UART_Wakeup received Data: ");
//         for(int j=0;j<15;j++){
//             printf("0x%02X ", recv_buf[j]);
//         }
//         printf(" \r\n");
//         printf("activity PN532 ok\n");
//         return PN532_STATUS_OK;
//     }
//     else
//     {
//         printf("activity PN532 failed\n");
//         return PN532_STATUS_ERROR;
//     }
// }

// int find_card()
// {
//     receiveok = 0;
//     printf("Waiting to find card...\n");
//     // HAL_UART_Transmit(&huart1, (uint8_t*)findcard, 11,5000);
//     IoTUartWrite(WIFI_IOT_UART_IDX_1, findcard, sizeof(findcard));
//     //uint8_t data3[] = {0x00, 0x00, 0xFF, 0x04, 0xFC, 0xD4, 0x4A, 0x01, 0x00, 0xE1, 0x00};   //发送此帧用于探测Mifare Classic卡
 
//     printf("PN532_UART_Wakeup send Data Mifare Classic Card: ");
//     for(int x=0;x<11;x++){
//         printf("0x%02X ", findcard[x]);
//     }
//     printf(" \r\n");

//     while(1)
//     {
//         // osal_task_sleep(10);
        
//         osDelay(10);
//         if(receiveok > 10)
//         {
//             printf("find card!\n");

//             printf("PN532_UART_Wakeup4 start\r\n");
//             //把卡贴近模块的线圈部分，模块会响应：00 00 FF 0C F4 D5 4B 01 01 00 04 08 04 XXXXXXXXXX 00，该帧中的XXXXXXXXXX是指4字节的卡ID和1字节的校验码。
 

//             IoTUartRead(WIFI_IOT_UART_IDX_1, findcardback, sizeof(findcardback));
//             printf("PN532_UART_Wakeup received Data Mifare Classic Card: ");
//             for(int y=0;y<50;y++){
//                 printf("0x%02X ", findcardback[y]);
//             }
//             printf(" \r\n");

//             osDelay(50);

//             // for(int i=19;i<23;i++)
//             // {
//             //     UID[i-19] = recv_buf[i];
//             // }
//             // for(int i=0;i<4;i++)
//             // {
//             //     int tempten = ((int)UID[i])/16;
//             //     if(tempten<10&&tempten>=0)
//             //     {
//             //         tempten=tempten+'0';
//             //     }
//             //     else
//             //     {
//             //         tempten='A'-10+tempten;
//             //     }
//             //     int tempge = ((int)UID[i])%16;
//             //     if(tempge<10&&tempge>=0)
//             //     {
//             //         tempge=tempge+'0';
//             //     }
//             //     else
//             //     {
//             //         tempge='A'-10+tempge;
//             //     }
//             //     // LCD_ShowChar(80+i*30, 30, tempten, 16);
//             //     // LCD_ShowChar(90+i*30, 30, tempge, 16);
//             // }
//             return PN532_STATUS_OK;
//         }
//     }
// }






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


