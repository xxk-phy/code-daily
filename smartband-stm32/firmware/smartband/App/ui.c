#include "ui.h"
#include "oled.h"
#include "clock.h"
#include "pedometer.h"
#include "heart_rate.h"
#include "battery.h"
#include "key.h"
#include "delay.h"

#define PAGE_COUNT      3
#define AUTO_ROTATE_MS  8000U
#define STEP_GOAL       8000U

static uint8_t  s_page = 0;
static uint8_t  s_screen_on = 1;
static uint32_t s_page_since = 0;
static uint32_t s_last_draw = 0;

static const char *const k_week[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

static void draw_battery(int16_t x, int16_t y)
{
    uint8_t pct = battery_percent();
    int16_t w = 18;
    int16_t fill;

    oled_draw_rect(x, y, w, 9, 1, 0);
    oled_draw_rect(x + w, y + 2, 2, 5, 1, 1);
    fill = (int16_t)((w - 4) * pct / 100);
    if (fill > 0) {
        oled_draw_rect(x + 2, y + 2, fill, 5, 1, 1);
    }
}

static void draw_header(const char *title)
{
    oled_draw_string(0, 0, title, &Font_7x10, 1);
    draw_battery(108, 1);
}

static void page_clock(void)
{
    DateTime dt;
    char buf[16];

    clock_get(&dt);
    draw_header("CLOCK");

    snprintf(buf, sizeof(buf), "%02u:%02u", dt.hour, dt.minute);
    oled_draw_string(34, 14, buf, &Font_11x18, 1);

    snprintf(buf, sizeof(buf), ":%02u", dt.second);
    oled_draw_string(96, 22, buf, &Font_7x10, 1);

    snprintf(buf, sizeof(buf), "%04u-%02u-%02u", dt.year, dt.month, dt.day);
    oled_draw_string(12, 38, buf, &Font_7x10, 1);

    oled_draw_string(52, 50, k_week[dt.weekday % 7], &Font_7x10, 1);
}

static void page_steps(void)
{
    uint32_t steps = pedometer_steps();
    char buf[24];
    int16_t bar;

    draw_header("STEPS");

    oled_draw_num(8, 12, (int32_t)steps, 5, &Font_11x18, 1);

    snprintf(buf, sizeof(buf), "%lu m", (unsigned long)pedometer_distance_m());
    oled_draw_string(8, 34, buf, &Font_7x10, 1);

    snprintf(buf, sizeof(buf), "%u kcal", pedometer_calories());
    oled_draw_string(70, 34, buf, &Font_7x10, 1);

    /* 目标进度条 */
    bar = (int16_t)((steps >= STEP_GOAL) ? 116 : (int16_t)(steps * 116U / STEP_GOAL));
    oled_draw_rect(6, 50, 116, 7, 1, 0);
    if (bar > 2) {
        oled_draw_rect(8, 52, bar - 2, 3, 1, 1);
    }
    snprintf(buf, sizeof(buf), "%u%%", (unsigned)(steps >= STEP_GOAL ? 100 : steps * 100U / STEP_GOAL));
    oled_draw_string(48, 40, buf, &Font_7x10, 1);
}

static void page_heart(void)
{
    uint8_t bpm = hr_bpm();
    uint8_t spo2 = hr_spo2();
    char buf[20];

    draw_header("HEART");

    if (bpm == 0) {
        oled_draw_string(20, 24, "NO SIGNAL", &Font_11x18, 1);
    } else {
        oled_draw_num(26, 14, bpm, 3, &Font_11x18, 1);
        oled_draw_string(66, 22, "BPM", &Font_7x10, 1);
    }

    if (spo2) {
        snprintf(buf, sizeof(buf), "SpO2 %u%%", spo2);
    } else {
        snprintf(buf, sizeof(buf), "SpO2 --");
    }
    oled_draw_string(8, 40, buf, &Font_7x10, 1);

    snprintf(buf, sizeof(buf), "BAT %u%%", battery_percent());
    oled_draw_string(8, 52, buf, &Font_7x10, 1);

    if (hr_contact()) {
        oled_draw_string(96, 52, "PPG", &Font_7x10, 1);
    }
}

static void ui_draw(void)
{
    oled_clear();

    if (!s_screen_on) {
        oled_flush();
        return;
    }

    switch (s_page) {
    case 0:
        page_clock();
        break;
    case 1:
        page_steps();
        break;
    default:
        page_heart();
        break;
    }

    oled_flush();
}

void ui_init(void)
{
    s_page = 0;
    s_screen_on = 1;
    s_page_since = millis();
    ui_draw();
}

void ui_request_page(uint8_t page)
{
    if (page < PAGE_COUNT) {
        s_page = page;
        s_page_since = millis();
        ui_draw();
    }
}

void ui_set_screen_on(uint8_t on)
{
    s_screen_on = on ? 1 : 0;
    ui_draw();
}

void ui_on_key(uint8_t key_events)
{
    if (key_events & (KEY_EVT_KEY1_SHORT | KEY_EVT_KEY2_SHORT)) {
        if (!s_screen_on) {
            ui_set_screen_on(1);
        } else {
            s_page = (uint8_t)((s_page + 1) % PAGE_COUNT);
        }
        s_page_since = millis();
        ui_draw();
    }

    if (key_events & KEY_EVT_KEY1_LONG) {
        ui_set_screen_on(!s_screen_on);
        s_page_since = millis();
    }

    if (key_events & KEY_EVT_KEY2_LONG) {
        pedometer_reset();
        ui_draw();
    }
}

void ui_task(void)
{
    uint32_t now = millis();

    if (now - s_last_draw >= 200U) {
        s_last_draw = now;

        if (s_screen_on && (now - s_page_since) >= AUTO_ROTATE_MS) {
            s_page = (uint8_t)((s_page + 1) % PAGE_COUNT);
            s_page_since = now;
        }
        ui_draw();
    }
}
