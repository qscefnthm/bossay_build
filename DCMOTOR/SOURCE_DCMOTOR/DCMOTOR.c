#include <stdio.h>
#include "ohos_init.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"

#define MOTOR_PIN_A 7
#define MOTOR_PIN_B 8

static void moto_entry(void)
{
    printf("moto_entry called\n");

    IoTGpioInit(MOTOR_PIN_A);
    IoTGpioSetDir(MOTOR_PIN_A, IOT_GPIO_DIR_OUT);
    IoTGpioSetFunc(MOTOR_PIN_A, IOT_GPIO_FUNC_GPIO_7_GPIO);

    IoTGpioInit(MOTOR_PIN_B);
    IoTGpioSetDir(MOTOR_PIN_B, IOT_GPIO_DIR_OUT);
    IoTGpioSetFunc(MOTOR_PIN_B, IOT_GPIO_FUNC_GPIO_8_GPIO);

    IoTGpioSetOutputVal(MOTOR_PIN_A, 1);
    IoTGpioSetOutputVal(MOTOR_PIN_B, 0);
}

APP_FEATURE_INIT(moto_entry);
