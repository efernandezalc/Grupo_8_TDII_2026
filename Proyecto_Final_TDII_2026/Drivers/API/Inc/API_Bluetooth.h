/*
 * API_Bluetooth.h
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo

* Comandos:
 *   ESTADO | AUTO | MANUAL | PWM n | SET ON t | SET OFF t | SET MAX t | RECONOCER
 */

#ifndef API_INC_API_BLUETOOTH_H_
#define API_INC_API_BLUETOOTH_H_

#include <stdint.h>
#include <stdbool.h>
#include "API_Delay.h"

typedef enum {
    BT_CMD_NINGUNO,
    BT_CMD_ESTADO,
    BT_CMD_AUTO,
    BT_CMD_MANUAL,
    BT_CMD_PWM,
    BT_CMD_RECONOCER,
    BT_CMD_SET_ON,
    BT_CMD_SET_OFF,
    BT_CMD_SET_MAX
} bt_cmd_tipo_t;

typedef struct {
    bt_cmd_tipo_t tipo;
    float         valor;
} bt_cmd_t;


void bluetoothInit(void);

void bluetoothUpdate(void);


bool_t bluetoothGetCommand(bt_cmd_t *cmd);

void MX_USART2_UART_Init(void);


void bluetoothSendStatus(float tempC, uint8_t duty, const char *modo);


void bluetoothSendReply(const char *texto);

#endif /* API_INC_API_BLUETOOTH_H_ */
