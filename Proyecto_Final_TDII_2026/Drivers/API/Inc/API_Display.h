/*
 * API_Display.h
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 */

#ifndef API_INC_API_DISPLAY_H_
#define API_INC_API_DISPLAY_H_

#include <stdint.h>
#include <stdbool.h>
#include "API_Delay.h"


bool_t displayInit(void);


void MX_I2C1_Init(void);

void displayUpdate(float tempC, uint8_t duty, const char *modo);


void displayShowMessage(const char *texto);

#endif /* API_INC_API_DISPLAY_H_ */
