/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "delay.h"
#include "dht11.h"
#include "bh1750.h"
#include "oled.h"
#include "mq135.h"
#include "mq7.h"
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t temperature = 0;
uint8_t humidity = 0;
uint16_t light_lux = 0;
uint8_t air_quality = 0;
uint16_t co_value = 0;

float mq135_voltage = 0; 
float mq7_voltage = 0;


char display_buf[32];
char ble_send_buf[128];

uint32_t last_read_time = 0;
uint32_t last_send_time = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void Read_All_Sensors(void);
void Display_All_Data(void);
void Send_Data_To_Air780e(void);
void ShowWarmUpCountdown(uint16_t seconds);   // 添加这一行
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_TIM2_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
    Delay_Init();           // 初始化延时
    OLED_Init();            // 初始化OLED
    BH1750_Init();          // 初始化光照传感器
    DHT11_Init();           // 初始化温湿度传感器
   
    // 显示开机画面
    OLED_Clear();
    OLED_ShowString(20, 0, "Environment", 16);
    OLED_ShowString(30, 3, "Monitor", 16);
    OLED_ShowString(10, 6, "System Ready!", 12);
    Delay_ms(2000);
    // 预热倒计时（20秒）
    ShowWarmUpCountdown(20);
	MQ135_Init();
	MQ135_Calibrate();   // 读取当前 Rs 作为 R0
	MQ7_Init();   
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	  while (1)
	  {
        
        // 每2秒读取一次传感器数据
        if(HAL_GetTick() - last_read_time > 2000)
        {
            Read_All_Sensors();
            Display_All_Data();
            last_read_time = HAL_GetTick();
        }
        
        // 每6秒通过 Air780e 发送一次数据
		if(HAL_GetTick() - last_send_time > 5000)
		{
			Send_Data_To_Air780e();
			last_send_time = HAL_GetTick();
		}
        
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
// 读取所有传感器数据
void Read_All_Sensors(void)
{
    // 读取DHT11温湿度
    DHT11_Read_Data(&temperature, &humidity);
    
    // 读取BH1750光照强度
    light_lux = BH1750_Read_Lux();
	
    // 读取MQ135和MQ7
    air_quality = MQ135_GetAirQuality(); // 获取估算的空气质量指数
    co_value = MQ7_GetCO();              // 获取估算的CO浓度
    
}

/**
 * @brief 显示预热倒计时
 * @param seconds 总预热秒数（例如 180 秒）
 */
void ShowWarmUpCountdown(uint16_t seconds)
{
    char buf[20];
    OLED_Clear();
    
    for (uint16_t i = seconds; i > 0; i--)
    {
        // 清屏并显示提示文字
        OLED_Clear();
        OLED_ShowString(0, 0, "Warming up MQ", 16);
        OLED_ShowString(0, 2, "Please wait...", 16);
        
        // 显示剩余秒数
        sprintf(buf, "Remaining: %3d s", i);
        OLED_ShowString(0, 4, buf, 16);
        
        // 每秒更新一次
        HAL_Delay(1000);
    }
    
    // 预热完成提示
    OLED_Clear();
    OLED_ShowString(0, 2, "Warm-up done!", 16);
    HAL_Delay(1000);
    OLED_Clear();
}

// OLED显示所有数据
void Display_All_Data(void)
{
    OLED_Clear();
    
    // 第1行 (y=0): 温度 + 湿度  例如 "T:25C H:60%"
    sprintf(display_buf, "T:%d C H:%d %%", temperature, humidity);
    OLED_ShowString(0, 0, display_buf, 16);
    
    // 第2行 (y=2): 光照强度
    sprintf(display_buf, "Light:%d lx", light_lux);
    OLED_ShowString(0, 2, display_buf, 16);
    
   sprintf(display_buf, "AirQ:%d %%", air_quality);
    OLED_ShowString(0, 4, display_buf, 16);
    
    sprintf(display_buf, "CO:%d ppm", co_value);
    OLED_ShowString(0, 6, display_buf, 16);
}

// 通过 Air780e 发送数据到手机
void Send_Data_To_Air780e(void)
{
    sprintf(ble_send_buf, 
        "T:%d,H:%d%%,L:%d lx,AirQ:%d%%,CO:%d ppm\r\n", 
        temperature, humidity, light_lux, air_quality, co_value);
    HAL_UART_Transmit(&huart1, (uint8_t*)ble_send_buf, strlen(ble_send_buf), 1000);
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
