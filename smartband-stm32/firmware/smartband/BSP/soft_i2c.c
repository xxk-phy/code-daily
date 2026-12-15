#include "soft_i2c.h"
#include "delay.h"

#define SCL_H()   GPIO_SetBits(I2C_PORT, I2C_SCL_PIN)
#define SCL_L()   GPIO_ResetBits(I2C_PORT, I2C_SCL_PIN)
#define SDA_H()   GPIO_SetBits(I2C_PORT, I2C_SDA_PIN)
#define SDA_L()   GPIO_ResetBits(I2C_PORT, I2C_SDA_PIN)
#define SDA_IN()  GPIO_ReadInputDataBit(I2C_PORT, I2C_SDA_PIN)

#define I2C_DELAY() delay_us(2)

void i2c_init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    gpio.GPIO_Pin = I2C_SCL_PIN | I2C_SDA_PIN;
    gpio.GPIO_Mode = GPIO_Mode_Out_OD;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(I2C_PORT, &gpio);

    SDA_H();
    SCL_H();
    delay_ms(2);
}

void i2c_start(void)
{
    SDA_H();
    SCL_H();
    I2C_DELAY();
    SDA_L();
    I2C_DELAY();
    SCL_L();
    I2C_DELAY();
}

void i2c_stop(void)
{
    SDA_L();
    I2C_DELAY();
    SCL_H();
    I2C_DELAY();
    SDA_H();
    I2C_DELAY();
}

uint8_t i2c_write_byte(uint8_t byte)
{
    uint8_t i;
    uint8_t nack;

    for (i = 0; i < 8; i++) {
        if (byte & 0x80) {
            SDA_H();
        } else {
            SDA_L();
        }
        byte <<= 1;
        I2C_DELAY();
        SCL_H();
        I2C_DELAY();
        SCL_L();
        I2C_DELAY();
    }

    SDA_H();
    I2C_DELAY();
    SCL_H();
    I2C_DELAY();
    nack = SDA_IN();      /* 0 = ACK */
    SCL_L();
    I2C_DELAY();

    return nack;
}

uint8_t i2c_read_byte(uint8_t ack)
{
    uint8_t i;
    uint8_t byte = 0;

    SDA_H();
    for (i = 0; i < 8; i++) {
        byte <<= 1;
        SCL_H();
        I2C_DELAY();
        if (SDA_IN()) {
            byte |= 0x01;
        }
        SCL_L();
        I2C_DELAY();
    }

    if (ack) {
        SDA_L();
    } else {
        SDA_H();
    }
    I2C_DELAY();
    SCL_H();
    I2C_DELAY();
    SCL_L();
    I2C_DELAY();
    SDA_H();

    return byte;
}

uint8_t i2c_probe(uint8_t dev)
{
    uint8_t nack;

    i2c_start();
    nack = i2c_write_byte(dev);
    i2c_stop();

    return (nack == 0) ? 0 : 1;
}

uint8_t i2c_write_reg(uint8_t dev, uint8_t reg, uint8_t val)
{
    i2c_start();
    if (i2c_write_byte(dev) != 0) {
        i2c_stop();
        return 1;
    }
    i2c_write_byte(reg);
    i2c_write_byte(val);
    i2c_stop();

    return 0;
}

uint8_t i2c_write_bytes(uint8_t dev, uint8_t reg, const uint8_t *buf, uint16_t len)
{
    uint16_t i;

    i2c_start();
    if (i2c_write_byte(dev) != 0) {
        i2c_stop();
        return 1;
    }
    i2c_write_byte(reg);
    for (i = 0; i < len; i++) {
        i2c_write_byte(buf[i]);
    }
    i2c_stop();

    return 0;
}

uint8_t i2c_read_regs(uint8_t dev, uint8_t reg, uint8_t *buf, uint16_t len)
{
    uint16_t i;

    i2c_start();
    if (i2c_write_byte(dev) != 0) {
        i2c_stop();
        return 1;
    }
    i2c_write_byte(reg);

    i2c_start();
    if (i2c_write_byte(dev | 0x01) != 0) {
        i2c_stop();
        return 1;
    }
    for (i = 0; i < len; i++) {
        buf[i] = i2c_read_byte((i + 1) < len);
    }
    i2c_stop();

    return 0;
}
