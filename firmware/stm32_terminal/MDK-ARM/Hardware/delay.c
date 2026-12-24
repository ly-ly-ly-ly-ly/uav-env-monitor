#include "delay.h"

void Delay_Init(void)
{
    // TIM2已经在CubeMX中初始化好，这里只需启动
    HAL_TIM_Base_Start(&htim2);
}

void Delay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    while(__HAL_TIM_GET_COUNTER(&htim2) < us);
}

void Delay_ms(uint16_t ms)
{
    for(uint16_t i = 0; i < ms; i++)
    {
        Delay_us(1000);
    }
}
