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
#include "stm32g4xx_hal.h"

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
#define IMU hspi1
#define LoRa_VTX hspi2
#define Baro_Mag_Sec hi2c2
#define GPS huart3
#define WIFI_BT huart2
#define IMU_GPIO_EXTI13_Pin GPIO_PIN_13
#define IMU_GPIO_EXTI13_GPIO_Port GPIOC
#define A_ADC1_IN6_Pin GPIO_PIN_0
#define A_ADC1_IN6_GPIO_Port GPIOC
#define V_ADC1_IN1_Pin GPIO_PIN_0
#define V_ADC1_IN1_GPIO_Port GPIOA
#define VTX_NSS_Pin GPIO_PIN_1
#define VTX_NSS_GPIO_Port GPIOA
#define WB_USART2_TX_Pin GPIO_PIN_2
#define WB_USART2_TX_GPIO_Port GPIOA
#define WB_USART2_RX_Pin GPIO_PIN_3
#define WB_USART2_RX_GPIO_Port GPIOA
#define IMU_SP1_NSS_Pin GPIO_PIN_4
#define IMU_SP1_NSS_GPIO_Port GPIOA
#define IMU_SP1_SCK_Pin GPIO_PIN_5
#define IMU_SP1_SCK_GPIO_Port GPIOA
#define IMU_SP1_MISO_Pin GPIO_PIN_6
#define IMU_SP1_MISO_GPIO_Port GPIOA
#define IMU_SP1_MOSI_Pin GPIO_PIN_7
#define IMU_SP1_MOSI_GPIO_Port GPIOA
#define LoRa_INT_GPIO_EXTI0_Pin GPIO_PIN_0
#define LoRa_INT_GPIO_EXTI0_GPIO_Port GPIOB
#define BARO_INT_GPIO_EXTI1_Pin GPIO_PIN_1
#define BARO_INT_GPIO_EXTI1_GPIO_Port GPIOB
#define LoRa_NSS_Pin GPIO_PIN_12
#define LoRa_NSS_GPIO_Port GPIOB
#define LV_SPI2_SCK_Pin GPIO_PIN_13
#define LV_SPI2_SCK_GPIO_Port GPIOB
#define LV_SPI2_MISO_Pin GPIO_PIN_14
#define LV_SPI2_MISO_GPIO_Port GPIOB
#define LV_SPI2_MOSI_Pin GPIO_PIN_15
#define LV_SPI2_MOSI_GPIO_Port GPIOB
#define ESC1_TIM8_CH1_Pin GPIO_PIN_6
#define ESC1_TIM8_CH1_GPIO_Port GPIOC
#define ESC2_TIM8_CH2_Pin GPIO_PIN_7
#define ESC2_TIM8_CH2_GPIO_Port GPIOC
#define ESC3_TIM8_CH3_Pin GPIO_PIN_8
#define ESC3_TIM8_CH3_GPIO_Port GPIOC
#define ESC4_TIM8_CH4_Pin GPIO_PIN_9
#define ESC4_TIM8_CH4_GPIO_Port GPIOC
#define BMS_I2C2_SDA_Pin GPIO_PIN_8
#define BMS_I2C2_SDA_GPIO_Port GPIOA
#define BMS_I2C2_SCL_Pin GPIO_PIN_9
#define BMS_I2C2_SCL_GPIO_Port GPIOA
#define GPS_USART3_TX_Pin GPIO_PIN_10
#define GPS_USART3_TX_GPIO_Port GPIOC
#define GPS_USART3_RX_Pin GPIO_PIN_11
#define GPS_USART3_RX_GPIO_Port GPIOC
#define GPS_PPS_GPIO_EXTI2_Pin GPIO_PIN_2
#define GPS_PPS_GPIO_EXTI2_GPIO_Port GPIOD
#define SWD_GPIO_OUTPUT_BOOT0_Pin GPIO_PIN_8
#define SWD_GPIO_OUTPUT_BOOT0_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
