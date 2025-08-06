
#include "my_common_headers.h"

void HAL_Delay_us(uint16_t us)
{
  __HAL_TIM_SET_COUNTER(&htim4, 0);
  HAL_TIM_Base_Start(&htim4);

  while (__HAL_TIM_GET_COUNTER(&htim4) < us)
    ;

  HAL_TIM_Base_Stop(&htim4);
}

int choice_topic = 0;

// 加在tracking_loop_true_mpu函数中合适位置

// 滤波算法
#define N 5
const float coe[N] = {1, 2, 3, 4, 5}; // 权重系数
const float sum_coe = 15.0f;          // 系数和

float gyro_buf[N] = {0};
int buf_index = 0;
float filtered_gyro = 0;

float angle_z = 0;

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

int newEdge; // 初始化为默认值

int Left_counter = 0;
int Left_counter_pre = 0;

int line_cnt = 0;
float theta_angle;

float x_m, y_m;

int lastEdge = -1; // 初始值为非法边，确保首次进入时能触发更新
float aaa;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

  // 陀螺仪
  if (htim == &htim4)
  {

    // 读 6050 值
    Angle_get();
		
    Left_counter = __HAL_TIM_GET_COUNTER(&htim1);



    if (line_cnt == 1) // 270
    {
      x_m = -0.5;
      y_m = 1.0 - (65535 - Left_counter) * 0.014522 / 100.0;
      aaa = calculatePTZAngularVelocity(y_m, x_m, LEFT_EDGE);
      comp_theta = (int)((aaa * k_theta) / (float)(1.8 / 256.0) + 0.5);
    }
    else if (line_cnt == 2) // 注意跨0°情况 0
    {
      x_m = (65535 - Left_counter) * 0.014522 / 100.0 - 0.5;
      y_m = 0;
      aaa = calculatePTZAngularVelocity(y_m, x_m, BOTTOM_EDGE);
      comp_theta = (int)((aaa * k_theta) / (float)(1.8 / 256.0) + 0.5);
    }
    else if (line_cnt == 3) // 90
    {
      x_m = 0.5;
      y_m = (65535 - Left_counter) * 0.014522 / 100.0;
      aaa = calculatePTZAngularVelocity(y_m, x_m, RIGHT_EDGE);
      comp_theta = (int)((aaa * k_theta) / (float)(1.8 / 256.0) + 0.5);
    }
    else if (line_cnt == 4) // 180
    {
      x_m = 0.5 - (65535 - Left_counter) * 0.014522 / 100.0;
      y_m = 1.0;
      aaa = calculatePTZAngularVelocity(y_m, x_m, TOP_EDGE);
      comp_theta = (int)((aaa * k_theta) / (float)(1.8 / 256.0) + 0.5);
    }


  }
  // 每500ms采集陀螺仪角度数据，做差判断在巡线过程还是转弯过程
  // 以上电角度判断在巡线中的哪一段
  // 陀螺仪ai代码

  // 执行机构  8400
  if (htim == &htim5) // 20
  {
    // Speed_Get();
    key_button();

    //		 tracking_loop_true_mpu();

    // speed_pwm();
    // point_to_point(0,(int)3000);
//tracking_loop_true();
    // 左
    if (choice_topic == 1)
    {
     topic_3_1();
			
			
    }
    // 上 2
    
    else if (choice_topic == 2)
    {
      
			Emm_V5_Origin_Trigger_Return(&huart2);
			choice_topic =11;
    }

    // 下
    else if (choice_topic == 3)
    { laser_control(1);
      draw_custom_shape() ;
			
    }

    // 按下
    else if (choice_topic == 4)
    {
      topic_4();laser_control(1);
    }
		
		if (choice_topic == 55){
			
			tracking_loop_true();
			
		}

    // 右
     if(choice_topic==5){

      topic_3_2();
     }

    // 分题

    // if(choice_topic==2) {topic_2();}

    // else if(choice_topic==3){topic_3();}

    // else if (choice_topic==99){reset_num();}
  }
}
