#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f1xx_hal.h"

// 定义DHT11连接的GPIO端口和引脚
#define DHT11_GPIO_PORT      GPIOA
#define DHT11_GPIO_PIN       GPIO_PIN_3

// 宏定义 - 操作IO口方向
#define DHT11_OUT() do{ \
    GPIO_InitTypeDef GPIO_InitStruct = {0}; \
    GPIO_InitStruct.Pin = DHT11_GPIO_PIN; \
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP; \
    GPIO_InitStruct.Pull = GPIO_PULLUP; \
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH; \
    HAL_GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStruct); \
}while(0)

#define DHT11_IN() do{ \
    GPIO_InitTypeDef GPIO_InitStruct = {0}; \
    GPIO_InitStruct.Pin = DHT11_GPIO_PIN; \
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT; \
    GPIO_InitStruct.Pull = GPIO_PULLUP; \
    HAL_GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStruct); \
}while(0)

// 宏定义 - 读写IO
#define DHT11_HIGH()    HAL_GPIO_WritePin(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_SET)
#define DHT11_LOW()     HAL_GPIO_WritePin(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_RESET)
#define DHT11_READ()    HAL_GPIO_ReadPin(DHT11_GPIO_PORT, DHT11_GPIO_PIN)

// 函数声明
uint8_t DHT11_Init(void);
uint8_t DHT11_Read_Data(uint8_t *temp, uint8_t *humi);

#endif
