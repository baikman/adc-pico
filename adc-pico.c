#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/i2c.h"
#include "ssd1306.h"

#define BLUE 6
#define RED 7
#define WHITE 8

// 12-bit conversion, assume max value == ADC_VREF == 3.3 V
const float conversion_factor = 3.3f / (1 << 12);
uint16_t result;

float redBuff[8];
float blueBuff[8];

void sampleLights(uint8_t cycles) {
    for (int i = 0; i < cycles; i++) {
        gpio_put(RED, 1);
        result = adc_read();
        // printf("Voltage RED: %f V\n", result, result * conversion_factor);
        redBuff[i] = result * conversion_factor;
        sleep_ms(2);
        gpio_put(RED, 0);
        sleep_ms(2);
        gpio_put(BLUE, 1);
        result = adc_read();
        // printf("Voltage BLUE: %f V\n", result, result * conversion_factor);
        blueBuff[i] = result * conversion_factor;
        sleep_ms(2);
        gpio_put(BLUE, 0);
    }
    return;
}

int main() {
    stdio_init_all();
    adc_init();
    gpio_init(RED);
    gpio_set_dir(RED, GPIO_OUT);
    gpio_init(BLUE);
    gpio_set_dir(BLUE, GPIO_OUT);
    gpio_init(WHITE);
    gpio_set_dir(WHITE, GPIO_OUT);
    // Make sure GPIO is high-impedance, no pullups etc
    adc_gpio_init(26);
    // Select ADC input 0 (GPIO26)
    adc_select_input(0);
    i2c_inst_t *i2c = i2c0;
    ssd1306_init(i2c, 4, 5, SSD1306_I2C_ADDR);
    ssd1306_blink();
    while (1) {
        gpio_put(WHITE, 1);
        result = adc_read();
        printf("Voltage WHITE: %f V\n", result, result * conversion_factor);
        if (result * conversion_factor > 0.5) {
            // gpio_put(WHITE, 0);
            sampleLights(8);
            printf("Red: \n");
            for (int i = 0; i < 8; i++) {
                printf("%f \n", redBuff[i]);
            }
            printf("Blue: \n");
            for (int i = 0; i < 8; i++) {
                printf("%f \n", blueBuff[i]);
            }
        }
        sleep_ms(2);
        // ssd1306_blink();
    }
}