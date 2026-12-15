#ifndef __PEDOMETER_H
#define __PEDOMETER_H

#include "board.h"
#include "mpu6050.h"

void     pedometer_init(void);
void     pedometer_update(const MPU6050_Data *d);
uint32_t pedometer_steps(void);
uint32_t pedometer_distance_m(void);
uint16_t pedometer_calories(void);
void     pedometer_reset(void);

#endif
