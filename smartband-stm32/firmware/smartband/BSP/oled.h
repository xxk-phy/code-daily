#ifndef __OLED_H
#define __OLED_H

#include "board.h"

typedef struct {
    uint8_t w;
    uint8_t h;
    const uint16_t *data;
} FontDef;

extern const FontDef Font_7x10;
extern const FontDef Font_11x18;

void oled_init(void);
void oled_clear(void);
void oled_flush(void);

void oled_draw_pixel(int16_t x, int16_t y, uint8_t color);
void oled_draw_char(int16_t x, int16_t y, char ch, const FontDef *font, uint8_t color);
void oled_draw_string(int16_t x, int16_t y, const char *str, const FontDef *font, uint8_t color);
void oled_draw_num(int16_t x, int16_t y, int32_t num, uint8_t digits, const FontDef *font, uint8_t color);
void oled_draw_hline(int16_t x, int16_t y, int16_t w, uint8_t color);
void oled_draw_vline(int16_t x, int16_t y, int16_t h, uint8_t color);
void oled_draw_rect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t color, uint8_t fill);

#endif
