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
#include "API_Delay.h"   /* bool_t */

/* Inicializa el controlador del OLED. true si el display responde. */
bool_t displayInit(void);

/* Presenta temperatura, mando (0-100 %) y nombre del modo.
 * Si tempC es TEMP_INVALIDA_C muestra "--.-". Solo redibuja si algo cambio. */
void displayUpdate(float tempC, uint8_t duty, const char *modo);

/* Presenta un mensaje de una linea (maximo 10 caracteres) en letra grande. */
void displayShowMessage(const char *texto);

#endif /* API_INC_API_DISPLAY_H_ */
