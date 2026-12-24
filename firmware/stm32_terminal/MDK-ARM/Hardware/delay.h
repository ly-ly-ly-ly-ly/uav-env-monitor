#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f1xx_hal.h"

extern TIM_HandleTypeDef htim2;

void Delay_Init(void);
void Delay_us(uint16_t us);
void Delay_ms(uint16_t ms);

#endif
