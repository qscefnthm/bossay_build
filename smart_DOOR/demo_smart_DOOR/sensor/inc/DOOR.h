#ifndef __DOOR_H__
#define __DOOR_H__

#include <stdint.h>

typedef enum {
    OFF = 0,
    ON
} SwitchStatus;

void BoardInit(void);
uint8_t DoorReadData(void);
void BeepStatusSet(SwitchStatus status);
void LedWarnStatusSet(SwitchStatus status);
void LedSafeStatusSet(SwitchStatus status);
#endif
