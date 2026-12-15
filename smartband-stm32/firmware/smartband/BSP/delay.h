#ifndef __DELAY_H
#define __DELAY_H

#include "board.h"

void     delay_init(void);
void     delay_us(uint32_t us);
void     delay_ms(uint32_t ms);
uint32_t millis(void);

/* SysTick 中断里调用，1ms 自增 */
void     tick_inc(void);

#endif
