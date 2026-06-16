
#ifndef __elevator_H__
#define __elevator_H__
#include <stdint.h>

typedef enum
{
	OFF = 0,
	ON
} SwitchStatus;

void BoardInit(void);
float GetVoltage(void);
uint8_t ElevatorReadData(void);
void ElevatorStatusSet(SwitchStatus status);

#endif

