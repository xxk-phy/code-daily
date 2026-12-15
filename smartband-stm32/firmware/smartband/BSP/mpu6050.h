#ifndef __MPU6050_H
#define __MPU6050_H

#include "board.h"

typedef struct {
    int16_t ax;
    int16_t ay;
    int16_t az;
    int16_t gx;
    int16_t gy;
    int16_t gz;
} MPU6050_Data;

uint8_t mpu6050_init(void);                 /* 0 = 成功 */
uint8_t mpu6050_read(MPU6050_Data *out);    /* 0 = 成功 */

#endif
