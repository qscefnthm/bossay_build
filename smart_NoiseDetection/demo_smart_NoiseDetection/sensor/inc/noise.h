#ifndef __noise_H__
#define __noise_H__


#include <stdint.h>


typedef enum
{
	OFF = 0,
	ON
} SwitchStatus;


void BoardInit(void);
float GetVoltage(void);
uint8_t NoiseReadData(void);

int GetSoundData(float* VoicedValue);    //新增的由电压值计算声音大小的函数

// void BeepStatusSet(SwitchStatus status);
void LedWarnStatusSet(SwitchStatus status);	

#endif


