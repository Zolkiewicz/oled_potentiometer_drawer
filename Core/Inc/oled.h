#ifndef OLED_H
#define OLED_H
#include <stdint.h>
//oled size
#define OLED_height 64
#define OLED_width 128

//buffor size
#define OLED_buffor_size OLED_height * OLED_width / 8

#define OLED_address 0x78

typedef struct OLED_cursor {
    uint8_t x;
    uint8_t y;
} OLED_cursor;

void oled_write_byte(uint8_t byte);
void oled_on(void);
void oled_off(void);
void oled_clear(void);
void oled_update(void);
void oled_init(void);
void oled_set_pixel(uint8_t x, uint8_t y);
void oled_clear_pixel(uint8_t x, uint8_t y);
_Bool oled_check_state(uint8_t x, uint8_t y);
void oled_wave(void);
void oled_draw_line(int x0, int y0, int x1, int y1);

#endif //OLED_H