#include "my_common_headers.h"




int choice_topic =0;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == &htim4)         
  {

    

    
     
    
//   Angle_get();



  }
  else if (htim == &htim5)    //20
  {
      // Speed_Get();
      key_button();
      // speed_pwm();
  }
}
