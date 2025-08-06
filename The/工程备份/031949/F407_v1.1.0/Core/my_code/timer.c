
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





#define N 5
const float coe[N] = {1, 2, 3, 4, 5};  // 权重系数
const float sum_coe = 15.0f;            // 系数和

float gyro_buf[N] = {0};
int buf_index = 0;
float filtered_gyro = 0;

float angle_z=0;

char weighted_moving_average_filter(float new_gyro)
{
    filtered_gyro -= gyro_buf[buf_index] * coe[buf_index] / sum_coe;
    
    // 存入新数据并更新加权和
    gyro_buf[buf_index] = new_gyro;
    filtered_gyro += new_gyro * coe[buf_index] / sum_coe;
    
    // 更新索引（循环缓冲区）
    buf_index = (buf_index + 1) % N;
    
    return filtered_gyro;
}





void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == &htim4)         
  {
    point_s=1;
    
//    Angle_get();
//    angle_z=weighted_moving_average_filter(gyroz*0.05);
//    
    // GetImuMsg();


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
    else if (choice_topic==4){topic_2();}


    //分题

    // if(choice_topic==2) {topic_2();}

    // else if(choice_topic==3){topic_3();}

    //else if (choice_topic==99){reset_num();}



  }
}
