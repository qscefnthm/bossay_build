
#ifndef __weigher_H__
#define __weigher_H__
#include <stdint.h>

typedef enum
{
	OFF = 0,
	ON
} SwitchStatus;

void BoardInit(void);
float GetVoltage(void);
uint8_t WeigherReadData(void);

int GetWeightData(float* WeightValue);

//void BeepStatusSet(SwitchStatus status);
void LedWarnStatusSet(SwitchStatus status);

#endif

