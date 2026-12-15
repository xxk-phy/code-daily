#include "mpu6050.h"
#include "soft_i2c.h"
#include "delay.h"

#define MPU6050_REG_SMPLRT_DIV   0x19
#define MPU6050_REG_CONFIG       0x1A
#define MPU6050_REG_GYRO_CONFIG  0x1B
#define MPU6050_REG_ACCEL_CONFIG 0x1C
#define MPU6050_REG_ACCEL_XOUT_H 0x3B
#define MPU6050_REG_PWR_MGMT_1   0x6B
#define MPU6050_REG_WHO_AM_I     0x75

uint8_t mpu6050_init(void)
{
    uint8_t who = 0;

    delay_ms(50);

    if (i2c_read_regs(MPU6050_I2C_ADDR, MPU6050_REG_WHO_AM_I, &who, 1) != 0) {
        return 1;
    }
    if (who != 0x68) {
        return 2;
    }

    i2c_write_reg(MPU6050_I2C_ADDR, MPU6050_REG_PWR_MGMT_1, 0x80); /* 复位 */
    delay_ms(100);
    i2c_write_reg(MPU6050_I2C_ADDR, MPU6050_REG_PWR_MGMT_1, 0x01); /* 选择 PLL */
    delay_ms(10);
    i2c_write_reg(MPU6050_I2C_ADDR, MPU6050_REG_SMPLRT_DIV, 0x09);  /* 100Hz 采样 */
    i2c_write_reg(MPU6050_I2C_ADDR, MPU6050_REG_CONFIG, 0x03);      /* DLPF 44Hz */
    i2c_write_reg(MPU6050_I2C_ADDR, MPU6050_REG_GYRO_CONFIG, 0x18); /* ±2000dps */
    i2c_write_reg(MPU6050_I2C_ADDR, MPU6050_REG_ACCEL_CONFIG, 0x00);/* ±2g */

    return 0;
}

uint8_t mpu6050_read(MPU6050_Data *out)
{
    uint8_t buf[14];

    if (i2c_read_regs(MPU6050_I2C_ADDR, MPU6050_REG_ACCEL_XOUT_H, buf, 14) != 0) {
        return 1;
    }

    out->ax = (int16_t)((buf[0] << 8) | buf[1]);
    out->ay = (int16_t)((buf[2] << 8) | buf[3]);
    out->az = (int16_t)((buf[4] << 8) | buf[5]);
    out->gx = (int16_t)((buf[8] << 8) | buf[9]);
    out->gy = (int16_t)((buf[10] << 8) | buf[11]);
    out->gz = (int16_t)((buf[12] << 8) | buf[13]);

    return 0;
}
