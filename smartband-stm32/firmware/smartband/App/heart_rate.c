#include "heart_rate.h"
#include "max30102.h"
#include "delay.h"

#include <math.h>

static float    s_dc_ir = 0.0f;
static float    s_dc_red = 0.0f;
static float    s_prev_ac = 0.0f;
static float    s_max_ac = 0.0f;
static float    s_min_ac = 0.0f;
static float    s_max_red = 0.0f;
static float    s_min_red = 0.0f;
static uint32_t s_last_beat_ms = 0;
static uint32_t s_last_calc_ms = 0;
static uint8_t  s_bpm = 0;
static uint8_t  s_spo2 = 0;
static uint8_t  s_contact = 0;
static uint8_t  s_inited = 0;

void hr_init(void)
{
    s_dc_ir = 0.0f;
    s_dc_red = 0.0f;
    s_prev_ac = 0.0f;
    s_max_ac = 0.0f;
    s_min_ac = 0.0f;
    s_max_red = 0.0f;
    s_min_red = 0.0f;
    s_bpm = 0;
    s_spo2 = 0;
    s_contact = 0;
    s_inited = (max30102_init() == 0) ? 1 : 0;
}

void hr_task(void)
{
    uint32_t red[16];
    uint32_t ir[16];
    uint8_t n;
    uint8_t i;
    float ac_ir;
    float ac_red;
    uint32_t now;

    if (!s_inited) {
        return;
    }

    n = max30102_read_fifo(red, ir, 16);
    if (n == 0) {
        return;
    }

    now = millis();

    for (i = 0; i < n; i++) {
        if (s_dc_ir == 0.0f) {
            s_dc_ir = (float)ir[i];
            s_dc_red = (float)red[i];
            continue;
        }

        s_dc_ir = s_dc_ir * 0.98f + (float)ir[i] * 0.02f;
        s_dc_red = s_dc_red * 0.98f + (float)red[i] * 0.02f;

        ac_ir = (float)ir[i] - s_dc_ir;
        ac_red = (float)red[i] - s_dc_red;

        if (ac_ir > s_max_ac) s_max_ac = ac_ir;
        if (ac_ir < s_min_ac) s_min_ac = ac_ir;
        if (ac_red > s_max_red) s_max_red = ac_red;
        if (ac_red < s_min_red) s_min_red = ac_red;

        /* 上升沿过零 + 不应期判定心跳 */
        if (s_prev_ac < 0.0f && ac_ir >= 0.0f) {
            if (s_last_beat_ms != 0) {
                uint32_t interval = now - s_last_beat_ms;
                if (interval > 300 && interval < 1500) {
                    uint8_t bpm = (uint8_t)(60000U / interval);
                    if (bpm >= 40 && bpm <= 180) {
                        s_bpm = (uint8_t)((s_bpm == 0) ? bpm : (s_bpm * 2 + bpm) / 3);
                    }
                }
            }
            s_last_beat_ms = now;
        }
        s_prev_ac = ac_ir;
    }

    s_contact = (s_dc_ir > 20000.0f) ? 1 : 0;

    /* 每 2 秒算一次血氧 */
    if (now - s_last_calc_ms >= 2000) {
        if (s_contact && (s_max_ac - s_min_ac) > 200.0f && s_dc_ir > 0.0f && s_dc_red > 0.0f) {
            float ac_ir_amp = s_max_ac - s_min_ac;
            float ac_red_amp = s_max_red - s_min_red;
            float r = (ac_red_amp / s_dc_red) / (ac_ir_amp / s_dc_ir);
            int32_t spo2 = (int32_t)(110.0f - 25.0f * r);

            if (spo2 > 100) spo2 = 100;
            if (spo2 < 90) spo2 = 90;
            s_spo2 = (uint8_t)spo2;
        }

        s_max_ac = 0.0f;
        s_min_ac = 0.0f;
        s_max_red = 0.0f;
        s_min_red = 0.0f;
        s_last_calc_ms = now;

        if (!s_contact) {
            s_bpm = 0;
            s_spo2 = 0;
            s_last_beat_ms = 0;
        }
    }
}

uint8_t hr_bpm(void)
{
    return s_bpm;
}

uint8_t hr_spo2(void)
{
    return s_spo2;
}

uint8_t hr_contact(void)
{
    return s_contact;
}
