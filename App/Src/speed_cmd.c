#include "speed_cmd.h"
#include "app_config.h"

static int16_t last_speed_01rpm;

void SpeedCmd_Init(void)
{
    last_speed_01rpm = 0;
}

void SpeedCmd_Reset(void)
{
    last_speed_01rpm = 0;
}

/*
 * Maps RC PWM pulse width to a motor speed setpoint in 0.1 RPM units
 * (MCSDK convention). Negative values command reverse rotation.
 *
 * Pulse range split into two symmetric halves around the deadband:
 *   1550–2000 µs → 0 to +MOTOR_MAX_SPEED_01RPM
 *   1000–1450 µs → 0 to -MOTOR_MAX_SPEED_01RPM
 *   1450–1550 µs → 0 (deadband)
 */
int16_t SpeedCmd_Compute(uint16_t pulse_width_us)
{
    /* Clamp to valid RC range */
    if (pulse_width_us < RC_PWM_MIN_US) {
        pulse_width_us = RC_PWM_MIN_US;
    } else if (pulse_width_us > RC_PWM_MAX_US) {
        pulse_width_us = RC_PWM_MAX_US;
    }

    int16_t speed;

    if (pulse_width_us > RC_DEADBAND_HIGH_US) {
        /* Forward: map [1550, 2000] → [0, MAX] */
        uint16_t usable = RC_PWM_MAX_US - RC_DEADBAND_HIGH_US;       /* 450 */
        uint16_t offset = pulse_width_us - RC_DEADBAND_HIGH_US;
        speed = (int16_t)((int32_t)offset * MOTOR_MAX_SPEED_01RPM / usable);
    } else if (pulse_width_us < RC_DEADBAND_LOW_US) {
        /* Reverse: map [1000, 1450] → [-MAX, 0] */
        uint16_t usable = RC_DEADBAND_LOW_US - RC_PWM_MIN_US;        /* 450 */
        uint16_t offset = RC_DEADBAND_LOW_US - pulse_width_us;
        speed = (int16_t)(-((int32_t)offset * MOTOR_MAX_SPEED_01RPM / usable));
    } else {
        speed = 0;
    }

    last_speed_01rpm = speed;
    return speed;
}
