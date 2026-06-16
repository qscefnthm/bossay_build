#include <stdio.h>
#include "ohos_init.h"
#include "iot_gpio_ex.h"
#include "iot_gpio.h"

#define OUT_GPIO 13

static void LEDtest(void)
{
    IoTGpioInit(OUT_GPIO);
    IoTGpioSetFunc(OUT_GPIO, IOT_GPIO_FUNC_GPIO_13_GPIO);
    IoTGpioSetDir(OUT_GPIO, IOT_GPIO_DIR_OUT);
    IoTGpioSetOutputVal(OUT_GPIO, 1);
}

APP_FEATURE_INIT(LEDtest);
