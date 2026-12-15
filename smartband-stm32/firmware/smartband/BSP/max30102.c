#include "max30102.h"
#include "soft_i2c.h"
#include "delay.h"

#define REG_INTR_STATUS_1  0x00
#define REG_INTR_STATUS_2  0x01
#define REG_INTR_ENABLE_1  0x02
#define REG_INTR_ENABLE_2  0x03
#define REG_FIFO_WR_PTR    0x04
#define REG_OVF_COUNTER    0x05
#define REG_FIFO_RD_PTR    0x06
#define REG_FIFO_DATA      0x07
#define REG_FIFO_CONFIG    0x08
#define REG_MODE_CONFIG    0x09
#define REG_SPO2_CONFIG    0x0A
#define REG_LED1_PA        0x0C
#define REG_LED2_PA        0x0D
#define REG_PILOT_PA       0x10
#define REG_PART_ID        0xFF

uint8_t max30102_init(void)
{
    uint8_t id = 0;
    uint8_t tmp;

    delay_ms(50);

    if (i2c_read_regs(MAX30102_I2C_ADDR, REG_PART_ID, &id, 1) != 0) {
        return 1;
    }
    if (id != 0x15) {
        return 2;
    }

    i2c_write_reg(MAX30102_I2C_ADDR, REG_MODE_CONFIG, 0x40); /* 复位 */
    delay_ms(50);

    /* FIFO: 4 采样平均, 不翻转, 满 15 触发 */
    i2c_write_reg(MAX30102_I2C_ADDR, REG_FIFO_CONFIG, 0x4F);
    /* 中断全部关闭 */
    i2c_write_reg(MAX30102_I2C_ADDR, REG_INTR_ENABLE_1, 0x00);
    i2c_write_reg(MAX30102_I2C_ADDR, REG_INTR_ENABLE_2, 0x00);
    /* SpO2 模式：RED + IR */
    i2c_write_reg(MAX30102_I2C_ADDR, REG_MODE_CONFIG, 0x03);
    /* 4096nA 量程, 100Hz, 411us 脉宽 (18bit) */
    i2c_write_reg(MAX30102_I2C_ADDR, REG_SPO2_CONFIG, 0x27);
    /* LED 电流约 7mA */
    i2c_write_reg(MAX30102_I2C_ADDR, REG_LED1_PA, 0x24);
    i2c_write_reg(MAX30102_I2C_ADDR, REG_LED2_PA, 0x24);

    /* 清空 FIFO 指针 */
    i2c_write_reg(MAX30102_I2C_ADDR, REG_FIFO_WR_PTR, 0x00);
    i2c_write_reg(MAX30102_I2C_ADDR, REG_OVF_COUNTER, 0x00);
    i2c_write_reg(MAX30102_I2C_ADDR, REG_FIFO_RD_PTR, 0x00);

    /* 读一次状态寄存器清除上电中断标志 */
    i2c_read_regs(MAX30102_I2C_ADDR, REG_INTR_STATUS_1, &tmp, 1);
    i2c_read_regs(MAX30102_I2C_ADDR, REG_INTR_STATUS_2, &tmp, 1);

    return 0;
}

uint8_t max30102_read_fifo(uint32_t *red, uint32_t *ir, uint8_t max_samples)
{
    uint8_t ptr[3] = {0};
    uint8_t wr, rd;
    uint8_t count;
    uint8_t buf[32 * 6];
    uint8_t i;

    /* 一次读出写指针、溢出计数、读指针 */
    if (i2c_read_regs(MAX30102_I2C_ADDR, REG_FIFO_WR_PTR, ptr, 3) != 0) {
        return 0;
    }
    wr = ptr[0] & 0x1F;
    rd = ptr[2] & 0x1F;

    count = (uint8_t)((wr + 32 - rd) % 32);
    if (count == 0) {
        return 0;
    }
    if (count > max_samples) {
        count = max_samples;
    }

    if (i2c_read_regs(MAX30102_I2C_ADDR, REG_FIFO_DATA, buf, (uint16_t)count * 6) != 0) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        red[i] = ((uint32_t)buf[i * 6 + 0] << 16) |
                 ((uint32_t)buf[i * 6 + 1] << 8) |
                 (uint32_t)buf[i * 6 + 2];
        ir[i] = ((uint32_t)buf[i * 6 + 3] << 16) |
                ((uint32_t)buf[i * 6 + 4] << 8) |
                (uint32_t)buf[i * 6 + 5];
        red[i] &= 0x3FFFF;
        ir[i] &= 0x3FFFF;
    }

    return count;
}
