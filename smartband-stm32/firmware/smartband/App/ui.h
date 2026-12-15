#ifndef __UI_H
#define __UI_H

#include "board.h"

void ui_init(void);
void ui_request_page(uint8_t page);
void ui_on_key(uint8_t key_events);
void ui_task(void);       /* 每 200ms 调用 */
void ui_set_screen_on(uint8_t on);

#endif
