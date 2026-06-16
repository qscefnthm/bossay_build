#ifndef __VOICE_SWITCH__
#define __VOICE_SWITCH__

#include <stdint.h>

typedef enum {
    OFF = 0,
    ON
} SwitchStatus;

void BoardInit(void);
uint8_t VoiceReadData(void);
uint8_t VoiceReadKTData(void);
uint8_t VoiceReadTDData(void);


void LedStatusSet(SwitchStatus status);
void KTStatusSet(SwitchStatus status);

void TDStatusSet(SwitchStatus status);
void VoiceSwitchSet(SwitchStatus TDStatus);


#endif
