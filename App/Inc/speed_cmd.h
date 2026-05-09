#ifndef SPEED_CMD_H
#define SPEED_CMD_H

#include <stdint.h>

void    SpeedCmd_Init(void);
int16_t SpeedCmd_Compute(uint16_t pulse_width_us);
void    SpeedCmd_Reset(void);

#endif /* SPEED_CMD_H */
