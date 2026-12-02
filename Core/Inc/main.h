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
#include "stm32f1xx_hal.h"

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
#define BT_RIGHT_Pin GPIO_PIN_15
#define BT_RIGHT_GPIO_Port GPIOC
#define BT_DOWN_Pin GPIO_PIN_6
#define BT_DOWN_GPIO_Port GPIOA
#define LED_FAULT_Pin GPIO_PIN_0
#define LED_FAULT_GPIO_Port GPIOB
#define BT_CC_CV_Pin GPIO_PIN_1
#define BT_CC_CV_GPIO_Port GPIOB
#define LED_USER_Pin GPIO_PIN_11
#define LED_USER_GPIO_Port GPIOB
#define BT_OUT_ENABLE_Pin GPIO_PIN_12
#define BT_OUT_ENABLE_GPIO_Port GPIOB
#define LED_OUT_Pin GPIO_PIN_8
#define LED_OUT_GPIO_Port GPIOA
#define BT_LEFT_Pin GPIO_PIN_9
#define BT_LEFT_GPIO_Port GPIOA
#define BT_UP_Pin GPIO_PIN_15
#define BT_UP_GPIO_Port GPIOA
#define RST_Pin GPIO_PIN_3
#define RST_GPIO_Port GPIOB
#define DC_Pin GPIO_PIN_4
#define DC_GPIO_Port GPIOB
#define CS_Pin GPIO_PIN_5
#define CS_GPIO_Port GPIOB
#define PWM_V_Pin GPIO_PIN_6
#define PWM_V_GPIO_Port GPIOB
#define PWM_I_Pin GPIO_PIN_7
#define PWM_I_GPIO_Port GPIOB
#define RELAY_OUT_ENABLE_Pin GPIO_PIN_8
#define RELAY_OUT_ENABLE_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
