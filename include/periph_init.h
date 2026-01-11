#pragma once
#include "stm32h7xx_hal.h"

void MX_GPIO_Init(void);
void MX_FDCAN1_Init(void);
void MX_I2C1_Init(void);
void MX_ADC1_Init(void);
void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);
void MX_USART3_UART_Init(void);
void MX_UART4_UART_Init(void);
void MX_UART5_UART_Init(void);
void MX_USART6_UART_Init(void);
void MX_USB_OTG1_HS_PCD_Init(void);

float read_vbat_volts(void);
float read_ibat_amps(void);

#define ADC_VDDA_VOLTS      3.3f
#define ADC_MAX_COUNTS      4095.0f
#define HAL_BATT_VOLT_SCALE 21.0f
#define HAL_BATT_CURR_SCALE 40.0f

/* Handles (extern) */
extern FDCAN_HandleTypeDef hfdcan1;
extern I2C_HandleTypeDef   hi2c1;
extern ADC_HandleTypeDef   hadc1;
extern UART_HandleTypeDef  huart1;
extern UART_HandleTypeDef  huart2;
extern UART_HandleTypeDef  huart3;
extern UART_HandleTypeDef  huart4;
extern UART_HandleTypeDef  huart5;
extern UART_HandleTypeDef  huart6;
extern PCD_HandleTypeDef   hpcd_USB_OTG1_HS;
