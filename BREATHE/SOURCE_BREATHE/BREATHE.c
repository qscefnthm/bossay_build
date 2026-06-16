#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
#include "iot_gpio_ex.h"
#include "iot_gpio.h"
#include "iot_pwm.h"

#define PWM_GPIO 9

static void pwm_entry(void)
{
    printf("pwm_entry called\n");
    IoTGpioInit(PWM_GPIO);
    IoTGpioSetDir(PWM_GPIO, IOT_GPIO_DIR_OUT);
    IoTGpioSetFunc(PWM_GPIO, IOT_GPIO_FUNC_GPIO_9_PWM0_OUT);
    IoTPwmInit(0);

    int i;
    while (1) {
        for (i = 0; i < 100; i++) {
            IoTPwmStart(0, i, 40000);
            usleep(10 * 1000);
        }
        for (i = 100; i >= 0; i--) {
            IoTPwmStart(0, i, 40000);
            usleep(10 * 1000);
        }
    }
}

APP_FEATURE_INIT(pwm_entry);
