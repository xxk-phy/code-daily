#ifndef __KEY_H
#define __KEY_H

#include "board.h"

#define KEY_EVT_KEY1_SHORT  0x01
#define KEY_EVT_KEY1_LONG   0x02
#define KEY_EVT_KEY2_SHORT  0x04
#define KEY_EVT_KEY2_LONG   0x08

void    key_init(void);
uint8_t key_scan_20ms(void);   /* 每 20ms 调用一次，返回事件位 */

#endif
