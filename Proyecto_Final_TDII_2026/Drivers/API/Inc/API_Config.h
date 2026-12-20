/*
 * API_Config.h
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 */

/*
 * API_Config.h
 */

#ifndef API_INC_API_CONFIG_H_
#define API_INC_API_CONFIG_H_

#include "main.h"


extern ADC_HandleTypeDef  hadc1;
extern TIM_HandleTypeDef  htim4;
extern I2C_HandleTypeDef  hi2c1;
extern UART_HandleTypeDef huart2;

/* ---- Temperatura */
#define TEMP_ADC_HANDLE        (&hadc1)
#define TEMP_VREF_V            3.3f
#define TEMP_ADC_MAX           4095.0f
#define TEMP_MUESTRAS          8U
#define TEMP_ADC_TIMEOUT_MS    2U
#define TEMP_VALIDA_MIN_C      2.0f
#define TEMP_VALIDA_MAX_C      110.0f

/* ---- Ventilador  */
#define VENT_TIM_HANDLE        (&htim4)
#define VENT_TIM_CHANNEL       TIM_CHANNEL_3

/* ---- Display OLED  */
#define DISP_I2C_HANDLE        (&hi2c1)
#define DISP_I2C_ADDR          (0x3C << 1)
#define DISP_I2C_TIMEOUT_MS    50U

/* ---- Bluetooth (UART con interrupcion) */
#define BT_UART_HANDLE         (&huart2)

/* ---- Control automatico */
#define T_ON_INICIAL_C         30.0f
#define T_OFF_INICIAL_C        28.0f
#define T_MAX_INICIAL_C        40.0f
#define D_MIN_PORC             30.0f
#define UMBRAL_MIN_C           5.0f
#define UMBRAL_MAX_C           100.0f

/* ---- Tiempos de las tareas periodicas */
#define PERIODO_LECTURA_MS     100U
#define PERIODO_DISPLAY_MS     500U

#endif /* API_INC_API_CONFIG_H_ */
