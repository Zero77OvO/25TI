#include "my_common_headers.h"



void motor_init(void)
{
	HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL); // 开启编码器定时器
	HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL); // 开启编码器定时器
	HAL_TIM_Base_Start_IT(&htim4);					// 开启5ms定时器中断
	HAL_TIM_Base_Start_IT(&htim5);					// 开启20ms定时器中断
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);		// 开启PWM
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);		// 开启PWM
	__HAL_TIM_SetCounter(&htim2, 0);
	__HAL_TIM_SetCounter(&htim3, 0);
}


void Set_PWM_left(int motor_left)
{
	if (motor_left < 0)
	{
		motor_left = ABS(motor_left);
		__HAL_TIM_SetCompare(&htim1, TIM_CHANNEL_1, motor_left); // PA2
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_RESET);
	}
	else
	{
		__HAL_TIM_SetCompare(&htim1, TIM_CHANNEL_1, motor_left); // PA2
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_SET);
	}
}

void Set_PWM_right(int motor_right)
{
	if (motor_right < 0)
	{
		motor_right = ABS(motor_right);
		__HAL_TIM_SetCompare(&htim1, TIM_CHANNEL_2, motor_right); // PA3
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_SET);
	}
	else
	{
		__HAL_TIM_SetCompare(&htim1, TIM_CHANNEL_2, motor_right); // PA3
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_RESET);
	}
}

pid_create(speed_pid, // name
		   2,		// P
		   1,		// I
		   0.5,		// D
		   0,		//Dy
		   0,		//I_sp
		   600,		//I_li
		   950);	//



void speed_pwm(void)
{
	static int pwm_out;
	speed_pid.current = speed_a;
	speed_pid.aim = aim_speed_a;
	PID_position(&speed_pid);

	pwm_out = speed_pid.output;

    Set_PWM_left(pwm_out);
}

//pid_create(angle_pid, // name
//		   40,		// P
//		   0,		// I
//		   0,		// D
//		   0,		//
//		   0,		//
//		   0,		//
//		   500);	//

//void angle_pwm(void)
//{
//	static int pwm_out;
//	angle_pid.current = g_angle_sum;
//	angle_pid.aim = g_aim_angle;
//	PID_position(&angle_pid);

//	pwm_out = angle_pid.output;


//}

//#define MVF_LENGTH 15
//float moving_average_filtre_x(float xn)
//{
//	static int index = -1;
//	static float buffer[MVF_LENGTH];
//	static float sum = 0;
//	float yn = 0;
//	int i = 0;
//	if (index == -1)
//	{
//		for (i = 0; i < MVF_LENGTH; i++)
//			buffer[i] = xn;
//		sum = xn * MVF_LENGTH;
//		index = 0;
//	}
//	else
//	{
//		sum -= buffer[index];
//		buffer[index] = xn;
//		sum += xn;
//		index++;
//		if (index >= MVF_LENGTH)
//			index = 0;
//	}
//	yn = sum / MVF_LENGTH;
//	return yn;
//}


//float moving_average_filtre_y(float xn)
//{
//	static int index = -1;
//	static float buffer[MVF_LENGTH];
//	static float sum = 0;
//	float yn = 0;
//	int i = 0;
//	if (index == -1)
//	{
//		for (i = 0; i < MVF_LENGTH; i++)
//		{
//			buffer[i] = xn;
//		}
//		sum = xn * MVF_LENGTH;
//		index = 0;
//	}
//	else
//	{
//		sum -= buffer[index];
//		buffer[index] = xn;
//		sum += xn;
//		index++;
//		if (index >= MVF_LENGTH)
//		{
//			index = 0;
//		}
//	}
//	yn = sum / MVF_LENGTH;
//	return yn;
//}
//int angle_cnt = 0;
//float last_angle = 0;
//float angle_jiaozhun(void)
//{
//	float angle = Trans[2];
//	float angle_return;

//	if ((angle - last_angle) > 360 * 0.8)
//	{
//		angle_cnt--;
//	}
//	else if ((angle - last_angle) < -360 * 0.8)
//	{
//		angle_cnt++;
//	}
//	angle_return = angle_cnt * 360 + Trans[2];
//	last_angle = angle;
//	return angle_return;
//}

void Emm_V50_Pos_Control(UART_HandleTypeDef *huart, uint8_t dir, uint32_t vel, uint32_t dushu) // 3200脉冲一圈
{
  uint8_t cmd[16] = {0};
  // 装载命令
  cmd[0] = 0x01; // 地址
  cmd[1] = 0xFD; // 功能码

  cmd[2] = dir; // 方向(前半字节)

  cmd[3] = (uint8_t)(vel >> 8); // 速度
  cmd[4] = (uint8_t)(vel >> 0);

  cmd[5] = 0x00; // 加速度

  cmd[6] = (uint8_t)(dushu >> 24); // 脉冲数
  cmd[7] = (uint8_t)(dushu >> 16);
  cmd[8] = (uint8_t)(dushu >> 8);
  cmd[9] = (uint8_t)(dushu >> 0);

  cmd[10] = 0x01;
  cmd[11] = 0x00;
  cmd[12] = 0x6B;

  // 发送命令
  HAL_UART_Transmit_IT(huart, cmd, 13);
}

// 电机立即停止  01 FE 98 00 6B
void Emm_V50_stop(UART_HandleTypeDef *huart)
{
  uint8_t cmd[16] = {0};
  cmd[0] = 0x01;
  cmd[1] = 0xFE;
  cmd[2] = 0x98;
  cmd[3] = 0x00;
  cmd[4] = 0x6B;

  HAL_UART_Transmit_IT(huart, cmd, 5);
}

//设置零点
void Emm_V5_Origin_Set_O(UART_HandleTypeDef *huart)
{
   uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  0x01;                       // 地址
  cmd[1] =  0x93;                       // 功能码
  cmd[2] =  0x88;                       // 辅助码
  cmd[3] =  0x00;                        // 是否存储标志，false为不存储，true为存储
  cmd[4] =  0x6B;                       // 校验字节
  
  // 发送命令
  HAL_UART_Transmit_IT(huart, cmd, 5);
}

//回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零

void Emm_V5_Origin_Trigger_Return(UART_HandleTypeDef *huart)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  0x01;                       // 地址
  cmd[1] =  0x9A;                       // 功能码
  cmd[2] =  0x00;                     // 回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零
  cmd[3] =  0x00;                        // 多机同步运动标志，false为不启用，true为启用
  cmd[4] =  0x6B;                       // 校验字节
  
  // 发送命令
  HAL_UART_Transmit_IT(huart, cmd, 5);
}


