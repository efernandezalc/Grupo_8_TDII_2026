/*
 * API_Display.c
 *
 *  Created on: Dec 7, 2026
 *      Author: Lenovo
 *

 */

#include "API_Display.h"
#include "API_Temperatura.h"
#include "API_Config.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Private defines **********************************************************/
#define OLED_W          128
#define OLED_H          64
#define OLED_PAGES      (OLED_H / 8)
#define LINEA_MAX       16

/* Private types ************************************************************/
typedef struct {
    char    c;
    uint8_t col[5];
} glyph_t;

/* Private variables ********************************************************/
static uint8_t fb[OLED_W * OLED_PAGES];
static bool_t  displayOk = false;


static char ultL1[LINEA_MAX], ultL2[LINEA_MAX], ultL3[LINEA_MAX], ultMsg[LINEA_MAX];

static const glyph_t fuente[] = {
    {' ', {0x00,0x00,0x00,0x00,0x00}}, {'%', {0x23,0x13,0x08,0x64,0x62}},
    {'-', {0x08,0x08,0x08,0x08,0x08}}, {'.', {0x00,0x60,0x60,0x00,0x00}},
    {':', {0x00,0x36,0x36,0x00,0x00}}, {'/', {0x20,0x10,0x08,0x04,0x02}},
    {'=', {0x14,0x14,0x14,0x14,0x14}},
    {'0', {0x3E,0x51,0x49,0x45,0x3E}}, {'1', {0x00,0x42,0x7F,0x40,0x00}},
    {'2', {0x42,0x61,0x51,0x49,0x46}}, {'3', {0x21,0x41,0x45,0x4B,0x31}},
    {'4', {0x18,0x14,0x12,0x7F,0x10}}, {'5', {0x27,0x45,0x45,0x45,0x39}},
    {'6', {0x3C,0x4A,0x49,0x49,0x30}}, {'7', {0x01,0x71,0x09,0x05,0x03}},
    {'8', {0x36,0x49,0x49,0x49,0x36}}, {'9', {0x06,0x49,0x49,0x29,0x1E}},
    {'A', {0x7E,0x11,0x11,0x11,0x7E}}, {'B', {0x7F,0x49,0x49,0x49,0x36}},
    {'C', {0x3E,0x41,0x41,0x41,0x22}}, {'D', {0x7F,0x41,0x41,0x41,0x3E}},
    {'E', {0x7F,0x49,0x49,0x49,0x41}}, {'F', {0x7F,0x09,0x09,0x09,0x01}},
    {'G', {0x3E,0x41,0x49,0x49,0x7A}}, {'H', {0x7F,0x08,0x08,0x08,0x7F}},
    {'I', {0x00,0x41,0x7F,0x41,0x00}}, {'J', {0x20,0x40,0x41,0x3F,0x01}},
    {'K', {0x7F,0x08,0x14,0x22,0x41}}, {'L', {0x7F,0x40,0x40,0x40,0x40}},
    {'M', {0x7F,0x02,0x0C,0x02,0x7F}}, {'N', {0x7F,0x04,0x08,0x10,0x7F}},
    {'O', {0x3E,0x41,0x41,0x41,0x3E}}, {'P', {0x7F,0x09,0x09,0x09,0x06}},
    {'Q', {0x3E,0x41,0x51,0x21,0x5E}}, {'R', {0x7F,0x09,0x19,0x29,0x46}},
    {'S', {0x46,0x49,0x49,0x49,0x31}}, {'T', {0x01,0x01,0x7F,0x01,0x01}},
    {'U', {0x3F,0x40,0x40,0x40,0x3F}}, {'V', {0x1F,0x20,0x40,0x20,0x1F}},
    {'W', {0x3F,0x40,0x38,0x40,0x3F}}, {'X', {0x63,0x14,0x08,0x14,0x63}},
    {'Y', {0x07,0x08,0x70,0x08,0x07}}, {'Z', {0x61,0x51,0x49,0x45,0x43}},
};


static const uint8_t initCmds[] = {
    0xAE,             /* display off                        */
    0xD5, 0x80,       /* divisor de reloj                   */
    0xA8, 0x3F,       /* multiplex 1/64                     */
    0xD3, 0x00,       /* offset vertical                    */
    0x40,             /* linea de inicio 0                  */
    0x8D, 0x14,       /* bomba de carga interna habilitada  */
    0x20, 0x00,       /* direccionamiento horizontal        */
    0xA1,             /* remapeo de segmentos               */
    0xC8,             /* direccion de barrido de COM        */
    0xDA, 0x12,       /* configuracion de pines COM         */
    0x81, 0xCF,       /* contraste                          */
    0xD9, 0xF1,       /* precarga                           */
    0xDB, 0x40,       /* nivel VCOMH                        */
    0xA4,             /* mostrar contenido de la RAM        */
    0xA6,             /* polaridad normal                   */
    0xAF              /* display on                         */
};

/* Private function prototypes **********************************************/
static bool_t enviarComandos(const uint8_t *cmds, uint16_t n);
static bool_t volcarPantalla(void);
static void   limpiarPantalla(void);
static void   setPixel(int x, int y);
static void   rellenar(int x, int y, int w, int h);
static void   dibujarCaracter(int x, int y, char c, int escala);
static void   dibujarTexto(int x, int y, const char *s, int escala);
static void   formatearTemp(char *dst, size_t n, float tempC);

