/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "stm32g0xx_hal.h"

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TIM15_CH1_RED_PWM_Pin GPIO_PIN_2
#define TIM15_CH1_RED_PWM_GPIO_Port GPIOA
#define TIM15_CH2_GREEN_PWM_Pin GPIO_PIN_3
#define TIM15_CH2_GREEN_PWM_GPIO_Port GPIOA
#define TIM16_CH1_IP1_WHITE_Pin GPIO_PIN_6
#define TIM16_CH1_IP1_WHITE_GPIO_Port GPIOA
#define TIM14_CH1_IIP1_WARM_Pin GPIO_PIN_7
#define TIM14_CH1_IIP1_WARM_GPIO_Port GPIOA
#define TIM3_CH3_IP2_WHITE_Pin GPIO_PIN_0
#define TIM3_CH3_IP2_WHITE_GPIO_Port GPIOB
#define TIM3_CH4_IP2_WARM_Pin GPIO_PIN_1
#define TIM3_CH4_IP2_WARM_GPIO_Port GPIOB
#define relay2_Pin GPIO_PIN_11
#define relay2_GPIO_Port GPIOB
#define TIM1_CH1_OP1_WARM_Pin GPIO_PIN_8
#define TIM1_CH1_OP1_WARM_GPIO_Port GPIOA
#define TIM1_CH2_OP1_WHITE_Pin GPIO_PIN_9
#define TIM1_CH2_OP1_WHITE_GPIO_Port GPIOA
#define limit_switch_1_Pin GPIO_PIN_6
#define limit_switch_1_GPIO_Port GPIOC
#define limit_switch_2_Pin GPIO_PIN_7
#define limit_switch_2_GPIO_Port GPIOC
#define TIM1_CH3_OP2_WARM_Pin GPIO_PIN_10
#define TIM1_CH3_OP2_WARM_GPIO_Port GPIOA
#define TIM1_CH4_OP2_WHITE_Pin GPIO_PIN_11
#define TIM1_CH4_OP2_WHITE_GPIO_Port GPIOA
#define relay3_Pin GPIO_PIN_15
#define relay3_GPIO_Port GPIOA
#define relay1_Pin GPIO_PIN_0
#define relay1_GPIO_Port GPIOD
#define ak_lazer_Pin GPIO_PIN_1
#define ak_lazer_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
