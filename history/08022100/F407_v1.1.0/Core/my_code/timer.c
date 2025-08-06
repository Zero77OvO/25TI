
#include "my_common_headers.h"




int point_s=0;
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
    point_s=1;
    
    Angle_get();

    GetImuMsg();


  }
  if (htim == &htim5)    //20
  {
      // Speed_Get();
      key_button();
      // speed_pwm();

    
    if (choice_topic==1){stop_tracking() ;}  
    //上
    else if (choice_topic==2){point_to_point((int)3000,0);choice_topic=45;}  
    //下
    else if (choice_topic==3){point_to_point((int)-3000,0);choice_topic=45;}       
    else if (choice_topic==4){tracking_loop();}


    //分题

    // if(choice_topic==2) {topic_2();}

    // else if(choice_topic==3){topic_3();}

    //else if (choice_topic==99){reset_num();}



  }
}
