/*
 * @Author: zzz
 * @Date: 2025-07-24 19:28:48
 * @LastEditors: zzz
 * @LastEditTime: 2025-07-28 18:04:39
 * @FilePath: \MDK-ARMc:\Users\Canoe\Desktop\F407_v1.0.0\Core\my_code\timer.c
 * @Description: 
 * 
 * Copyright (c) 2025 by ${鸽急摆}, All Rights Reserved. 
 */
#include "my_common_headers.h"

void HAL_Delay_us(uint16_t us)
{
  __HAL_TIM_SET_COUNTER(&htim4, 0);
  HAL_TIM_Base_Start(&htim4);

  while (__HAL_TIM_GET_COUNTER(&htim4) < us)
    ;

  HAL_TIM_Base_Stop(&htim4);
}

int choice_topic =0;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == &htim4)         
  {

    
    
//   Angle_get();



  }
  if (htim == &htim5)    //20
  {
      // Speed_Get();
      key_button();
      // speed_pwm();
  }
}
