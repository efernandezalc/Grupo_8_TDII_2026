/*
 * API_App.c
 * Logica de la aplicacion (antes en main.c). El estado es privado (static).
 */

#include "API_App.h"
#include "API_Config.h"
#include "API_GPIO.h"
#include "API_Debounce.h"
#include "API_Delay.h"
#include "API_Temperatura.h"
#include "API_Ventilador.h"
#include "API_Display.h"
#include "API_Bluetooth.h"

/* Private variables ********************************************************/
static volatile uint32_t adcRaw = 0;
static volatile float    tempC = 0.0f;
static volatile uint8_t  lecturaOk = 0;
static uint8_t           modoManual = 0;
static uint32_t          ultimaActualizacion = 0;
static uint8_t           ventilacionAutoActiva = 0U;

static uint8_t           pwmManual = 50U;                 /* comando PWM n */
static const float       tOn  = T_ON_INICIAL_C;           /* 30 C */
static const float       tOff = T_OFF_INICIAL_C;          /* 28 C */
static const float       tMax = T_MAX_INICIAL_C;          /* 40 C */

/* Private function prototypes **********************************************/
static void aplicarLeds(void);
static void procesarBluetooth(void);

/* Public functions *********************************************************/
void appInit(void)
{
    ventiladorInit();

    if (displayInit()) {
        displayShowMessage("GRUPO 8");
    }

    debounceFSM_init();
    bluetoothInit();

    writeLedOn_GPIO(LD1_Pin);
    writeLedOff_GPIO(LD2_Pin);
}

void appUpdate(void)
{
    debounceFSM_update();
    bluetoothUpdate();          /* antes del retorno temprano: se atiende en cada vuelta */
    procesarBluetooth();

    if (readKey()) {
        modoManual = !modoManual;
        aplicarLeds();
        bluetoothSendReply("MODO CAMBIADO");
    }

    uint32_t ahora = HAL_GetTick();
    if ((uint32_t)(ahora - ultimaActualizacion) < 500U) {
        return;
    }
    ultimaActualizacion = ahora;

    lecturaOk = 0;
    if (HAL_ADC_Start(TEMP_ADC_HANDLE) == HAL_OK) {
        if (HAL_ADC_PollForConversion(TEMP_ADC_HANDLE, 10) == HAL_OK) {
            adcRaw = HAL_ADC_GetValue(TEMP_ADC_HANDLE);
            tempC = adcRaw * 330.0f / 4095.0f;
            lecturaOk = 1;
        }
        HAL_ADC_Stop(TEMP_ADC_HANDLE);
    }

    uint8_t pwm = 0U;

    if (lecturaOk) {
        if (tempC >= tOn) {
            ventilacionAutoActiva = 1U;
        } else if (tempC < tOff) {
            ventilacionAutoActiva = 0U;
        }

        if (modoManual) {
            pwm = pwmManual;
        } else if (ventilacionAutoActiva) {
            if (tempC >= tMax) {
                pwm = 100U;
            } else if (tempC <= tOn) {
                pwm = (uint8_t)D_MIN_PORC;
            } else {
                pwm = (uint8_t)(D_MIN_PORC + (tempC - tOn) * (100.0f - D_MIN_PORC) / (tMax - tOn));
            }
        }
    } else {
        pwm = 100U;                                  /* falla: ventilacion maxima */
    }

    ventiladorSetDuty(pwm);

    if (lecturaOk) {
        displayUpdate(tempC, pwm, modoManual ? "MANUAL" : "AUTO");
    } else {
        displayShowMessage("FALLA ADC");
    }
}

/* Private functions ********************************************************/
static void aplicarLeds(void)
{
    if (modoManual) {
        writeLedOff_GPIO(LD1_Pin);
        writeLedOn_GPIO(LD2_Pin);
    } else {
        writeLedOff_GPIO(LD2_Pin);
        writeLedOn_GPIO(LD1_Pin);
    }
}

static void procesarBluetooth(void)
{
    bt_cmd_t cmd;

    if (!bluetoothGetCommand(&cmd)) {
        return;
    }

    switch (cmd.tipo) {
    case BT_CMD_ESTADO:
        if (lecturaOk) {
            bluetoothSendStatus(tempC, ventiladorGetDuty(),
                                modoManual ? "MANUAL" : "AUTO");
        } else {
            bluetoothSendReply("ERR LECTURA");
        }
        break;

    case BT_CMD_MANUAL:
        modoManual = 1U;
        writeLedOff_GPIO(LD1_Pin);
        writeLedOn_GPIO(LD2_Pin);
        bluetoothSendReply("OK");
        break;

    case BT_CMD_AUTO:
        modoManual = 0U;
        writeLedOff_GPIO(LD2_Pin);
        writeLedOn_GPIO(LD1_Pin);
        bluetoothSendReply("OK");
        break;

    case BT_CMD_PWM:
        if (modoManual) {
            pwmManual = (uint8_t)cmd.valor;
            bluetoothSendReply("OK");
        } else {
            bluetoothSendReply("ERR MODO");
        }
        break;

    default:
        bluetoothSendReply("ERR COMANDO");
        break;
    }
}
