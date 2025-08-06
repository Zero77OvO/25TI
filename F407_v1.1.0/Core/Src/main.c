/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2024 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "my_common_headers.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

#define compare 200

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

int timset = 0;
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
  MX_DMA_Init();
  MX_SPI1_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_TIM2_Init();
  MX_TIM5_Init();
  MX_TIM1_Init();
  MX_USART6_UART_Init();
  /* USER CODE BEGIN 2 */

  LCD_Init();
  LCD_Fill(0, 0, LCD_W, LCD_H, WHITE);

  // HAL_UART_Receive_IT(&huart2, (uint8_t *)&uart2_RxBuf, 1);

  // HAL_UART_Receive_IT(&huart6, (uint8_t *)&uart6_receive, 1);
  // HAL_UART_Receive_IT(&huart3, (uint8_t *)&uart3_receive, 1);

  HAL_UART_Receive_IT(&huart2, (uint8_t *)&USART1_NewData, 1); // 串口二 给Y步进 后面变量名字没改 是usart1
  HAL_UART_Receive_IT(&huart6, (uint8_t *)&USART3_NewData, 1); // 摄像头，串口三给X步进
  // HAL_UART_s(&huart6, (uint8_t *)&USART6_NewData, 1);

  LCD_Fill(0, 0, LCD_W, LCD_H, BLACK);
  // HAL_UART_Receive_IT(&huart2,(uint8_t *)&USART1_NewData_1,1);

  HAL_TIM_Base_Start_IT(&htim4); // 开启20ms定时器中断
  HAL_TIM_Base_Start_IT(&htim5); // 开启20ms定时器中断

  // 编码器初始化

  HAL_TIM_Encoder_Start(&htim1, TIM_CHANNEL_ALL);
  // HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);

  // 编码器初始值
  __HAL_TIM_SET_COUNTER(&htim1, 65535);

  // // 步进
  // HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  // HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);

  // __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, 5000);
  // __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_2, 5000);

  // motor_init();

  MPU_Init();

  motor_init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  char buffer[50]; // 确保缓冲区足够大

  // 格式化多个变量到 buffer

////  laser_control(1);

  while (1)
  {
    if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11) == 1)
    {
      HAL_Delay(20);
      if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11) == 0)
      {
        __HAL_TIM_SET_COUNTER(&htim1, 65535);
        line_cnt++;
        if (line_cnt == 5)
          line_cnt = 1;
      }
    }

    //    tracking_loop_true_mpu();
    //		HAL_Delay(5);
    //    timset++;
    //		Trans[2]

    //    if(timset>3){
    //    HAL_UART_Transmit(&huart1, (uint8_t *)buffer, strlen(buffer), HAL_MAX_DELAY);
    //      timset=0;

    //    }
    //    // // 1 push  2 right 3 left 4 down 5 up
    //    // vofa_send();

    ////陀螺仪

    //  //左轮正转--
    //   sprintf(buffer, "%f, %d  %f \n\r  ", gyroz*0.05,compensation,Trans[2]);

    // 通过 UART 发送
    // if (choice_topic==4){timset -= 500;}

    //	 if (choice_topic==4)
    //	{

    //	timset += 500;choice_topic=45;
    //	}
    //	 p2p(timset);

    //		tracking_loop_true_mpu();
    main_key();

    // LCD_ShowFloatNum1(0, 0, Trans[0], 6, RED, WHITE, 16);
    // LCD_ShowIntNum(0, 25, point_s, 6, RED, WHITE, 16);

    // // LCD_ShowFloatNum1(0, 25, speed_a, 6, RED, WHITE, 16);
    // // LCD_ShowIntNum(0, 50, aim_speed_a, 6, RED, WHITE, 16);
    // LCD_ShowFloatNum1(0, 50,  aacx, 3, RED, WHITE, 16);
    // LCD_ShowFloatNum1(32, 50, gyrox, 3, RED, WHITE, 16);

    // LCD_ShowIntNum(0, 75, MPU_Get_Temperature(), 3, RED, WHITE, 16);

    // // LCD_ShowIntNum(32, 75, total_move_y, 3, RED, WHITE, 16);

    // //GREEN - RED +
    // if(move_x<0){LCD_ShowIntNum(0, 140, -move_x, 5, BLUE, WHITE, 16);}
    // else {LCD_ShowIntNum(0, 140, move_x, 5, RED, WHITE, 16);}

    // if(move_y<0){LCD_ShowIntNum(60, 140, -move_y, 5, BLUE, WHITE, 16);}
    // else {LCD_ShowIntNum(60, 140, move_y, 5, RED, WHITE, 16);}

    // HAL_UART_Transmit(&huart6, (uint8_t *)1, strlen(1), HAL_MAX_DELAY);

    // y轴电机给正值往上， 给- 往下
    // x轴给负的 往左 + 往右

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

  /** Configure the main internal regulator output voltage
   */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
#ifdef USE_FULL_ASSERT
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
