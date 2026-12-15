#ifndef __BATTERY_H
#define __BATTERY_H

#include "board.h"

void     battery_init(void);
uint16_t battery_mv(void);        /* 电池电压，mV */
uint8_t  battery_percent(void);   /* 0 ~ 100 */

#endif
