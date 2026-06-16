#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_adc.h"

#define ADC_PIN 13
#define ADC_IDX 6

#ifndef IOT_SUCCESS
#define IOT_SUCCESS 0
#endif

static void adc_entry(void)
{
    printf("adc_entry called\n");

    IoTGpioInit(ADC_PIN);
    IoTGpioSetDir(ADC_PIN, IOT_GPIO_DIR_IN);
    IoTGpioSetFunc(ADC_PIN, IOT_GPIO_FUNC_GPIO_13_GPIO);

    while (1) {
        unsigned short data = 0;
        int ret = IoTAdcRead(ADC_IDX, &data,
            IOT_ADC_EQU_MODEL_1, IOT_ADC_CUR_BAIS_DEFAULT, 0);
        if (ret == IOT_SUCCESS) {
            printf("read %d\n", (int)data);
        } else {
            printf("read error\n");
        }
        usleep(1000 * 1000);
    }
}

APP_FEATURE_INIT(adc_entry);
