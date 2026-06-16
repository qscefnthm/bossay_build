#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
#include "iot_gpio_ex.h"
#include "iot_gpio.h"

#define LED_GPIO 9

static void led(void)
{
    printf("led running...\n");
    IoTGpioInit(LED_GPIO);
    IoTGpioSetDir(LED_GPIO, IOT_GPIO_DIR_OUT);
    IoTGpioSetFunc(LED_GPIO, IOT_GPIO_FUNC_GPIO_9_GPIO);

    int v = 1;
    while (1) {
        IoTGpioSetOutputVal(LED_GPIO, v);
        v = 1 - v;
        usleep(200 * 1000);
    }
}

APP_FEATURE_INIT(led);
