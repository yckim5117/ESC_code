/**
 * stm32g4xx_it.c — Interrupt service routines
 *
 * After MCSDK generation, add the TIM2 IRQ handler shown below.
 * MCSDK does not use TIM2 (it uses TIM1 for motor PWM and optionally TIM2/TIM3
 * for encoder — verify your configuration does not assign TIM2 to an encoder).
 */

/* USER CODE BEGIN Includes */
#include "rc_input.h"
/* USER CODE END Includes */

/*
 * Add this function if CubeMX does not generate it (it will if TIM2 NVIC is
 * enabled in the .ioc file):
 *
 * void TIM2_IRQHandler(void)
 * {
 *   // USER CODE BEGIN TIM2_IRQn 0
 *   // USER CODE END TIM2_IRQn 0
 *   HAL_TIM_IRQHandler(&htim2);
 *   // USER CODE BEGIN TIM2_IRQn 1
 *   // USER CODE END TIM2_IRQn 1
 * }
 *
 * The HAL_TIM_IC_CaptureCallback weak override in rc_input.c handles
 * dispatching to RCInput_CaptureCallback() when htim->Instance == TIM2.
 *
 * If MCSDK already defines HAL_TIM_IC_CaptureCallback for an encoder timer,
 * merge the guard block below into that existing function:
 *
 *   void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
 *   {
 *     // ... existing MCSDK encoder handling ...
 *
 *     if (htim->Instance == TIM2 &&
 *         htim->Channel  == HAL_TIM_ACTIVE_CHANNEL_1)
 *     {
 *         RCInput_CaptureCallback();
 *     }
 *   }
 */
