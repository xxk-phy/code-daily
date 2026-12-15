#include "delay.h"

/* 直接访问 DWT 寄存器，避免依赖不同版本 core_cm3.h 的定义 */
#define REG_DEMCR       (*(volatile uint32_t *)0xE000EDFCUL)
#define REG_DWT_CTRL    (*(volatile uint32_t *)0xE0001000UL)
#define REG_DWT_CYCCNT  (*(volatile uint32_t *)0xE0001004UL)

static volatile uint32_t s_ticks = 0;
static uint8_t s_dwt_ok = 0;

void tick_inc(void)
{
    s_ticks++;
}

uint32_t millis(void)
{
    return s_ticks;
}

void delay_init(void)
{
    SysTick_Config(SystemCoreClock / 1000U);

    REG_DEMCR |= (1UL << 24);          /* TRCENA */
    REG_DWT_CYCCNT = 0;
    REG_DWT_CTRL |= 1UL;               /* CYCCNTENA */
    s_dwt_ok = (REG_DWT_CTRL & 1UL) ? 1 : 0;
}

void delay_us(uint32_t us)
{
    if (s_dwt_ok) {
        uint32_t start = REG_DWT_CYCCNT;
        uint32_t cycles = us * (SystemCoreClock / 1000000U);
        while ((REG_DWT_CYCCNT - start) < cycles) {
        }
    } else {
        volatile uint32_t n = us * 18U;
        while (n--) {
        }
    }
}

void delay_ms(uint32_t ms)
{
    uint32_t start = s_ticks;
    while ((s_ticks - start) < ms) {
    }
}
