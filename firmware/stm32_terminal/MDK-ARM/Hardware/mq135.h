// mq135.h
#ifndef __MQ135_H
#define __MQ135_H

#include <stdint.h>

void MQ135_Init(void);                // 预热并校准 R0（需在洁净空气中调用）
void MQ135_Calibrate(void);           // 手动校准 R0（更新洁净空气基准）
float MQ135_GetRatio(void);           // 返回 Rs/R0 比值
uint8_t MQ135_GetAirQuality(void);    // 返回 0~100 空气质量指数

#endif
