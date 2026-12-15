#include "key.h"

typedef struct {
    uint8_t stable;     /* 1 = 按下 */
    uint8_t count;
    uint8_t long_sent;
    uint16_t press_ticks;
} KeyState;

static KeyState s_k1;
static KeyState s_k2;

static void key_gpio_init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE);

    gpio.GPIO_Pin = KEY1_PIN;
    gpio.GPIO_Mode = GPIO_Mode_IPU;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(KEY1_PORT, &gpio);

    gpio.GPIO_Pin = KEY2_PIN;
    GPIO_Init(KEY2_PORT, &gpio);
}

void key_init(void)
{
    key_gpio_init();
    memset(&s_k1, 0, sizeof(s_k1));
    memset(&s_k2, 0, sizeof(s_k2));
}

static uint8_t key_pressed(GPIO_TypeDef *port, uint16_t pin)
{
    return GPIO_ReadInputDataBit(port, pin) == Bit_RESET ? 1 : 0;
}

/* 返回：bit0 短按, bit1 长按 */
static uint8_t key_process(KeyState *ks, uint8_t raw)
{
    uint8_t evt = 0;

    if (raw != ks->stable) {
        ks->count++;
        if (ks->count >= 3) {          /* 60ms 消抖 */
            ks->stable = raw;
            ks->count = 0;
            if (ks->stable) {
                ks->press_ticks = 0;
                ks->long_sent = 0;
            } else if (!ks->long_sent) {
                evt |= 0x01;           /* 短按 */
            }
        }
    } else {
        ks->count = 0;
    }

    if (ks->stable) {
        if (ks->press_ticks < 0xFFFF) {
            ks->press_ticks++;
        }
        if (!ks->long_sent && ks->press_ticks >= 75) {  /* 1.5s 长按 */
            ks->long_sent = 1;
            evt |= 0x02;
        }
    }

    return evt;
}

uint8_t key_scan_20ms(void)
{
    uint8_t evt = 0;
    uint8_t e;

    e = key_process(&s_k1, key_pressed(KEY1_PORT, KEY1_PIN));
    if (e & 0x01) evt |= KEY_EVT_KEY1_SHORT;
    if (e & 0x02) evt |= KEY_EVT_KEY1_LONG;

    e = key_process(&s_k2, key_pressed(KEY2_PORT, KEY2_PIN));
    if (e & 0x01) evt |= KEY_EVT_KEY2_SHORT;
    if (e & 0x02) evt |= KEY_EVT_KEY2_LONG;

    return evt;
}
