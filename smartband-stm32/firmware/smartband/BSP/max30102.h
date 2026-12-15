#ifndef __MAX30102_H
#define __MAX30102_H

#include "board.h"

uint8_t max30102_init(void);   /* 0 = 成功 */
uint8_t max30102_read_fifo(uint32_t *red, uint32_t *ir, uint8_t max_samples);

#endif
