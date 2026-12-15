#ifndef __BOARD_H
#define __BOARD_H

#include "stm32f10x.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

/*
 * 硬件接线（野火 F103 指南者 / STM32F103VET6）
 * 如实际接线不同，只改本文件即可。
 *
 * OLED SSD1306   SCL -> PB6   SDA -> PB7   （软件 I2C，需 4.7k 上拉）
 * MPU6050        SCL -> PB6   SDA -> PB7   AD0 -> GND（地址 0x68）
 * MAX30102       SCL -> PB6   SDA -> PB7   （地址 0x57）
 * 按键 KEY1      PA0  按下为低
 * 按键 KEY2      PC13 按下为低
 * 蜂鸣器         PB5  低电平鸣叫
 * 运行指示灯     PB0  低电平点亮
 * 蓝牙 HC-05     USART1：PA9(TX) -> 模块 RX，PA10(RX) <- 模块 TX，9600 8N1
 * 电池检测       PA1  ADC1_IN1，1/2 分压
 */

/* ---------------- 软件 I2C ---------------- */
#define I2C_PORT            GPIOB
#define I2C_SCL_PIN         GPIO_Pin_6
#define I2C_SDA_PIN         GPIO_Pin_7

#define OLED_I2C_ADDR       0x78
#define MPU6050_I2C_ADDR    0xD0
#define MAX30102_I2C_ADDR   0xAE

/* ---------------- 按键 ---------------- */
#define KEY1_PORT           GPIOA
#define KEY1_PIN            GPIO_Pin_0
#define KEY2_PORT           GPIOC
#define KEY2_PIN            GPIO_Pin_13

/* ---------------- 蜂鸣器 / LED ---------------- */
#define BUZZER_PORT         GPIOB
#define BUZZER_PIN          GPIO_Pin_5
#define BUZZER_ON_LEVEL     0

#define LED_PORT            GPIOB
#define LED_PIN             GPIO_Pin_0
#define LED_ON_LEVEL        0

/* ---------------- 蓝牙串口 ---------------- */
#define BLE_USART           USART1
#define BLE_USART_IRQn      USART1_IRQn
#define BLE_BAUDRATE        9600

/* ---------------- 电池 ---------------- */
#define BATT_ADC            ADC1
#define BATT_ADC_CHANNEL    ADC_Channel_1
#define BATT_DIVIDER        2.0f

/* 版本 */
#define FW_VERSION          "1.0.0"

#endif
