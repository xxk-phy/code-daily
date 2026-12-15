#ifndef __BUZZER_H
#define __BUZZER_H

#include "board.h"

void buzzer_init(void);
void buzzer_on(void);
void buzzer_off(void);

/* 非阻塞鸣叫：times 次，on_ms 响、off_ms 停 */
void buzzer_request(uint8_t times, uint16_t on_ms, uint16_t off_ms);
/* 每 10ms 调用 */
void buzzer_tick(void);

#endif
