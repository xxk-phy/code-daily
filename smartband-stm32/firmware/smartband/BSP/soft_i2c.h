#ifndef __SOFT_I2C_H
#define __SOFT_I2C_H

#include "board.h"

void    i2c_init(void);
void    i2c_start(void);
void    i2c_stop(void);
uint8_t i2c_write_byte(uint8_t byte);          /* 返回 0 = ACK */
uint8_t i2c_read_byte(uint8_t ack);            /* ack=1 继续读 */

uint8_t i2c_write_reg(uint8_t dev, uint8_t reg, uint8_t val);
uint8_t i2c_read_regs(uint8_t dev, uint8_t reg, uint8_t *buf, uint16_t len);
uint8_t i2c_write_bytes(uint8_t dev, uint8_t reg, const uint8_t *buf, uint16_t len);
uint8_t i2c_probe(uint8_t dev);

#endif
