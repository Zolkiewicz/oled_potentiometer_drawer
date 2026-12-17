#include "oled.h"
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_i2c.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>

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

void oled_clear_pixel(uint8_t x, uint8_t y) {
    if (x >= OLED_width || y >= OLED_height) return;
    oled_buffer[x + (y / 8) * OLED_width] &= ~(1 << (y % 8));
}

_Bool oled_check_state(uint8_t x, uint8_t y) {
    if (x >= OLED_width || y >= OLED_height) return 0;
    return (oled_buffer[x + (y / 8) * OLED_width] & (1 << (y % 8))) != 0;
}

void oled_wave(void) {
    float frequency = (2.0f * 3.14159f) / (OLED_width / 2.0f);
    float phase = 0.0f;
    float scroll_speed = 0.15f;

    while (1) {
        oled_clear();

        for (uint8_t x = 0; x < OLED_width; x++) {
            uint8_t y = (uint8_t)((cosf(x * frequency + phase) + 1.0f) * 31.0f);
            oled_set_pixel(x, y);
        }

        oled_update();

        phase += scroll_speed;

        if (phase >= 2.0f * 3.14159f) {
            phase -= 2.0f * 3.14159f;
        }

        HAL_Delay(20);
    }
}

void oled_draw_line(int x0, int y0, int x1, int y1) {
  int dx = abs(x1 - x0);
  int sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0);
  int sy = y0 < y1 ? 1 : -1;
  int err = dx + dy, e2;

  while (1) {
    oled_set_pixel((uint8_t)x0, (uint8_t)y0);
    if (x0 == x1 && y0 == y1) break;
    e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}
