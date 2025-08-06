#include "my_common_headers.h"


int step_move=0;
int num=0;
int sec_num=0;

int choice_topic=1;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == &htim4)         
  {

      if (choice_topic==1){Topic_1();}  

    
     
    
//   Angle_get();



  }
  else if (htim == &htim5)    //20
  {
      // Speed_Get();
      key_button();
      // speed_pwm();
  }
}
