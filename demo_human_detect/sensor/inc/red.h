#ifndef __red_H__
#define __red_H__


#include <stdint.h>


typedef enum
{
	OFF = 0,
	ON
} SwitchStatus;


void BoardInit(void);
float GetVoltage(void);
float TEMP1(void);
float HUMAN(void);
void BeepStatusSet(SwitchStatus status);
void LedSafeStatusSet(SwitchStatus status);
void LedWarnStatusSet(SwitchStatus status);	

#endif
