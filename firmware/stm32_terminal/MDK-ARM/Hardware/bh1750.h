#ifndef __BH1750_H
#define __BH1750_H

#include "stm32f1xx_hal.h"

// BH1750 I2C地址 (8位写地址)
#define BH1750_ADDR_WRITE    0x46    // 0x23左移一位

// 指令定义
#define BH1750_POWER_ON      0x01
#define BH1750_POWER_DOWN    0x00
#define BH1750_CONT_HIGH_RES 0x10    // 连续高分辨率模式(1lx精度) 120ms测量时间

uint8_t BH1750_Init(void);
uint16_t BH1750_Read_Lux(void);

#endif
