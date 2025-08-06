#include "my_common_headers.h"
#include <math.h>

void motor_init(void)
{
	// HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL); // 开启编码器定时器
	// HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL); // 开启编码器定时器
	HAL_TIM_Base_Start_IT(&htim4); // 开启1us定时器中断
	HAL_TIM_Base_Start_IT(&htim5); // 开启20ms定时器中断
	// HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);		// 开启PWM
	// HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);		// 开启PWM
	// __HAL_TIM_SetCounter(&htim2, 0);
	// __HAL_TIM_SetCounter(&htim3, 0);
	// 步进
	// HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	// HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);

	// __HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_1, 250);
	// __HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_2, 250);

	HAL_GPIO_WritePin(EN_X_GPIO_Port, EN_X_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EN_Y_GPIO_Port, EN_Y_Pin, GPIO_PIN_SET);
}

uint8_t stop_x, stop_y;
int32_t target_abs_x, target_abs_y;
// 累计误差（用于动态调整每一步的移动量）
int32_t error = 0;
// 当前绝对位置
int32_t current_abs_x = 0, current_abs_y = 0;
int initialized_line = 0;

int current_x=0; int current_y=0;

EdgeType currentEdge;

//激光笔启动关闭
//void draw_point(int mode ){
//	if(mode==1){HAL_GPIO_WritePin(Relay_GPIO_Port, Relay_Pin, GPIO_PIN_SET);}
//	else {HAL_GPIO_WritePin(Relay_GPIO_Port, Relay_Pin, GPIO_PIN_RESET);}

//}


