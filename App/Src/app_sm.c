#include "app_sm.h"
#include "app_config.h"
#include "rc_input.h"
#include "speed_cmd.h"

/* MCSDK motor control API */
#include "mc_interface.h"

static AppState_t state;
static uint32_t   arming_start_ms;
static uint16_t   arming_frame_count;
static uint32_t   stop_dwell_start_ms;
static bool       stop_dwell_active;
static uint32_t   fault_start_ms;
static int16_t    last_speed_cmd;
static uint32_t   last_cmd_ms;

void AppSM_Init(void)
{
    state               = APP_STATE_DISARMED;
    arming_start_ms     = 0U;
    arming_frame_count  = 0U;
    stop_dwell_start_ms = 0U;
    stop_dwell_active   = false;
    fault_start_ms      = 0U;
    last_speed_cmd      = 0;
    last_cmd_ms         = 0U;

    SpeedCmd_Init();
}

AppState_t AppSM_GetState(void)
{
    return state;
}

/*
 * Call from the main super loop alongside MC_RunMotorControlTasks().
 * All timing is based on HAL_GetTick() (1 ms resolution).
 *
 * State transitions:
 *   DISARMED → ARMING  : valid RC + in deadband for RC_VALID_FRAMES_FOR_ARM frames
 *   ARMING   → RUNNING : dwell timer expires  [MC_StartMotor1()]
 *   ARMING   → DISARMED: RC leaves deadband before dwell completes
 *   RUNNING  → DISARMED: RC in deadband for RC_STOP_DWELL_MS  [MC_StopMotor1()]
 *   RUNNING  → FAULT   : signal loss >200 ms or MCSDK FAULT state [MC_StopMotor1()]
 *   FAULT    → DISARMED: lockout timer expires
 */
void AppSM_Update(void)
{
    uint32_t now = HAL_GetTick();

    switch (state) {

    case APP_STATE_DISARMED:
        if (RCInput_IsValid() && RCInput_IsInDeadband()) {
            arming_frame_count++;
            if (arming_frame_count == 1U) {
                arming_start_ms = now;
            }
            if (arming_frame_count >= RC_VALID_FRAMES_FOR_ARM) {
                state = APP_STATE_ARMING;
            }
        } else {
            arming_frame_count = 0U;
        }
        break;

    case APP_STATE_ARMING:
        if (!RCInput_IsValid() || !RCInput_IsInDeadband()) {
            arming_frame_count = 0U;
            state = APP_STATE_DISARMED;
        } else if ((now - arming_start_ms) >= RC_ARMING_DWELL_MS) {
            SpeedCmd_Reset();
            last_speed_cmd     = 0;
            stop_dwell_active  = false;
            MC_StartMotor1();
            state = APP_STATE_RUNNING;
        }
        break;

    case APP_STATE_RUNNING:
        if (!RCInput_IsValid()) {
            MC_StopMotor1();
            fault_start_ms = now;
            state = APP_STATE_FAULT;
            break;
        }

        if (MCI_GetSTMStateMotor1() == FAULT) {
            fault_start_ms = now;
            state = APP_STATE_FAULT;
            break;
        }

        if (RCInput_IsInDeadband()) {
            if (!stop_dwell_active) {
                stop_dwell_active   = true;
                stop_dwell_start_ms = now;
            } else if ((now - stop_dwell_start_ms) >= RC_STOP_DWELL_MS) {
                MC_StopMotor1();
                SpeedCmd_Reset();
                arming_frame_count = 0U;
                state = APP_STATE_DISARMED;
                break;
            }
        } else {
            stop_dwell_active = false;
        }

        /* Issue speed command at most once per RC frame, with hysteresis */
        if ((now - last_cmd_ms) >= SPEED_CMD_MIN_INTERVAL_MS) {
            int16_t new_speed = SpeedCmd_Compute(RCInput_GetPulseWidth_us());
            int16_t delta     = new_speed - last_speed_cmd;
            if (delta < 0) delta = -delta;
            if (delta >= SPEED_CMD_HYSTERESIS_01RPM) {
                MC_ProgramSpeedRampMotor1(new_speed, SPEED_RAMP_DURATION_MS);
                last_speed_cmd = new_speed;
            }
            last_cmd_ms = now;
        }
        break;

    case APP_STATE_FAULT:
        if ((now - fault_start_ms) >= RC_FAULT_LOCKOUT_MS) {
            MC_StopMotor1();
            arming_frame_count = 0U;
            state = APP_STATE_DISARMED;
        }
        break;
    }
}
