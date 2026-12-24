#ifndef __OLED_H
#define __OLED_H

#include "stm32f1xx_hal.h"
#include <string.h>
#include <stdio.h>

// OLED I2C地址 (SSD1315通常为0x3C左移一位 = 0x78)
#define OLED_ADDR       0x78

// 屏幕尺寸
#define OLED_WIDTH      128
#define OLED_HEIGHT     64

// 函数声明
void OLED_Init(void);
void OLED_Clear(void);
void OLED_WriteData(uint8_t data); 
void OLED_SetCursor(uint8_t x, uint8_t y);
void OLED_SetCursor(uint8_t x, uint8_t y);
void OLED_ShowChar(uint8_t x, uint8_t y, char ch, uint8_t size);
void OLED_ShowString(uint8_t x, uint8_t y, char *str, uint8_t size);
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size);

#endif
