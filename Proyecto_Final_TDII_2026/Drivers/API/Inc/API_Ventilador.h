/*
 * API_Ventilador.h
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 * Mando del ventilador mediante PWM (porcentaje de 0 a 100).
 */

#ifndef API_INC_API_VENTILADOR_H_
#define API_INC_API_VENTILADOR_H_

#include <stdint.h>

void MX_TIM4_Init(void);

void ventiladorInit(void);


void ventiladorSetDuty(uint8_t porcentaje);


uint8_t ventiladorGetDuty(void);

#endif /* API_INC_API_VENTILADOR_H_ */
