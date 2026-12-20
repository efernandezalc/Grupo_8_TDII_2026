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

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
ADC_HandleTypeDef hadc1;

 void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_10;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

