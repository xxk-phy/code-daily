#include "board.h"
#include "delay.h"
#include "soft_i2c.h"
#include "oled.h"
#include "mpu6050.h"
#include "max30102.h"
#include "key.h"
#include "buzzer.h"
#include "battery.h"
#include "hc05.h"

#include "clock.h"
#include "pedometer.h"
#include "heart_rate.h"
#include "ui.h"
#include "ble_report.h"

static void led_init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    gpio.GPIO_Pin = LED_PIN;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_PORT, &gpio);

    if (LED_ON_LEVEL) {
        GPIO_SetBits(LED_PORT, LED_PIN);
    } else {
        GPIO_ResetBits(LED_PORT, LED_PIN);
    }
}

static void led_set(uint8_t on)
{
    if ((!!on) == (!!LED_ON_LEVEL)) {
        GPIO_SetBits(LED_PORT, LED_PIN);
    } else {
        GPIO_ResetBits(LED_PORT, LED_PIN);
    }
}

static void iwdg_init(void)
{
    IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
    IWDG_SetPrescaler(IWDG_Prescaler_64);   /* 40kHz / 64 = 625Hz */
    IWDG_SetReload(2500);                   /* 约 4s */
    IWDG_ReloadCounter();
    IWDG_Enable();
}

static void show_boot_logo(void)
{
    oled_clear();
    oled_draw_string(10, 8, "SMART BAND", &Font_11x18, 1);
    oled_draw_string(10, 32, "STM32F103 / SPL", &Font_7x10, 1);
    oled_draw_string(10, 46, "FW " FW_VERSION, &Font_7x10, 1);
    oled_flush();
}

int main(void)
{
    uint32_t next_frame;
    uint32_t led_tick = 0;
    uint8_t led_on = 0;
    uint8_t mpu_err;

    delay_init();
    led_init();

    i2c_init();
    oled_init();
    show_boot_logo();

    key_init();
    buzzer_init();
    battery_init();

    clock_init();
    pedometer_init();

    mpu_err = mpu6050_init();
    if (mpu_err != 0) {
        oled_clear();
        oled_draw_string(14, 20, "MPU6050 ERROR", &Font_7x10, 1);
        oled_draw_string(14, 34, "CHECK WIRING", &Font_7x10, 1);
        oled_flush();
        buzzer_request(3, 120, 120);
    }

    hr_init();
    ui_init();
    ble_init();

    buzzer_request(1, 80, 0);
    iwdg_init();

    next_frame = millis();

    while (1) {
        uint32_t now = millis();

        if ((int32_t)(now - next_frame) >= 0) {
            MPU6050_Data acc;
            uint8_t keys;

            next_frame += 20U;
            if ((int32_t)(now - next_frame) > 200) {
                next_frame = now + 20U;   /* 任务被拖慢时重新对齐 */
            }

            if (mpu_err == 0 && mpu6050_read(&acc) == 0) {
                pedometer_update(&acc);
            }

            hr_task();

            keys = key_scan_20ms();
            if (keys) {
                ui_on_key(keys);
            }

            buzzer_tick();
            buzzer_tick();   /* 20ms 帧内推进两次 10ms 状态机 */

            ui_task();
            ble_task();

            if (now - led_tick >= 500U) {
                led_tick = now;
                led_on = !led_on;
                led_set(led_on);
            }

            IWDG_ReloadCounter();
        }

        __WFI();
    }
}
