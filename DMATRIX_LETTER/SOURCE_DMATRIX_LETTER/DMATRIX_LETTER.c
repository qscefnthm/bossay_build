#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include "ohos_init.h"
#include "iot_gpio.h"
#include "iot_gpio_ex.h"
#include "iot_i2c.h"

#define IIC_SDA 0
#define IIC_SCL 1
#define IIC_IDX 1
#define ADDR    0x27

#define CMD_OUT0 2
#define CMD_OUT1 3

/*
 * 8x8 font data for letter 'A'
 * Each byte = one row (LSB = rightmost column)
 * 0 = LED on, 1 = LED off (active-low column)
 */
static const uint8_t font_A[8] = {
    0b00111100, /*   ..XXXX..   */
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b01111110, /*   .XXXXXX.   */
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b00000000, /*   ........   */
};

/*
 * 8x8 font data for letter 'B'
 */
static const uint8_t font_B[8] = {
    0b01111100, /*   .XXXXX..   */
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b01111100, /*   .XXXXX..   */
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b01111100, /*   .XXXXX..   */
    0b00000000, /*   ........   */
};

/*
 * 8x8 font data for letter 'H'
 */
static const uint8_t font_H[8] = {
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b01111110, /*   .XXXXXX.   */
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b01000010, /*   .X....X.   */
    0b00000000, /*   ........   */
};

static int write_iic(uint8_t cmd, uint8_t port0, uint8_t port1)
{
    uint8_t data[3] = {cmd, port0, port1};
    int ret = IoTI2cWrite(IIC_IDX, (ADDR << 1) | 0x00, data, 3);
    if (ret != 0) {
        printf("I2C write error: 0x%x\r\n", ret);
    }
    return ret;
}

static void DisplayLetter(const uint8_t font[8])
{
    int row;
    for (row = 0; row < 8; row++) {
        write_iic(CMD_OUT0, (1 << row), ~(font[row]));
        usleep(2000);
    }
}

static void dmatrix_letter(void)
{
    int tick = 0;

    printf("dmatrix letter running...\n");

    IoTGpioInit(IIC_SDA);
    IoTGpioInit(IIC_SCL);
    IoTGpioSetFunc(IIC_SDA, IOT_GPIO_FUNC_GPIO_0_I2C1_SDA);
    IoTGpioSetFunc(IIC_SCL, IOT_GPIO_FUNC_GPIO_1_I2C1_SCL);
    IoTI2cInit(IIC_IDX, 400000);

    /* Configure both ports as output (0 = output) */
    uint8_t cfg_data[3] = {6, 0x00, 0x00};
    IoTI2cWrite(IIC_IDX, (ADDR << 1) | 0x00, cfg_data, 3);
    cfg_data[0] = 7;
    IoTI2cWrite(IIC_IDX, (ADDR << 1) | 0x00, cfg_data, 3);

    while (1) {
        /* Cycle through letters H, A, B */
        if (tick < 200) {
            DisplayLetter(font_H);
        } else if (tick < 400) {
            DisplayLetter(font_A);
        } else {
            DisplayLetter(font_B);
        }
        tick++;
        if (tick >= 600) {
            tick = 0;
        }
    }
}

APP_FEATURE_INIT(dmatrix_letter);
