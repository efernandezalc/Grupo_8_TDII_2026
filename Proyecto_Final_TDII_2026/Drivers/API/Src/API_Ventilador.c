/*
 * API_Ventilador.c
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 */
#include "API_Ventilador.h"
#include "API_Config.h"

static uint8_t dutyActual = 0;

void ventiladorInit(void)
{
    dutyActual = 0;
    __HAL_TIM_SET_COMPARE(VENT_TIM_HANDLE, VENT_TIM_CHANNEL, 0);
    HAL_TIM_PWM_Start(VENT_TIM_HANDLE, VENT_TIM_CHANNEL);
}

void ventiladorSetDuty(uint8_t porcentaje)
{
    if (porcentaje > 100U) {
        porcentaje = 100U;
    }


    uint64_t arr = (uint64_t)__HAL_TIM_GET_AUTORELOAD(VENT_TIM_HANDLE);
    uint32_t ccr = (uint32_t)(((uint64_t)porcentaje * (arr + 1U)) / 100U);

    __HAL_TIM_SET_COMPARE(VENT_TIM_HANDLE, VENT_TIM_CHANNEL, ccr);
    dutyActual = porcentaje;
}

uint8_t ventiladorGetDuty(void)
{
    return dutyActual;
}

