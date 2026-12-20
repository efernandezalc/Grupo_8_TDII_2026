/*
 * API_Bluetooth.c
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 */

#include "API_Bluetooth.h"
#include "API_Temperatura.h"
#include "API_Config.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Private defines **********************************************************/
#define RX_BUF_SIZE     64U
#define TX_BUF_SIZE     160U
#define TX_CHUNK_SIZE   32U
#define LINEA_MAX       32U

/* Private variables ********************************************************/

static uint8_t           rxByte;
static uint8_t           rxBuf[RX_BUF_SIZE];
static volatile uint16_t rxHead = 0;
static volatile uint16_t rxTail = 0;

static char     linea[LINEA_MAX];
static uint16_t lineaLen = 0;
static bool_t   lineaDesbordada = false;

static bt_cmd_t pendiente;
static bool_t   hayPendiente = false;

/* transmision */
static char              txBuf[TX_BUF_SIZE];
static uint16_t          txHead = 0;
static uint16_t          txTail = 0;
static uint8_t           txChunk[TX_CHUNK_SIZE];
static volatile bool_t   txOcupado = false;

/* Private function prototypes **********************************************/
static bool_t rxPop(uint8_t *b);
static void   txEncolar(const char *s);
static void   txEnviarPendiente(void);
static bool_t procesarLinea(const char *texto, bt_cmd_t *cmd);
static bool_t parsearNumero(const char *s, float *out);
static char  *siguienteToken(char **pos);

/* Public functions *********************************************************/
void bluetoothInit(void)
{
    rxHead = rxTail = 0;
    lineaLen = 0;
    lineaDesbordada = false;
    hayPendiente = false;
    txHead = txTail = 0;
    txOcupado = false;

    HAL_UART_Receive_IT(BT_UART_HANDLE, &rxByte, 1);
}

void bluetoothUpdate(void)
{
    uint8_t b;


    while (!hayPendiente && rxPop(&b)) {
        if (b == '\r' || b == '\n') {
            if (lineaDesbordada) {
                bluetoothSendReply("ERR LINEA");
            } else if (lineaLen > 0U) {
                linea[lineaLen] = '\0';
                bt_cmd_t cmd;
                if (procesarLinea(linea, &cmd)) {
                    pendiente = cmd;
                    hayPendiente = true;
                } else {
                    bluetoothSendReply("ERR");
                }
            }
            lineaLen = 0;
            lineaDesbordada = false;
        } else if (lineaLen < (LINEA_MAX - 1U)) {
            linea[lineaLen++] = (char)b;
        } else {
            lineaDesbordada = true;
        }
    }

    txEnviarPendiente();
}

bool_t bluetoothGetCommand(bt_cmd_t *cmd)
{
    if (cmd == NULL || !hayPendiente) {
        return false;
    }
    *cmd = pendiente;
    hayPendiente = false;
    return true;
}

void bluetoothSendStatus(float tempC, uint8_t duty, const char *modo)
{
    char msg[48];

    if (tempC <= TEMP_INVALIDA_C || tempC < 0.0f) {
        snprintf(msg, sizeof(msg), "T=--;MODO=%s;PWM=%u", (modo != NULL) ? modo : "-", (unsigned)duty);
    } else {
        int decimas = (int)(tempC * 10.0f + 0.5f);   /* sin %f (newlib-nano) */
        snprintf(msg, sizeof(msg), "T=%d.%d;MODO=%s;PWM=%u",
                 decimas / 10, decimas % 10, (modo != NULL) ? modo : "-", (unsigned)duty);
    }
    bluetoothSendReply(msg);
}

void bluetoothSendReply(const char *texto)
{
    if (texto == NULL) {
        return;
    }
    txEncolar(texto);
    txEncolar("\r\n");
}

/* Callbacks de la HAL ******************************************************/
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == BT_UART_HANDLE->Instance) {
        uint16_t sig = (uint16_t)((rxHead + 1U) % RX_BUF_SIZE);
        if (sig != rxTail) {                 /* si esta lleno, se pierde el byte */
            rxBuf[rxHead] = rxByte;
            rxHead = sig;
        }
        HAL_UART_Receive_IT(BT_UART_HANDLE, &rxByte, 1);
    }
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == BT_UART_HANDLE->Instance) {
        txOcupado = false;
    }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == BT_UART_HANDLE->Instance) {
        __HAL_UART_CLEAR_OREFLAG(huart);     /* un desborde detiene la recepcion: se rearma */
        HAL_UART_Receive_IT(BT_UART_HANDLE, &rxByte, 1);
        txOcupado = false;
    }
}

/* Private functions ********************************************************/
static bool_t rxPop(uint8_t *b)
{
    if (rxTail == rxHead) {
        return false;
    }
    *b = rxBuf[rxTail];
    rxTail = (uint16_t)((rxTail + 1U) % RX_BUF_SIZE);
    return true;
}

