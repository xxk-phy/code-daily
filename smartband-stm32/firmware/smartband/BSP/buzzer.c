#include "buzzer.h"

static uint8_t  s_times = 0;
static uint16_t s_on_ms = 0;
static uint16_t s_off_ms = 0;
static uint16_t s_timer = 0;
static uint8_t  s_active = 0;
static uint8_t  s_phase_on = 0;

void buzzer_init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    gpio.GPIO_Pin = BUZZER_PIN;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BUZZER_PORT, &gpio);

    buzzer_off();
}

void buzzer_on(void)
{
    if (BUZZER_ON_LEVEL) {
        GPIO_SetBits(BUZZER_PORT, BUZZER_PIN);
    } else {
        GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN);
    }
}

void buzzer_off(void)
{
    if (BUZZER_ON_LEVEL) {
        GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN);
    } else {
        GPIO_SetBits(BUZZER_PORT, BUZZER_PIN);
    }
}

void buzzer_request(uint8_t times, uint16_t on_ms, uint16_t off_ms)
{
    if (times == 0) {
        return;
    }
    s_times = times;
    s_on_ms = on_ms ? on_ms : 1;
    s_off_ms = off_ms;
    s_timer = 0;
    s_active = 1;
    s_phase_on = 1;
    buzzer_on();
}

void buzzer_tick(void)
{
    if (!s_active) {
        return;
    }

    s_timer += 10;
    if (s_phase_on) {
        if (s_timer >= s_on_ms) {
            buzzer_off();
            s_phase_on = 0;
            s_timer = 0;
            if (s_times > 0) {
                s_times--;
            }
            if (s_times == 0) {
                s_active = 0;
            }
        }
    } else {
        if (s_timer >= s_off_ms) {
            s_timer = 0;
            if (s_times > 0) {
                s_phase_on = 1;
                buzzer_on();
            }
        }
    }
}
