
#ifndef __PN532_HI3861__
#define __PN532_HI3861__

#include "pn532.h"

void BoardInit(void);

// void PN532_Init(PN532* dev);

void PN532_Init(PN532* pn532);

int PN532_Reset(void);
void PN532_Log(const char* log);

void uartread(uint8_t* data, uint16_t count);
void uartwrite(uint8_t* data, uint16_t count);

int PN532_UART_ReadData(uint8_t* data, uint16_t count);
int PN532_UART_WriteData(uint8_t *data, uint16_t count);
bool PN532_UART_WaitReady(uint32_t timeout);

int PN532_text(void);

int PN532_UART_Wakeup(void);
int PN532_UART_Wakeup2(void);
int PN532_UART_Wakeup3(void);
int PN532_UART_Wakeup4(void);

// void PN532_UART_Init(PN532* dev);
void PN532_UART_Init(PN532* pn532);

// int rfid_activity();
// int find_card();

#endif  /* __PN532_HI3861__ */
