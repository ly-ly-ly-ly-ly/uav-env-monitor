/* mq135.c */
#include "mq135.h"
#include "adc.h"
#include "delay.h"
#include <math.h>

extern ADC_HandleTypeDef hadc1;

// ========== 用户配置 ==========
#define VOLTAGE_DIVIDER_RATIO 2.0f
#define VC 5.0f
#define RL 10.0f
#define ADC_CHANNEL_MQ135 ADC_CHANNEL_2
#define FILTER_WINDOW 20
// ==============================

static float MQ135_R0 = 0.0f;
static float filter_buffer[FILTER_WINDOW];
static uint8_t filter_index = 0;
static uint8_t filter_initialized = 0;

static float MQ135_GetRawVoltage(void)
{
    uint32_t sum = 0;
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = ADC_CHANNEL_MQ135;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_55CYCLES_5;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
   
    for (int i = 0; i < 10; i++) {
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, 10);
        sum += HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);
        HAL_Delay(1);
    }
    float avg_adc = sum / 10.0f;
    return avg_adc * 3.3f / 4095.0f;
}

static float MQ135_GetFilteredVoltage(void)
{
    float raw = MQ135_GetRawVoltage();
   
    if (!filter_initialized) {
        for (int i = 0; i < FILTER_WINDOW; i++) {
            filter_buffer[i] = raw;
        }
        filter_initialized = 1;
    }
   
    filter_buffer[filter_index++] = raw;
    if (filter_index >= FILTER_WINDOW) filter_index = 0;
   
    float sum = 0;
    for (int i = 0; i < FILTER_WINDOW; i++) {
        sum += filter_buffer[i];
    }
    return sum / FILTER_WINDOW;
}

// 【关键修复1】Rs 计算公式反转（匹配你模块的实际接线）
static float MQ135_GetRs(void)
{
    float v_adc = MQ135_GetFilteredVoltage();
    float v_rl = v_adc * VOLTAGE_DIVIDER_RATIO;
    if (v_rl <= 0.001f) v_rl = 0.001f;
    
    // 原公式错误 → 现在改成正确的（模块是 RL 在上，传感器在下）
    float rs = RL *  (VC - v_rl) / v_rl ;
    return rs;
}

void MQ135_Calibrate(void)
{
    MQ135_R0 = MQ135_GetRs();   // 在洁净空气中校准
}

void MQ135_Init(void)
{
    filter_initialized = 0;
}

float MQ135_GetRatio(void)
{
    if (MQ135_R0 == 0) return 0;
    float rs = MQ135_GetRs();
    return rs / MQ135_R0;
}

// 【关键修复2】空气质量指数（越高越差）
uint8_t MQ135_GetAirQuality(void)
{
    if (MQ135_R0 == 0) return 0;
    float ratio = MQ135_GetRatio();
    
    // 洁净空气 Rs/R0 ≈ 1.0，污染时 ratio < 1
    const float CLEAN_RATIO = 1.0f;
    float quality = (1.0f - ratio / CLEAN_RATIO) * 100.0f;
    
    if (quality < 0) quality = 0;
    if (quality > 100) quality = 100;
    return (uint8_t)quality;
}
