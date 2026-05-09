#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* RC PWM signal bounds (microseconds) */
#define RC_PWM_MIN_US               1000U
#define RC_PWM_CENTER_US            1500U
#define RC_PWM_MAX_US               2000U

/* Deadband around center: 1450–1550 µs → 0 RPM */
#define RC_DEADBAND_US                50U
#define RC_DEADBAND_LOW_US  (RC_PWM_CENTER_US - RC_DEADBAND_US)
#define RC_DEADBAND_HIGH_US (RC_PWM_CENTER_US + RC_DEADBAND_US)

/* Validation window (generous, catches glitches without false invalids) */
#define RC_PULSE_MIN_VALID_US        800U
#define RC_PULSE_MAX_VALID_US       2200U

/* Signal loss: declare invalid after this many ms with no valid capture */
#define RC_SIGNAL_LOSS_TIMEOUT_MS    200U

/* Arming: RC must stay in deadband for this many consecutive valid frames */
#define RC_VALID_FRAMES_FOR_ARM       25U   /* ~500 ms at 50 Hz */

/* Intentional stop: RC in deadband for this long while RUNNING → stop */
#define RC_STOP_DWELL_MS            1000U

/* Fault lockout before re-arming is allowed */
#define RC_FAULT_LOCKOUT_MS         2000U

/* Motor speed: units are 0.1 RPM (MCSDK convention), negative = reverse */
#define MOTOR_MAX_SPEED_01RPM       30000   /* 3000 RPM — tune per motor */

/* Speed ramp duration passed to MC_ProgramSpeedRampMotor1 */
#define SPEED_RAMP_DURATION_MS        500U

/* Minimum speed change to issue a new ramp command (avoids flooding MCSDK) */
#define SPEED_CMD_HYSTERESIS_01RPM     10   /* 1 RPM */

/* Minimum interval between speed commands (one RC frame period) */
#define SPEED_CMD_MIN_INTERVAL_MS      20U

/* TIM2 configuration */
#define TIM2_PRESCALER               169U   /* 170 MHz / 170 = 1 MHz → 1 µs/tick */
#define TIM2_PERIOD                65535U   /* 65.5 ms overflow */

#endif /* APP_CONFIG_H */