/* Public functions *********************************************************/
bool_t displayInit(void)
{
    displayOk = false;

    if (HAL_I2C_IsDeviceReady(DISP_I2C_HANDLE, DISP_I2C_ADDR, 2, DISP_I2C_TIMEOUT_MS) != HAL_OK) {
        return false;
    }
    if (!enviarComandos(initCmds, sizeof(initCmds))) {
        return false;
    }

    displayOk = true;
    memset(ultL1, 0, sizeof(ultL1));
    memset(ultL2, 0, sizeof(ultL2));
    memset(ultL3, 0, sizeof(ultL3));
    memset(ultMsg, 0, sizeof(ultMsg));
    limpiarPantalla();
    return volcarPantalla();
}

void displayUpdate(float tempC, uint8_t duty, const char *modo)
{
    if (!displayOk) {
        return;
    }
    if (duty > 100U) {
        duty = 100U;
    }

    char l1[LINEA_MAX], l2[LINEA_MAX], l3[LINEA_MAX];
    formatearTemp(l1, sizeof(l1), tempC);
    snprintf(l2, sizeof(l2), "MODO: %s", (modo != NULL) ? modo : "-");
    snprintf(l3, sizeof(l3), "PWM=%u%%", (unsigned)duty);

    /* sin cambios: no se redibuja (el volcado por I2C es lo mas lento) */
    if (strcmp(l1, ultL1) == 0 && strcmp(l2, ultL2) == 0 && strcmp(l3, ultL3) == 0) {
        return;
    }

    limpiarPantalla();
    dibujarTexto(0, 0,  l1, 2);
    dibujarTexto(0, 26, l2, 1);
    dibujarTexto(0, 42, l3, 2);
    if (volcarPantalla()) {
        strcpy(ultL1, l1); strcpy(ultL2, l2); strcpy(ultL3, l3);
        ultMsg[0] = '\0';
    }
}

void displayShowMessage(const char *texto)
{
    if (!displayOk || texto == NULL) {
        return;
    }

    char msg[11];
    strncpy(msg, texto, sizeof(msg) - 1);
    msg[sizeof(msg) - 1] = '\0';

    if (strcmp(msg, ultMsg) == 0) {
        return;                         /* ya esta en pantalla */
    }

    limpiarPantalla();
    int ancho = (int)strlen(msg) * 12;  /* 6 px por caracter, escala 2 */
    dibujarTexto((OLED_W - ancho) / 2, 24, msg, 2);
    if (volcarPantalla()) {
        strcpy(ultMsg, msg);
        ultL1[0] = ultL2[0] = ultL3[0] = '\0';
    }
}

/* Private functions ********************************************************/
static bool_t enviarComandos(const uint8_t *cmds, uint16_t n)
{
    return HAL_I2C_Mem_Write(DISP_I2C_HANDLE, DISP_I2C_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT,
                             (uint8_t *)cmds, n, DISP_I2C_TIMEOUT_MS) == HAL_OK;
}

static bool_t volcarPantalla(void)
{
    static const uint8_t area[] = { 0x21, 0, OLED_W - 1, 0x22, 0, OLED_PAGES - 1 };
    if (!enviarComandos(area, sizeof(area))) {
        return false;
    }
    return HAL_I2C_Mem_Write(DISP_I2C_HANDLE, DISP_I2C_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT,
                             fb, sizeof(fb), DISP_I2C_TIMEOUT_MS * 4U) == HAL_OK;
}

static void limpiarPantalla(void)
{
    memset(fb, 0, sizeof(fb));
}

static void setPixel(int x, int y)
{
    if (x < 0 || x >= OLED_W || y < 0 || y >= OLED_H) {
        return;
    }
    fb[(y / 8) * OLED_W + x] |= (uint8_t)(1U << (y % 8));
}

static void rellenar(int x, int y, int w, int h)
{
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            setPixel(x + i, y + j);
        }
    }
}

static void dibujarCaracter(int x, int y, char c, int escala)
{
    c = (char)toupper((unsigned char)c);

    const glyph_t *g = &fuente[0];      /* por defecto: espacio */
    for (size_t k = 0; k < sizeof(fuente) / sizeof(fuente[0]); k++) {
        if (fuente[k].c == c) {
            g = &fuente[k];
            break;
        }
    }

    for (int col = 0; col < 5; col++) {
        for (int fila = 0; fila < 7; fila++) {
            if (g->col[col] & (1U << fila)) {
                rellenar(x + col * escala, y + fila * escala, escala, escala);
            }
        }
    }
}

static void dibujarTexto(int x, int y, const char *s, int escala)
{
    while (*s != '\0') {
        dibujarCaracter(x, y, *s, escala);
        x += 6 * escala;
        s++;
    }
}


static void formatearTemp(char *dst, size_t n, float tempC)
{
    if (tempC <= TEMP_INVALIDA_C || tempC < 0.0f) {
        snprintf(dst, n, "T=--.-C");
        return;
    }
    int decimas = (int)(tempC * 10.0f + 0.5f);
    snprintf(dst, n, "T=%d.%dC", decimas / 10, decimas % 10);
}


/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */

I2C_HandleTypeDef hi2c1;

void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 400000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}
