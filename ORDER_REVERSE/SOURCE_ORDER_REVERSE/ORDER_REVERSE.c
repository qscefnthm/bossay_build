#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
#include "iot_gpio_ex.h"
#include "iot_gpio.h"

#define LED_START_GPIO 9
#define LED_END_GPIO   13
#define STEP_DELAY_US  (300 * 1000)

static void AllLedOff(void)
{
    int i;
    for (i = LED_START_GPIO; i <= LED_END_GPIO; i++) {
        IoTGpioSetOutputVal(i, 0);
    }
}

static void OrderReverseEntry(void)
{
    int i;

    printf("order on and reverse off experiment running...\n");

    for (i = LED_START_GPIO; i <= LED_END_GPIO; i++) {
        IoTGpioInit(i);
        IoTGpioSetDir(i, IOT_GPIO_DIR_OUT);
        IoTGpioSetFunc(i, 0);
    }
    IoTGpioSetFunc(13, IOT_GPIO_FUNC_GPIO_13_GPIO);

    AllLedOff();

    while (1) {
        for (i = LED_START_GPIO; i <= LED_END_GPIO; i++) {
            IoTGpioSetOutputVal(i, 1);
            usleep(STEP_DELAY_US);
        }

        for (i = LED_END_GPIO; i >= LED_START_GPIO; i--) {
            IoTGpioSetOutputVal(i, 0);
            usleep(STEP_DELAY_US);
        }

        usleep(STEP_DELAY_US);
    }
}

APP_FEATURE_INIT(OrderReverseEntry);
