/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
     PA2   ------> S_TIM2_CH3
     PA5   ------> S_TIM2_CH1_ETR
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LD1_TO_CHANGE_BACK_Pin|VO8_EN_M_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, OUTPUT_OK_MC_Pin|TEMP_OK_MC_Pin|INT_LED1_Pin|INT_LED2_Pin
                          |INT_LED3_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, V05_EN_M_Pin|VO6_EN_M_Pin|VO7_EN_M_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, VO1_EN_M_Pin|VO2_EN_M_Pin|VO3_EN_M_Pin|VO4_EN_M_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : BTL_SHORT_MC_Pin V6_FAIL_Pin */
  GPIO_InitStruct.Pin = BTL_SHORT_MC_Pin|V6_FAIL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PWM_B1_Pin PWM_A1_Pin */
  GPIO_InitStruct.Pin = PWM_B1_Pin|PWM_A1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF1_TIM2;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LD1_TO_CHANGE_BACK_Pin VO8_EN_M_Pin */
  GPIO_InitStruct.Pin = LD1_TO_CHANGE_BACK_Pin|VO8_EN_M_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : ADDR1_mc_Pin ADDR2_mc_Pin V1_FAIL_Pin V2_FAIL_Pin
                           V3_FAIL_Pin V4_FAIL_Pin */
  GPIO_InitStruct.Pin = ADDR1_mc_Pin|ADDR2_mc_Pin|V1_FAIL_Pin|V2_FAIL_Pin
                          |V3_FAIL_Pin|V4_FAIL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : OUTPUT_OK_MC_Pin TEMP_OK_MC_Pin INT_LED1_Pin INT_LED2_Pin
                           INT_LED3_Pin */
  GPIO_InitStruct.Pin = OUTPUT_OK_MC_Pin|TEMP_OK_MC_Pin|INT_LED1_Pin|INT_LED2_Pin
                          |INT_LED3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pin : INT_LED4_Pin */
  GPIO_InitStruct.Pin = INT_LED4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(INT_LED4_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : V05_EN_M_Pin VO6_EN_M_Pin VO7_EN_M_Pin */
  GPIO_InitStruct.Pin = V05_EN_M_Pin|VO6_EN_M_Pin|VO7_EN_M_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : VO1_EN_M_Pin VO2_EN_M_Pin VO3_EN_M_Pin VO4_EN_M_Pin */
  GPIO_InitStruct.Pin = VO1_EN_M_Pin|VO2_EN_M_Pin|VO3_EN_M_Pin|VO4_EN_M_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : V8_FAIL_Pin V7_FAIL_Pin */
  GPIO_InitStruct.Pin = V8_FAIL_Pin|V7_FAIL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : V5_FAIL_Pin BR_EN_MCU_Pin */
  GPIO_InitStruct.Pin = V5_FAIL_Pin|BR_EN_MCU_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
