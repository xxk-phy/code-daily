#include "hc05.h"

#define RX_BUF_SIZE 256

static volatile uint8_t  s_rx[RX_BUF_SIZE];
static volatile uint16_t s_head = 0;
static volatile uint16_t s_tail = 0;

void hc05_init(void)
{
    GPIO_InitTypeDef gpio;
    USART_InitTypeDef usart;
    NVIC_InitTypeDef nvic;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);

    /* PA9  TX 复用推挽 */
    gpio.GPIO_Pin = GPIO_Pin_9;
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio);

    /* PA10 RX 浮空输入 */
    gpio.GPIO_Pin = GPIO_Pin_10;
    gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &gpio);

    usart.USART_BaudRate = BLE_BAUDRATE;
    usart.USART_WordLength = USART_WordLength_8b;
    usart.USART_StopBits = USART_StopBits_1;
    usart.USART_Parity = USART_Parity_No;
    usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    usart.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(BLE_USART, &usart);

    USART_ITConfig(BLE_USART, USART_IT_RXNE, ENABLE);

    nvic.NVIC_IRQChannel = BLE_USART_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 1;
    nvic.NVIC_IRQChannelSubPriority = 1;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    USART_Cmd(BLE_USART, ENABLE);
}

void hc05_irq_handler(void)
{
    uint16_t next;

    if (USART_GetITStatus(BLE_USART, USART_IT_RXNE) != RESET) {
        uint8_t data = (uint8_t)USART_ReceiveData(BLE_USART);
        next = (uint16_t)((s_head + 1) % RX_BUF_SIZE);
        if (next != s_tail) {
            s_rx[s_head] = data;
            s_head = next;
        }
        USART_ClearITPendingBit(BLE_USART, USART_IT_RXNE);
    }
}

void hc05_send_buf(const uint8_t *buf, uint16_t len)
{
    uint16_t i;

    for (i = 0; i < len; i++) {
        while (USART_GetFlagStatus(BLE_USART, USART_FLAG_TXE) == RESET) {
        }
        USART_SendData(BLE_USART, buf[i]);
    }
}

void hc05_send(const char *s)
{
    hc05_send_buf((const uint8_t *)s, (uint16_t)strlen(s));
}

uint8_t hc05_read_line(char *buf, uint16_t max_len)
{
    uint16_t n = 0;
    uint8_t got = 0;
    uint8_t ch;

    while (s_tail != s_head) {
        ch = s_rx[s_tail];
        s_tail = (uint16_t)((s_tail + 1) % RX_BUF_SIZE);

        if (ch == '\n' || ch == '\r') {
            if (n > 0) {
                got = 1;
                break;
            }
            continue;
        }
        if (n < (max_len - 1)) {
            buf[n++] = (char)ch;
        }
    }
    buf[n] = '\0';

    return got;
}
