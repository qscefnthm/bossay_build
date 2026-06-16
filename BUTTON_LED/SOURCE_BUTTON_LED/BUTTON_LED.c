#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"

#define BUTTON_GPIO    14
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

static void ButtonLedEntry(void)
{
    int i, v, prev_v = 1;
    int state = 0;

    printf("button led experiment running...\n");

    IoTGpioInit(BUTTON_GPIO);
    IoTGpioSetDir(BUTTON_GPIO, IOT_GPIO_DIR_IN);
    IoTGpioSetPull(BUTTON_GPIO, IOT_GPIO_PULL_UP);
    IoTGpioSetFunc(BUTTON_GPIO, IOT_GPIO_FUNC_GPIO_14_GPIO);

    for (i = LED_START_GPIO; i <= LED_END_GPIO; i++) {
        IoTGpioInit(i);
        IoTGpioSetDir(i, IOT_GPIO_DIR_OUT);
        IoTGpioSetFunc(i, 0);
    }
    IoTGpioSetFunc(13, IOT_GPIO_FUNC_GPIO_13_GPIO);
    AllLedOff();

    while (1) {
        IoTGpioGetInputVal(BUTTON_GPIO, &v);
        if (prev_v == 1 && v == 0) {
            if (state == 0) {
                for (i = LED_START_GPIO; i <= LED_END_GPIO; i++) {
                    IoTGpioSetOutputVal(i, 1);
                    usleep(STEP_DELAY_US);
                }
                printf("all leds on\n");
                state = 1;
            } else {
                AllLedOff();
                printf("all leds off\n");
                state = 0;
            }
        }
        prev_v = v;
        usleep(50 * 1000);
    }
}

APP_FEATURE_INIT(ButtonLedEntry);
