/*
 * API_Temperatura.h
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 */


#ifndef API_INC_API_TEMPERATURA_H_
#define API_INC_API_TEMPERATURA_H_

/* Includes ****************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "API_Delay.h"   /* bool_t */


#define TEMP_INVALIDA_C   (-1000.0f)

/* Exported functions prototypes ********************************************/
void MX_ADC1_Init(void);

bool_t temperaturaInit(void);


bool_t temperaturaRead(float *tempC);

#endif /* API_INC_API_TEMPERATURA_H_ */

