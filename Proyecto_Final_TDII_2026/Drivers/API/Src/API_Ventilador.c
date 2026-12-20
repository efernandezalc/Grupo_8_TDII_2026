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

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
TIM_HandleTypeDef htim4;

void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 15;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 999;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */
  HAL_TIM_MspPostInit(&htim4);

}
