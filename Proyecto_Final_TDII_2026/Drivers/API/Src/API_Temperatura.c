/*
 * API_Temperatura.c
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 */


#include "API_Temperatura.h"
#include "API_Config.h"

/* Private function prototypes **********************************************/
static bool_t leerRaw(uint16_t *raw);
static float  adcToCelsius(uint16_t raw);
static bool_t lecturaEnRango(float tempC);

/* Public functions *********************************************************/
bool_t temperaturaInit(void)
{
    uint16_t raw;
    return leerRaw(&raw);
}

bool_t temperaturaRead(float *tempC)
{
    if (tempC == NULL) {
        return false;
    }

    uint32_t suma = 0;
    for (uint32_t i = 0; i < TEMP_MUESTRAS; i++) {
        uint16_t raw;
        if (!leerRaw(&raw)) {
            return false;
        }
        suma += raw;
    }

    float t = adcToCelsius((uint16_t)(suma / TEMP_MUESTRAS));
    if (!lecturaEnRango(t)) {
        return false;
    }

    *tempC = t;
    return true;
}

/* Private functions ********************************************************/


static bool_t leerRaw(uint16_t *raw)
{
    if (HAL_ADC_Start(TEMP_ADC_HANDLE) != HAL_OK) {
        return false;
    }
    if (HAL_ADC_PollForConversion(TEMP_ADC_HANDLE, TEMP_ADC_TIMEOUT_MS) != HAL_OK) {
        HAL_ADC_Stop(TEMP_ADC_HANDLE);
        return false;
    }
    *raw = (uint16_t)HAL_ADC_GetValue(TEMP_ADC_HANDLE);
    HAL_ADC_Stop(TEMP_ADC_HANDLE);
    return true;
}


static float adcToCelsius(uint16_t raw)
{
    float volts = ((float)raw * TEMP_VREF_V) / TEMP_ADC_MAX;
    return volts * 100.0f;
}

static bool_t lecturaEnRango(float tempC)
{
    return (tempC >= TEMP_VALIDA_MIN_C) && (tempC <= TEMP_VALIDA_MAX_C);
}
