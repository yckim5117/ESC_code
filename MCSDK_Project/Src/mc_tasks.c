/**
 * mc_tasks.c — MCSDK motor control task scheduler
 *
 * After MCSDK generation, add RCInput_Update1ms() to the medium-frequency
 * 1 ms task. Look for TSK_MediumFrequencyTask() or TSK_MediumFrequencyTaskM1().
 *
 * The function name may vary by MCSDK version:
 *   - MCSDK 5.x: TSK_MediumFrequencyTask()
 *   - MCSDK 6.x: MC_RunMotorControlTasks() contains an internal 1 ms slot,
 *                or a separate medium-frequency callback is called from the
 *                SysTick handler. Check mc_tasks.h for the correct hook.
 */

/* USER CODE BEGIN Includes */
#include "rc_input.h"
/* USER CODE END Includes */

/*
 * Inside TSK_MediumFrequencyTask() (or equivalent 1 ms periodic function),
 * add at the end:
 *
 *   void TSK_MediumFrequencyTask(void)
 *   {
 *     // ... existing MCSDK content ...
 *
 *     // USER CODE BEGIN MediumFrequencyTask
 *     RCInput_Update1ms();   // signal loss watchdog tick
 *     // USER CODE END MediumFrequencyTask
 *   }
 */
