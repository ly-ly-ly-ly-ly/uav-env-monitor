#include "dht11.h"
#include "delay.h"

// 复位DHT11
static void DHT11_Rst(void)
{
    DHT11_OUT();                    // 设为输出
    DHT11_LOW();                    // 拉低总线
    Delay_ms(20);                    // 拉低至少18ms
    DHT11_HIGH();                    // 拉高总线
    Delay_us(30);                    // 主机拉高20-40us
}

// 等待DHT11响应
// 返回0:成功 1:失败
static uint8_t DHT11_Check(void)
{
    uint8_t retry = 0;
    DHT11_IN();                      // 设为输入
    
    // 等待DHT11拉低总线（响应信号）
    while(DHT11_READ() && retry < 100)
    {
        retry++;
        Delay_us(1);
    }
    if(retry >= 100) return 1;
    
    retry = 0;
    // 等待DHT11拉高总线（准备发送数据）
    while(!DHT11_READ() && retry < 100)
    {
        retry++;
        Delay_us(1);
    }
    if(retry >= 100) return 1;
    
    return 0;
}

// 读取一位数据
static uint8_t DHT11_Read_Bit(void)
{
    uint8_t retry = 0;
    
    // 等待DHT11拉低总线（开始信号）
    while(DHT11_READ() && retry < 100)
    {
        retry++;
        Delay_us(1);
    }
    
    retry = 0;
    // 等待DHT11拉高总线
    while(!DHT11_READ() && retry < 100)
    {
        retry++;
        Delay_us(1);
    }
    
    // 延时40us判断电平
    Delay_us(40);
    if(DHT11_READ())
        return 1;
    else
        return 0;
}

// 读取一个字节
static uint8_t DHT11_Read_Byte(void)
{
    uint8_t i, data = 0;
    
    for(i = 0; i < 8; i++)
    {
        data <<= 1;
        data |= DHT11_Read_Bit();
    }
    
    return data;
}

// 读取温湿度数据
// temp:温度指针 humi:湿度指针
// 返回0:成功 1:失败
uint8_t DHT11_Read_Data(uint8_t *temp, uint8_t *humi)
{
    uint8_t buf[5];
    uint8_t i;
    
    DHT11_Rst();
    if(DHT11_Check() == 0)
    {
        for(i = 0; i < 5; i++)
        {
            buf[i] = DHT11_Read_Byte();
        }
        
        // 校验和数据是否等于前4个字节之和
        if((buf[0] + buf[1] + buf[2] + buf[3]) == buf[4])
        {
            *humi = buf[0];      // 湿度整数
            *temp = buf[2];       // 温度整数
            return 0;
        }
    }
    return 1;
}

// 初始化DHT11
uint8_t DHT11_Init(void)
{
    // GPIO已在CubeMX中初始化，这里直接复位检测
    DHT11_Rst();
    return DHT11_Check();
}
