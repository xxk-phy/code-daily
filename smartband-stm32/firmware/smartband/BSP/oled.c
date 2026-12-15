#include "oled.h"
#include "soft_i2c.h"
#include "delay.h"

static uint8_t s_fb[8][128];

static void oled_cmd(const uint8_t *cmds, uint16_t len)
{
    i2c_write_bytes(OLED_I2C_ADDR, 0x00, cmds, len);
}

void oled_init(void)
{
    static const uint8_t init_seq[] = {
        0xAE, 0x20, 0x00, 0xB0, 0xC8, 0x00, 0x10, 0x40,
        0x81, 0xCF, 0xA1, 0xA6, 0xA8, 0x3F, 0xA4, 0xD3,
        0x00, 0xD5, 0x80, 0xD9, 0xF1, 0xDA, 0x12, 0xDB,
        0x40, 0x8D, 0x14, 0xAF
    };

    delay_ms(100);
    oled_cmd(init_seq, sizeof(init_seq));
    oled_clear();
    oled_flush();
}

void oled_clear(void)
{
    memset(s_fb, 0x00, sizeof(s_fb));
}

void oled_flush(void)
{
    uint8_t page;
    uint8_t pos[3];

    for (page = 0; page < 8; page++) {
        pos[0] = 0xB0 | page;
        pos[1] = 0x00;
        pos[2] = 0x10;
        oled_cmd(pos, 3);
        i2c_write_bytes(OLED_I2C_ADDR, 0x40, s_fb[page], 128);
    }
}

void oled_draw_pixel(int16_t x, int16_t y, uint8_t color)
{
    if (x < 0 || x >= 128 || y < 0 || y >= 64) {
        return;
    }
    if (color) {
        s_fb[y >> 3][x] |= (uint8_t)(1U << (y & 0x07));
    } else {
        s_fb[y >> 3][x] &= (uint8_t)~(1U << (y & 0x07));
    }
}

void oled_draw_char(int16_t x, int16_t y, char ch, const FontDef *font, uint8_t color)
{
    uint16_t i, j;
    uint16_t row_bits;
    uint8_t idx;

    if (ch < 32 || ch > 126) {
        ch = '?';
    }
    idx = (uint8_t)(ch - 32);

    for (i = 0; i < font->h; i++) {
        row_bits = font->data[idx * font->h + i];
        for (j = 0; j < font->w; j++) {
            if (row_bits & (uint16_t)(1U << (15 - j))) {
                oled_draw_pixel(x + j, y + i, color);
            } else if (color == 0) {
                oled_draw_pixel(x + j, y + i, 0);
            }
        }
    }
}

void oled_draw_string(int16_t x, int16_t y, const char *str, const FontDef *font, uint8_t color)
{
    while (*str) {
        oled_draw_char(x, y, *str, font, color);
        x += font->w + 1;
        str++;
    }
}

void oled_draw_num(int16_t x, int16_t y, int32_t num, uint8_t digits, const FontDef *font, uint8_t color)
{
    char buf[12];
    uint8_t i;
    bool neg = false;

    if (digits > 10) {
        digits = 10;
    }
    if (num < 0) {
        neg = true;
        num = -num;
    }

    buf[digits] = '\0';
    for (i = digits; i > 0; i--) {
        buf[i - 1] = (char)('0' + (num % 10));
        num /= 10;
    }
    if (neg) {
        oled_draw_char(x - font->w - 1, y, '-', font, color);
    }
    oled_draw_string(x, y, buf, font, color);
}

void oled_draw_hline(int16_t x, int16_t y, int16_t w, uint8_t color)
{
    int16_t i;
    for (i = 0; i < w; i++) {
        oled_draw_pixel(x + i, y, color);
    }
}

void oled_draw_vline(int16_t x, int16_t y, int16_t h, uint8_t color)
{
    int16_t i;
    for (i = 0; i < h; i++) {
        oled_draw_pixel(x, y + i, color);
    }
}

void oled_draw_rect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t color, uint8_t fill)
{
    int16_t i, j;

    if (fill) {
        for (j = 0; j < h; j++) {
            for (i = 0; i < w; i++) {
                oled_draw_pixel(x + i, y + j, color);
            }
        }
    } else {
        oled_draw_hline(x, y, w, color);
        oled_draw_hline(x, y + h - 1, w, color);
        oled_draw_vline(x, y, h, color);
        oled_draw_vline(x + w - 1, y, h, color);
    }
}
