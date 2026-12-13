/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define BTL_SHORT_MC_Pin GPIO_PIN_0
#define BTL_SHORT_MC_GPIO_Port GPIOA
#define PWM_B1_Pin GPIO_PIN_2
#define PWM_B1_GPIO_Port GPIOA
#define PWM_A1_Pin GPIO_PIN_5
#define PWM_A1_GPIO_Port GPIOA
#define BO3_TEMP_Pin GPIO_PIN_6
#define BO3_TEMP_GPIO_Port GPIOA
#define B01_TEMP_Pin GPIO_PIN_4
#define B01_TEMP_GPIO_Port GPIOC
#define LD1_TO_CHANGE_BACK_Pin GPIO_PIN_0
#define LD1_TO_CHANGE_BACK_GPIO_Port GPIOB
#define B02_TEMP_Pin GPIO_PIN_1
#define B02_TEMP_GPIO_Port GPIOB
#define ADDR1_mc_Pin GPIO_PIN_2
#define ADDR1_mc_GPIO_Port GPIOB
#define ADDR2_mc_Pin GPIO_PIN_10
#define ADDR2_mc_GPIO_Port GPIOB
#define VO8_EN_M_Pin GPIO_PIN_12
#define VO8_EN_M_GPIO_Port GPIOB
#define OUTPUT_OK_MC_Pin GPIO_PIN_9
#define OUTPUT_OK_MC_GPIO_Port GPIOD
#define TEMP_OK_MC_Pin GPIO_PIN_10
#define TEMP_OK_MC_GPIO_Port GPIOD
#define INT_LED1_Pin GPIO_PIN_12
#define INT_LED1_GPIO_Port GPIOD
#define INT_LED2_Pin GPIO_PIN_13
#define INT_LED2_GPIO_Port GPIOD
#define INT_LED3_Pin GPIO_PIN_14
#define INT_LED3_GPIO_Port GPIOD
#define INT_LED4_Pin GPIO_PIN_15
#define INT_LED4_GPIO_Port GPIOD
#define V05_EN_M_Pin GPIO_PIN_6
#define V05_EN_M_GPIO_Port GPIOC
#define VO6_EN_M_Pin GPIO_PIN_8
#define VO6_EN_M_GPIO_Port GPIOC
#define VO7_EN_M_Pin GPIO_PIN_9
#define VO7_EN_M_GPIO_Port GPIOC
#define VO1_EN_M_Pin GPIO_PIN_8
#define VO1_EN_M_GPIO_Port GPIOA
#define VO2_EN_M_Pin GPIO_PIN_9
#define VO2_EN_M_GPIO_Port GPIOA
#define VO3_EN_M_Pin GPIO_PIN_10
#define VO3_EN_M_GPIO_Port GPIOA
#define VO4_EN_M_Pin GPIO_PIN_11
#define VO4_EN_M_GPIO_Port GPIOA
#define UART_TX_EN_Pin GPIO_PIN_12
#define UART_TX_EN_GPIO_Port GPIOA
#define V6_FAIL_Pin GPIO_PIN_15
#define V6_FAIL_GPIO_Port GPIOA
#define V8_FAIL_Pin GPIO_PIN_10
#define V8_FAIL_GPIO_Port GPIOC
#define V7_FAIL_Pin GPIO_PIN_11
#define V7_FAIL_GPIO_Port GPIOC
#define SYNC_300K_Pin GPIO_PIN_12
#define SYNC_300K_GPIO_Port GPIOC
#define V5_FAIL_Pin GPIO_PIN_0
#define V5_FAIL_GPIO_Port GPIOD
#define BR_EN_MCU_Pin GPIO_PIN_1
#define BR_EN_MCU_GPIO_Port GPIOD
#define V1_FAIL_Pin GPIO_PIN_5
#define V1_FAIL_GPIO_Port GPIOB
#define V2_FAIL_Pin GPIO_PIN_6
#define V2_FAIL_GPIO_Port GPIOB
#define V3_FAIL_Pin GPIO_PIN_7
#define V3_FAIL_GPIO_Port GPIOB
#define V4_FAIL_Pin GPIO_PIN_8
#define V4_FAIL_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
