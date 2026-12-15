#ifndef __CLOCK_H
#define __CLOCK_H

#include "board.h"

typedef struct {
    uint16_t year;
    uint8_t  month;
    uint8_t  day;
    uint8_t  hour;
    uint8_t  minute;
    uint8_t  second;
    uint8_t  weekday;   /* 0 = 周日 */
} DateTime;

void     clock_init(void);
uint32_t clock_epoch(void);
void     clock_set_epoch(uint32_t epoch);
void     clock_get(DateTime *dt);

#endif