static void txEncolar(const char *s)
{
    while (*s != '\0') {
        uint16_t sig = (uint16_t)((txHead + 1U) % TX_BUF_SIZE);
        if (sig == txTail) {
            return;                          /* cola llena: se descarta el resto */
        }
        txBuf[txHead] = *s++;
        txHead = sig;
    }
}

static void txEnviarPendiente(void)
{
    if (txOcupado || txTail == txHead) {
        return;
    }

    uint16_t n = 0;
    while (n < TX_CHUNK_SIZE && txTail != txHead) {
        txChunk[n++] = (uint8_t)txBuf[txTail];
        txTail = (uint16_t)((txTail + 1U) % TX_BUF_SIZE);
    }

    txOcupado = true;
    if (HAL_UART_Transmit_IT(BT_UART_HANDLE, txChunk, n) != HAL_OK) {
        txOcupado = false;                   /* se pierde este bloque */
    }
}

/* Interpreta y valida una linea. Devuelve true si es un comando correcto. */
static bool_t procesarLinea(const char *texto, bt_cmd_t *cmd)
{
    char copia[LINEA_MAX];
    strncpy(copia, texto, sizeof(copia) - 1U);
    copia[sizeof(copia) - 1U] = '\0';
    for (char *p = copia; *p != '\0'; p++) {
        *p = (char)toupper((unsigned char)*p);
    }

    char *resto = copia;
    char *t0 = siguienteToken(&resto);
    char *t1 = siguienteToken(&resto);
    char *t2 = siguienteToken(&resto);
    char *t3 = siguienteToken(&resto);

    if (t0 == NULL || t3 != NULL) {
        return false;
    }

    cmd->tipo = BT_CMD_NINGUNO;
    cmd->valor = 0.0f;

    if (t1 == NULL) {                                    /* comandos sin argumento */
        if (strcmp(t0, "ESTADO") == 0)         { cmd->tipo = BT_CMD_ESTADO; }
        else if (strcmp(t0, "AUTO") == 0)      { cmd->tipo = BT_CMD_AUTO; }
        else if (strcmp(t0, "MANUAL") == 0)    { cmd->tipo = BT_CMD_MANUAL; }
        else if (strcmp(t0, "RECONOCER") == 0) { cmd->tipo = BT_CMD_RECONOCER; }
        else                                   { return false; }
        return true;
    }

    if (strcmp(t0, "PWM") == 0 && t2 == NULL) {          /* PWM n  (entero de 0 a 100) */
        float v;
        if (!parsearNumero(t1, &v) || v < 0.0f || v > 100.0f || v != (float)(int)v) {
            return false;
        }
        cmd->tipo = BT_CMD_PWM;
        cmd->valor = v;
        return true;
    }

    if (strcmp(t0, "SET") == 0 && t2 != NULL) {          /* SET ON|OFF|MAX t */
        float v;
        if (!parsearNumero(t2, &v)) {
            return false;
        }
        if (strcmp(t1, "ON") == 0)       { cmd->tipo = BT_CMD_SET_ON; }
        else if (strcmp(t1, "OFF") == 0) { cmd->tipo = BT_CMD_SET_OFF; }
        else if (strcmp(t1, "MAX") == 0) { cmd->tipo = BT_CMD_SET_MAX; }
        else                             { return false; }
        cmd->valor = v;
        return true;
    }

    return false;
}

/* Separa por espacios o tabulaciones; devuelve NULL si no quedan tokens. */
static char *siguienteToken(char **pos)
{
    char *p = *pos;
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    if (*p == '\0') {
        *pos = p;
        return NULL;
    }
    char *inicio = p;
    while (*p != '\0' && *p != ' ' && *p != '\t') {
        p++;
    }
    if (*p != '\0') {
        *p++ = '\0';
    }
    *pos = p;
    return inicio;
}

/* Numero decimal simple ("30", "28.5", "-3"). No usa sscanf/strtof. */
static bool_t parsearNumero(const char *s, float *out)
{
    if (s == NULL || *s == '\0') {
        return false;
    }

    bool_t negativo = false;
    if (*s == '-') {
        negativo = true;
        s++;
    }

    float v = 0.0f;
    bool_t hayDigitos = false;
    while (*s >= '0' && *s <= '9') {
        v = v * 10.0f + (float)(*s - '0');
        hayDigitos = true;
        s++;
    }
    if (*s == '.' || *s == ',') {
        s++;
        float peso = 0.1f;
        while (*s >= '0' && *s <= '9') {
            v += (float)(*s - '0') * peso;
            peso /= 10.0f;
            hayDigitos = true;
            s++;
        }
    }
    if (!hayDigitos || *s != '\0') {
        return false;
    }

    *out = negativo ? -v : v;
    return true;
}


/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */

UART_HandleTypeDef huart2;


void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

