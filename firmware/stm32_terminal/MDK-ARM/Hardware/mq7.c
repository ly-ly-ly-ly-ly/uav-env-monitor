/* mq7.c */
#include "mq7.h"
#include "adc.h"
#include "delay.h"
#include <math.h>

extern ADC_HandleTypeDef hadc1;

// ========== 用户配置 ==========
#define VOLTAGE_DIVIDER_RATIO 2.0f
#define VC 5.0f
#define RL 10.0f
// =================================

static float MQ7_R0 = 0.0f;

// 读取 PA1 (ADC1_IN1) 电压
static float MQ7_GetVoltage(void)
{
    uint32_t sum = 0;
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = ADC_CHANNEL_1;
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

// Rs 计算公式反转
static float MQ7_GetRs(void)
{
    float v_adc = MQ7_GetVoltage();
    float v_rl = v_adc * VOLTAGE_DIVIDER_RATIO;
    if (v_rl <= 0.001f) v_rl = 0.001f;
    
    // 原公式错误 → 现在改成正确的
    float rs = RL * (VC - v_rl) / v_rl ;
    return rs;
}

// 初始化：预热并校准 R0
void MQ7_Init(void)
{
    // 建议至少预热 60 秒以上（模块已固定加热 5V）
    MQ7_R0 = MQ7_GetRs();   // 在洁净空气中校准
}

// CO ppm 计算公式修正（基于 datasheet 曲线）
uint16_t MQ7_GetCO(void)
{
    if (MQ7_R0 == 0) return 0;
    float rs = MQ7_GetRs();
    float ratio = rs / MQ7_R0;
    
    // 修正后的公式（洁净空气 ≈ 8~15 ppm，浓度升高时数值明显上升）
    // 可根据实际 200ppm CO 气体微调常数
    float ppm = powf(10.0f, 1.2f - 0.65f * log10f(ratio));
    
    if (ppm < 0) ppm = 0;
    if (ppm > 1000) ppm = 1000;
    return (uint16_t)ppm;
}
