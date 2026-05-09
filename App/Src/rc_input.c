#include "rc_input.h"
#include "app_config.h"

/* Forward declaration for the HAL timer handle defined in main.c by CubeMX */
extern TIM_HandleTypeDef htim2;

typedef struct {
    volatile uint16_t pulse_width_us;
    volatile uint32_t last_capture_ms;
    volatile uint16_t valid_frame_count;
    volatile bool     signal_valid;
} RCInput_t;

static RCInput_t rc;

void RCInput_Init(void)
{
    rc.pulse_width_us    = RC_PWM_CENTER_US;
    rc.last_capture_ms   = 0U;
    rc.valid_frame_count = 0U;
    rc.signal_valid      = false;

    HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
    HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_2);
}

/*
 * Called from TIM2 CC1 interrupt via HAL_TIM_IC_CaptureCallback.
 * TIM2 is in PWM Input mode: CH1 captures period (rising edge, counter reset),
 * CH2 captures high-time (falling edge). Both CCR values are in microseconds
 * because the prescaler produces a 1 MHz (1 µs/tick) clock.
 */
void RCInput_CaptureCallback(void)
{
    uint16_t pw_us = (uint16_t)HAL_TIM_ReadCapturedValue(&htim2, TIM_CHANNEL_2);

    if (pw_us >= RC_PULSE_MIN_VALID_US && pw_us <= RC_PULSE_MAX_VALID_US) {
        rc.pulse_width_us  = pw_us;
        rc.last_capture_ms = HAL_GetTick();
        rc.signal_valid    = true;
        if (rc.valid_frame_count < UINT16_MAX) {
            rc.valid_frame_count++;
        }
    }
}

/* Called every 1 ms from TSK_MediumFrequencyTask in mc_tasks.c */
void RCInput_Update1ms(void)
{
    if ((HAL_GetTick() - rc.last_capture_ms) > RC_SIGNAL_LOSS_TIMEOUT_MS) {
        rc.signal_valid      = false;
        rc.valid_frame_count = 0U;
    }
}

bool RCInput_IsValid(void)
{
    return rc.signal_valid;
}

/* Safe single read of naturally-aligned uint16_t — atomic on Cortex-M4 */
uint16_t RCInput_GetPulseWidth_us(void)
{
    return rc.pulse_width_us;
}

bool RCInput_IsInDeadband(void)
{
    uint16_t pw = rc.pulse_width_us;
    return (pw >= RC_DEADBAND_LOW_US && pw <= RC_DEADBAND_HIGH_US);
}

/*
 * HAL weak callback — override for TIM2 PWM input capture.
 * If MCSDK already defines this symbol (e.g., for an encoder timer),
 * remove this function and merge the if-block into the existing definition.
 */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2 &&
        htim->Channel  == HAL_TIM_ACTIVE_CHANNEL_1)
    {
        RCInput_CaptureCallback();
    }
}
