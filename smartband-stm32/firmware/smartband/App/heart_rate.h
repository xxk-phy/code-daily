#ifndef __HEART_RATE_H
#define __HEART_RATE_H

#include "board.h"

void    hr_init(void);
void    hr_task(void);        /* 每 20ms 调用 */
uint8_t hr_bpm(void);         /* 0 表示无效 */
uint8_t hr_spo2(void);        /* 0 表示无效 */
uint8_t hr_contact(void);     /* 1 = 检测到手指 */

#endif
