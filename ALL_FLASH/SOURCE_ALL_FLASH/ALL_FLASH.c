#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
#include "iot_gpio_ex.h"
#include "iot_gpio.h"

#define LED_START_GPIO 9
#define LED_END_GPIO   13
#define FLASH_DELAY_US (500 * 1000)

static void AllLedSet(int value)
{
    int i;
    for (i = LED_START_GPIO; i <= LED_END_GPIO; i++) {
        IoTGpioSetOutputVal(i, value);
    }
}

static void AllFlashEntry(void)
{
    int i;
    int value = 1;

    printf("all led flash experiment running...\n");

    for (i = LED_START_GPIO; i <= LED_END_GPIO; i++) {
        IoTGpioInit(i);
        IoTGpioSetDir(i, IOT_GPIO_DIR_OUT);
        IoTGpioSetFunc(i, 0);
    }
    IoTGpioSetFunc(13, IOT_GPIO_FUNC_GPIO_13_GPIO);

    while (1) {
        AllLedSet(value);
        value = 1 - value;
        usleep(FLASH_DELAY_US);
    }
}

APP_FEATURE_INIT(AllFlashEntry);
