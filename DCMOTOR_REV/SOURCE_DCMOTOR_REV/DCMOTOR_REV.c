#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"

#define MOTOR_PIN_A 7
#define MOTOR_PIN_B 8
#define REV_DELAY_US (2000 * 1000)

static void motor_rev_entry(void)
{
    int dir = 0;

    printf("motor rev entry called\n");

    IoTGpioInit(MOTOR_PIN_A);
    IoTGpioSetDir(MOTOR_PIN_A, IOT_GPIO_DIR_OUT);
    IoTGpioSetFunc(MOTOR_PIN_A, IOT_GPIO_FUNC_GPIO_7_GPIO);

    IoTGpioInit(MOTOR_PIN_B);
    IoTGpioSetDir(MOTOR_PIN_B, IOT_GPIO_DIR_OUT);
    IoTGpioSetFunc(MOTOR_PIN_B, IOT_GPIO_FUNC_GPIO_8_GPIO);

    while (1) {
        if (dir == 0) {
            IoTGpioSetOutputVal(MOTOR_PIN_A, 1);
            IoTGpioSetOutputVal(MOTOR_PIN_B, 0);
            printf("run...\n");
        } else {
            IoTGpioSetOutputVal(MOTOR_PIN_A, 0);
            IoTGpioSetOutputVal(MOTOR_PIN_B, 1);
            printf("rev...\n");
        }
        dir = 1 - dir;
        usleep(REV_DELAY_US);
    }
}

APP_FEATURE_INIT(motor_rev_entry);