void point_to_point(int target_x, int target_y)
{
	if (!initialized_line)
	{
		initialized_line = 1;
		stop_x = stop_y = 0;
			// 方向（1为正方向，0为负方向，根据实际电机定义调整）
		int dir_x = (target_x > 0) ? 0 : 1;
		int dir_y = (target_y > 0) ? 1 : 0;
 if (choice_topic == 3){		int dir_x = (target_x > 0) ? 1 : 0;
		int dir_y = (target_y > 0) ? 0 : 1;}
 
		if (dir_x)
			HAL_GPIO_WritePin(DIR_X_GPIO_Port, DIR_X_Pin, GPIO_PIN_SET);
		else
			HAL_GPIO_WritePin(DIR_X_GPIO_Port, DIR_X_Pin, GPIO_PIN_RESET);
		if (dir_y)
			HAL_GPIO_WritePin(DIR_Y_GPIO_Port, DIR_Y_Pin, GPIO_PIN_SET);
		else
			HAL_GPIO_WritePin(DIR_Y_GPIO_Port, DIR_Y_Pin, GPIO_PIN_RESET);

		// // 固定速度（两个电机速度相同）
		// const int speed = 10;

		// 计算x、y方向总脉冲数（绝对值，绝对位置模式下的目标位置）
		target_abs_x = abs(target_x);
		target_abs_y = abs(target_y);
	}
		if (target_x == 0 && target_y == 0)
			return;

		// 累计误差（用于动态调整每一步的移动量）
		error = 0;
		// 当前绝对位置
		current_abs_x = 0, current_abs_y = 0;

		// 确定主要移动方向（步数多的方向）
		if (target_abs_x >= target_abs_y && !stop_x)
		{
			// x方向为主要方向，每步至少移动x轴1个脉冲
			while (current_abs_x < target_abs_x || current_abs_y < target_abs_y)
			{
				// 每次至少移动x轴1个脉冲
				int step_x = 1;
				current_abs_x += step_x;
				if (current_abs_x >= target_abs_x)
					stop_x = 1;

				// 累计误差 = 2*dy - dx（Bresenham算法核心）
				error += 2 * target_abs_y;
				// 当误差超过dx时，移动y轴1个脉冲，并修正误差
				int step_y = 0;
				if (error > target_abs_x)
				{
					step_y = 1;
					current_abs_y += step_y;
					if (current_abs_y >= target_abs_y)
						stop_y = 1;
					error -= 2 * target_abs_x;
				}

				// 发送x轴移动指令（绝对位置模式）
				if (step_x > 0)
				{
					// 发送到当前绝对位置
					HAL_GPIO_TogglePin(Step_X_GPIO_Port, Step_X_Pin);
					HAL_Delay_us(1);
					// __HAL_TIM_ENABLE(&htim4);
					// HAL_TIM_OnePulse_Start(&htim4, TIM_CHANNEL_1);
					// HAL_Delay(1); // 等待脉冲发送（时长需大于PWM周期，确保输出一个完整脉冲）

					// Emm_V50_Pos_Control(&huart3, dir_x, speed, current_abs_x);
					// HAL_Delay(1);
				}

				// 发送y轴移动指令（绝对位置模式）
				if (step_y > 0)
				{
					// 发送到当前绝对位置
					HAL_GPIO_TogglePin(Step_Y_GPIO_Port, Step_Y_Pin);
					HAL_Delay_us(1);
					// __HAL_TIM_ENABLE(&htim4);
					// HAL_TIM_OnePulse_Start(&htim4, TIM_CHANNEL_2);
					// HAL_Delay(1);

					// Emm_V50_Pos_Control(&huart6, dir_y, speed, current_abs_y);
					// HAL_Delay(1);
				}
			}
	}
	else if (target_abs_y >= target_abs_x && !stop_y)
	{
		// y方向为主要方向，每步至少移动y轴1个脉冲
		while (current_abs_x < target_abs_x || current_abs_y < target_abs_y)
		{
			// 每次至少移动y轴1个脉冲
			int step_y = 1;
			current_abs_y += step_y;
			if (current_abs_y >= target_abs_y)
				stop_y = 1;

			// 累计误差 = 2*dx - dy
			error += 2 * target_abs_x;
			// 当误差超过dy时，移动x轴1个脉冲，并修正误差
			int step_x = 0;
			if (error > target_abs_y)
			{
				step_x = 1;
				current_abs_x += step_x;
				if (current_abs_x >= target_abs_x)
					stop_x = 1;
				error -= 2 * target_abs_y;
			}

			// 发送y轴移动指令（绝对位置模式）
			if (step_y > 0)
			{
				HAL_GPIO_TogglePin(Step_Y_GPIO_Port, Step_Y_Pin);
				HAL_Delay_us(1);

				// __HAL_TIM_ENABLE(&htim4);
				// HAL_TIM_OnePulse_Start(&htim4, TIM_CHANNEL_2);
				// HAL_Delay(1);

				// Emm_V50_Pos_Control(&huart6, dir_y, speed, current_abs_y);
				// HAL_Delay(1);
			}

			// 发送x轴移动指令（绝对位置模式）
			if (step_x > 0)
			{
				HAL_GPIO_TogglePin(Step_X_GPIO_Port, Step_X_Pin);
				HAL_Delay_us(1);

				// __HAL_TIM_ENABLE(&htim4); //////////////////////////////////不使能走不了，使能会同时产生高电平跳变，导致两个电机一起动
				// HAL_TIM_OnePulse_Start(&htim4, TIM_CHANNEL_1);//////////////测试过1ms，500us，20us周期
				// HAL_Delay(1); // 等待脉冲发送（时长需大于PWM周期，确保输出一个完整脉冲）

				// Emm_V50_Pos_Control(&huart3, dir_x, speed, current_abs_x);
				// HAL_Delay(1);
			}
		}
	}
    if(stop_x || stop_y)
    {
//        choice_topic = 0; 
        initialized_line = 0;
    }    
}


/**
 * @brief 绝对位置模式下移动到目标X坐标
 * @param target_x 目标X坐标(单位: mm)
 */
