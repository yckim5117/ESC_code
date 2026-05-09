#ifndef RC_INPUT_H
#define RC_INPUT_H

#include <stdint.h>
#include <stdbool.h>

void     RCInput_Init(void);
void     RCInput_Update1ms(void);
void     RCInput_CaptureCallback(void);
bool     RCInput_IsValid(void);
uint16_t RCInput_GetPulseWidth_us(void);
bool     RCInput_IsInDeadband(void);

#endif /* RC_INPUT_H */
