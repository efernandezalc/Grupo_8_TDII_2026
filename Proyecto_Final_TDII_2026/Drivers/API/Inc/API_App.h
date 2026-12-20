/*
 * API_MEF.h
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 */
/*
 * API_App.h
 * Aplicacion: maquina de estados e integracion de los modulos.
 */

#ifndef API_INC_API_APP_H_
#define API_INC_API_APP_H_

/* Inicializa los modulos y deja la MEF en Automatico (o en Falla si la
 * primera lectura no es valida). El motor permanece detenido hasta terminar. */
void appInit(void);

/* Una pasada no bloqueante: antirrebote, Bluetooth, lectura, MEF y display.
 * Se llama continuamente desde el while(1) de main. */
void appUpdate(void);

#endif /* API_INC_API_APP_H_ */
