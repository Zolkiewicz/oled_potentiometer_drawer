#include "oled.h"
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_i2c.h"
#include <string.h>

extern I2C_HandleTypeDef hi2c1;
static uint8_t oled_buffer[OLED_buffor_size];

void oled_write_byte(uint8_t byte) {
    HAL_I2C_Mem_Write(&hi2c1, OLED_address, 0x00, 1, &byte, 1, HAL_MAX_DELAY);
}

void oled_on(void) {
    oled_write_byte(0xAF);
}

void oled_off(void) {
    oled_write_byte(0xAE);
}

void oled_clear(void) {
    memset(oled_buffer, 0, sizeof(oled_buffer));
}

void oled_update(void) {
    oled_write_byte(0x21);
    oled_write_byte(0);
    oled_write_byte(127);

    oled_write_byte(0x22);
    oled_write_byte(0);
    oled_write_byte(7);

    HAL_I2C_Mem_Write(&hi2c1, OLED_address, 0x40, 1, oled_buffer, sizeof(oled_buffer), HAL_MAX_DELAY);
}

void oled_init(void) {
    HAL_Delay(200);
    oled_write_byte(0xAE);
    
    oled_write_byte(0x20);
    oled_write_byte(0x00);

    //correct x y
    oled_write_byte(0xA1);
    oled_write_byte(0xC8);
    
    oled_write_byte(0x8D);
    oled_write_byte(0x14);

    oled_clear();
    oled_update();

    oled_write_byte(0xAF);    
}

void oled_set_pixel(uint8_t x, uint8_t y) {
    if (x >= OLED_width || y >= OLED_height) return;
    oled_buffer[x + (y / 8) * OLED_width] |= 1 << (y % 8);
}