void p2p(int target_x)
{
    
    // 计算需要移动的距离
    int32_t delta_x = target_x - current_x;
    
    // 如果目标位置与当前位置相同，无需移动
    if (delta_x == 0) {
        return;
    }
    
    // 设置X轴方向
    int dir_x = (delta_x > 0) ? 0 : 1;  // 正向为0，反向为1
    if (dir_x)
        HAL_GPIO_WritePin(DIR_X_GPIO_Port, DIR_X_Pin, GPIO_PIN_SET);
    else
        HAL_GPIO_WritePin(DIR_X_GPIO_Port, DIR_X_Pin, GPIO_PIN_RESET);
    
    // 计算需要移动的总步数(取绝对值)
    uint32_t total_steps = abs(delta_x);
    
    // 执行步进运动
    for (uint32_t i = 0; i < total_steps; i++) {
        // 发送一个脉冲，移动一步
        HAL_GPIO_TogglePin(Step_X_GPIO_Port, Step_X_Pin);
			for (uint32_t i = 0; i < 200; i++) {}
//        HAL_Delay_us(1);  // 脉冲宽度
        
        // 更新当前位置
        current_x += (delta_x > 0) ? 1 : -1;  
    }
}




//串口控Y电机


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

	cmd[10] = 0x00;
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

// 设置零点
void Emm_V5_Origin_Set_O(UART_HandleTypeDef *huart)
{
	uint8_t cmd[16] = {0};

	// 装载命令
	cmd[0] = 0x01; // 地址
	cmd[1] = 0x93; // 功能码
	cmd[2] = 0x88; // 辅助码
	cmd[3] = 0x01; // 是否存储标志，false为不存储，true为存储
	cmd[4] = 0x6B; // 校验字节

	// 发送命令
	HAL_UART_Transmit_IT(huart, cmd, 5);
}

// 回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零

void Emm_V5_Origin_Trigger_Return(UART_HandleTypeDef *huart)
{
	uint8_t cmd[16] = {0};

	// 装载命令
	cmd[0] = 0x01; // 地址
	cmd[1] = 0x9A; // 功能码
	cmd[2] = 0x00; // 回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零
	cmd[3] = 0x00; // 多机同步运动标志，false为不启用，true为启用
	cmd[4] = 0x6B; // 校验字节

	// 发送命令
	HAL_UART_Transmit_IT(huart, cmd, 5);
}


#define L       0.5    // 替换原0.5的固定参数（可根据机械结构修改）


/**
 * @brief  根据x计算角速度w2
 * @param  x：编码器测得的长度
 * @return 角速度w2（单位：rad/s）
 */
float calculate_angular_velocity(float x)
{
    float theta;         // 角度（弧度）
    float cos_theta;     // cos(theta)
    float v2;            // v0分解到旋转方向的线速度
    float angular_vel;   // 角速度
		float v0;
		x *= 0.014522; //脉冲换算厘米数
		v0 = (Left_counter_pre - Left_counter) / 0.005;
    // 计算角度theta = arctan((L + x)/L)
    theta = atan((L + x) / L);

    // 计算v0在旋转方向的分量v2 = v0 * cos(theta)
    cos_theta = cos(theta);
    v2 = v0 * cos_theta;

    // 计算旋转半径
    float rotation_radius = sqrt(L * L + (L + x) * (L + x));

    // 角速度 = 线速度 / 旋转半径
    angular_vel = v2 / rotation_radius;

    return angular_vel;
}



#define PI                 3.1415926535


//编码器采集值乘以系数再传入
float calculatePTZAngularVelocity(float y, float x, EdgeType edge)
{
	float y_1 = 1.5 - y;
	float x_1 = - x;
	float theta_1 = (atan2(y_1, x_1) - PI/4) * (180 / PI);
	float theta_2 = (atan2(y_1, x_1) - atan(3)) * (180 / PI);
	float theta_3 = (atan2(y_1, x_1) - atan(1/3)-PI/2) * (180 / PI);
	float theta_4 = (3/4 * PI - atan2(y_1, x_1)) * (180 / PI);
	if(LEFT_EDGE)
		return theta_1;
	if(BOTTOM_EDGE)
		return theta_2;
	if(RIGHT_EDGE)
		return theta_3;
	if(RIGHT_EDGE)
		return theta_4;
}












