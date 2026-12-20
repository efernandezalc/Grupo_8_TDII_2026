/*
 * API_Debouncee.h
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 */


#ifndef API_INC_API_DEBOUNCE_H_
#define API_INC_API_DEBOUNCE_H_


/*Includes ***********************************************************************/
#include "stdint.h"
#include "stdbool.h"
#include "API_Delay.h"


/*Prototipos de funciones publicas ***************************************************/


void debounceFSM_init(void);

void debounceFSM_update(void);

bool_t readKey(void);



#endif /* API_INC_API_DEBOUNCE_H_ */
