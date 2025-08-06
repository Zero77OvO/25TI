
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




//滤波算法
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





int Left_counter=0;
int Left_counter_pre=0;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

  //陀螺仪 
	int count_gyro = 0;
  if (htim == &htim4)          
  {
    
  //读 6050 值
   Angle_get();
   angle_z=weighted_moving_average_filter(gyroz*0.05);
//   GetImuMsg();



  //获取编码器的值
  //正转反转都还得现测，哪个轮用哪个定时器

    Left_counter=__HAL_TIM_GET_COUNTER(&htim1);
		
		Left_counter_pre = Left_counter;
    // Right_counter=__HAL_TIM_GET_COUNTER(&htim3);
		
//		count_gyro++;
//		if(count_gyro > 100)
//		{
//			pre_angle = Trans[2]；
//			count_gyro = 0；
//		}
//		if()

  }
	//每500ms采集陀螺仪角度数据，做差判断在巡线过程还是转弯过程
	//以上电角度判断在巡线中的哪一段
	//陀螺仪ai代码
  

  //执行机构
  if (htim == &htim5)    //20
  {
      // Speed_Get();
      key_button();
      // speed_pwm();
    // point_to_point(0,(int)3000);

    //左
//    if (choice_topic==1){ Emm_V5_Origin_Trigger_Return(&huart2);choice_topic=45;}  
    //上 2
		//按下
     if (choice_topic==4){topic_3_2();}  
    //下
//    else if (choice_topic==3){point_to_point(500,0);choice_topic=45;}

    //按下
//    else if (choice_topic==4){Emm_V5_Origin_Set_O(&huart2); choice_topic=45;}



    //右
    // else if(choice_topic==5){

    //   Emm_V50_Pos_Control(&huart3, 1, 20, 3000);
    // }

    //分题

    // if(choice_topic==2) {topic_2();}

    // else if(choice_topic==3){topic_3();}

    //else if (choice_topic==99){reset_num();}



  }
}
