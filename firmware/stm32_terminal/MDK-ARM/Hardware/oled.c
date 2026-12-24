#include "oled.h"
#include "oled_font.h"
#include "delay.h"

extern I2C_HandleTypeDef hi2c1;

// 向 OLED 发送命令
static void OLED_WriteCmd(uint8_t cmd)
{
    uint8_t buf[2] = {0x00, cmd};  // 控制字节 0x00 表示命令
    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR, buf, 2, 0xFF);
}

// 向 OLED 发送数据
static void OLED_WriteData(uint8_t data)
{
    uint8_t buf[2] = {0x40, data};  // 控制字节 0x40 表示数据
    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR, buf, 2, 0xFF);
}

// 设置光标位置
// x: 列坐标 (0~127)  y: 页坐标 (0~7, 因为OLED 128x64分为8页，每页8行)
void OLED_SetCursor(uint8_t x, uint8_t y)
{
    OLED_WriteCmd(0xB0 + y);                // 设置页地址 (0~7)
    OLED_WriteCmd(((x & 0xF0) >> 4) | 0x10); // 设置列地址高4位
    OLED_WriteCmd(x & 0x0F);                 // 设置列地址低4位
}

// 清屏函数
void OLED_Clear(void)
{
    uint8_t i, j;
    for (i = 0; i < 8; i++)  // 8页
    {
        OLED_SetCursor(0, i);
        for (j = 0; j < 128; j++) // 每页128列
        {
            OLED_WriteData(0x00);
        }
    }
}

// OLED 初始化 (SSD1315)
void OLED_Init(void)
{
    Delay_ms(100);
    
    OLED_WriteCmd(0xAE);      // 关闭显示
    
    OLED_WriteCmd(0xD5);      // 设置显示时钟分频
    OLED_WriteCmd(0x80);
    
    OLED_WriteCmd(0xA8);      // 设置多路复用比率
    OLED_WriteCmd(0x3F);      // 64行
    
    OLED_WriteCmd(0xD3);      // 设置显示偏移
    OLED_WriteCmd(0x00);
    
    OLED_WriteCmd(0x40);      // 设置显示起始行
    
    OLED_WriteCmd(0x8D);      // 电荷泵
    OLED_WriteCmd(0x14);      // 开启
    
    OLED_WriteCmd(0x20);      // 内存寻址模式
    OLED_WriteCmd(0x00);      // 水平寻址
    
    OLED_WriteCmd(0xA0);      // 段重映射（A0为正常，A1为反向，常用A1）
    OLED_WriteCmd(0xC8);      // COM扫描方向（C0为正常，C8为反向，常用C8）
    
    OLED_WriteCmd(0xDA);      // COM引脚配置
    OLED_WriteCmd(0x12);
    
    OLED_WriteCmd(0x81);      // 对比度
    OLED_WriteCmd(0xCF);
    
    OLED_WriteCmd(0xD9);      // 预充电周期
    OLED_WriteCmd(0xF1);
    
    OLED_WriteCmd(0xDB);      // VCOMH
    OLED_WriteCmd(0x40);
    
    OLED_WriteCmd(0xA4);      // 全局显示开启
    OLED_WriteCmd(0xA6);      // 正常显示
    
    OLED_Clear();
    
    OLED_WriteCmd(0xAF);      // 开启显示
}

// 将8x8的行式数据（src[8]每字节代表一行，bit7为最左）转换为列式数据（dst[8]每字节代表一列，bit7为最上）
static void ConvertRowToCol(const uint8_t src[8], uint8_t dst[8])
{
    for (uint8_t col = 0; col < 8; col++) {
        uint8_t byte = 0;
        for (uint8_t row = 0; row < 8; row++) {
            // 原第row行第col列的像素：取src[row]的第(7-col)位
            if (src[row] & (1 << (7 - col))) {
                // 放到目标字节的第(7-row)位（bit7对应最上行）
                byte |= (1 << (7 - row));
            }
        }
        dst[col] = byte;
    }
}

// 显示一个字符
// x: 列起始位置 (0~127)  y: 页起始位置 (0~7)  ch: 要显示的字符  size: 字体大小 (支持12/16)
void OLED_ShowChar(uint8_t x, uint8_t y, char ch, uint8_t size)
{
    uint8_t j;
    uint8_t char_index = ch - ' ';

    if (size == 16)  // 8x16 字体
    {
        // 获取字库中的上半部分（前8字节）和下半部分（后8字节）
        const uint8_t* top_src = F8X16[char_index];
        const uint8_t* bottom_src = F8X16[char_index] + 8;
        
        uint8_t top_col[8], bottom_col[8];
        
        // 转换为列式数据
        ConvertRowToCol(top_src, top_col);
        ConvertRowToCol(bottom_src, bottom_col);

        // 交换上下部分：先发送下半部分数据到上半页
        OLED_SetCursor(x, y);                 // 页 y（上半部分显示区域）
        for (j = 0; j < 8; j++) {
            OLED_WriteData(bottom_col[j]);    // 发送下半部分的列式数据
        }
        
        // 再发送上半部分数据到下半页
        OLED_SetCursor(x, y + 1);             // 页 y+1（下半部分显示区域）
        for (j = 0; j < 8; j++) {
            OLED_WriteData(top_col[j]);       // 发送上半部分的列式数据
        }
    }
}

// 显示字符串
void OLED_ShowString(uint8_t x, uint8_t y, char *str, uint8_t size)
{
    while (*str)
    {
        OLED_ShowChar(x, y, *str++, size);
        x += (size == 16) ? 8 : 6;  // 根据字体宽度移动列坐标
        if (x > 120)  // 换行处理 (简单换行，可根据需要调整)
        {
            x = 0;
            y += (size == 16) ? 2 : 1;
        }
    }
}

// 显示数字 (支持无符号32位整数)
// x,y: 起始坐标  num: 要显示的数字  len: 数字位数 (不足补零)  size: 字体大小
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size)
{
    uint8_t i, j;
    char buf[11];  // 最多10位数字 + 结束符
    sprintf(buf, "%0*d", len, num);  // 格式化数字，指定长度，不足补零
    OLED_ShowString(x, y, buf, size);
}
