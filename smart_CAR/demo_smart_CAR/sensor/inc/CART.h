#ifndef __CART_H__
#define __CART_H__


#include <stdint.h>


typedef enum
{
	OFF = 0,
	ON
} SwitchStatus;

void BoardInit(void);

float GetDistance(void); 

//uint8_t Car_Read_Data(void);

//void BeepStatusSet(SwitchStatus status);

void CarStatusSet(SwitchStatus status);
void LedWarnStatusSet(SwitchStatus status);	
void LedSafeStatusSet(SwitchStatus status);
#endif


