#include "bh1750.h"
#include "delay.h"

extern I2C_HandleTypeDef hi2c1;

// 向BH1750发送单字节指令
static void BH1750_Send_Byte(uint8_t data)
{
    HAL_I2C_Master_Transmit(&hi2c1, BH1750_ADDR_WRITE, &data, 1, 0xFF);
}

// 初始化BH1750
uint8_t BH1750_Init(void)
{
    // 上电
    BH1750_Send_Byte(BH1750_POWER_ON);
    Delay_ms(10);
    return 0;
}

// 读取光照强度 (单位: lux)
uint16_t BH1750_Read_Lux(void)
{
    uint8_t buf[2];
    uint16_t lux;
    
    // 设置为连续高分辨率模式
    BH1750_Send_Byte(BH1750_CONT_HIGH_RES);
    Delay_ms(180);  // 等待测量完成 (典型120ms，留余量)
    
    // 读取测量结果 (2字节)
    HAL_I2C_Master_Receive(&hi2c1, BH1750_ADDR_WRITE | 0x01, buf, 2, 0xFF);
    
    // 合成数据
    lux = (buf[0] << 8) | buf[1];
    lux = lux / 1.2;  // 根据手册，需要除以1.2得到实际lux值
    
    return lux;
}
