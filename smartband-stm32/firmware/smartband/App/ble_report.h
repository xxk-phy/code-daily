#ifndef __BLE_REPORT_H
#define __BLE_REPORT_H

#include "board.h"

void ble_init(void);
void ble_task(void);      /* 主循环调用，内部 1Hz 上报并处理指令 */

#endif
