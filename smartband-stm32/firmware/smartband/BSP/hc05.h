#ifndef __HC05_H
#define __HC05_H

#include "board.h"

void     hc05_init(void);
void     hc05_send(const char *s);
void     hc05_send_buf(const uint8_t *buf, uint16_t len);
uint8_t  hc05_read_line(char *buf, uint16_t max_len);  /* 1 = 取到一行 */
void     hc05_irq_handler(void);

#endif
