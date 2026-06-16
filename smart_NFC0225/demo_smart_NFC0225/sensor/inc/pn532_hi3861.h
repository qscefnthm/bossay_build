
#ifndef __PN532_HI3861__
#define __PN532_HI3861__

#include "pn532.h"

void BoardInit(void);

int PN532_Reset(void);
void PN532_Log(const char* log);

void I2cRead(uint8_t* data, uint16_t count);
void I2cWrite(uint8_t* data, uint16_t count);

int PN532_I2C_ReadData(uint8_t* data, uint16_t count);
int PN532_I2C_WriteData(uint8_t *data, uint16_t count);
bool PN532_I2C_WaitReady(uint32_t timeout);
int PN532_I2C_Wakeup(void);
void PN532_I2C_Init(PN532* pn532);

#endif  /* __PN532_HI3861__ */
