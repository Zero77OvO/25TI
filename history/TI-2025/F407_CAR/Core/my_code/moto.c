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


//取放动作结算时 需清零
int step_total_x=0;	
int step_total_y=0;
int step_total_z=0;	

//三个步进的移动方向
int dir_x=0;
int dir_y=0;
int dir_z=0;


//三个步进的移动距离
int step_x=0;
int step_y=0;
int step_z=0;


    

// 全局变量定义
uint32_t step_delay_counter = 0;  // 延时计数器
const uint32_t step_delay_time = 5000;  // 延时时间（可根据电机调整）

void x_move(int move_step, int dir) {
    static uint8_t step_changed = 0;  // 步骤切换标志
    
    dir_x = dir;
    
    // 电机使能 & 方向控制
    if (dir_x == 1) {
        HAL_GPIO_WritePin(EN_X1_GPIO_Port, EN_X1_Pin, GPIO_PIN_SET);   // 电机使能
        HAL_GPIO_WritePin(DIR_X1_GPIO_Port, DIR_X1_Pin, GPIO_PIN_SET); // 正方向
        step_x++;
    }
    else if (dir_x == 2) {
        HAL_GPIO_WritePin(EN_X1_GPIO_Port, EN_X1_Pin, GPIO_PIN_SET);     // 电机使能
        HAL_GPIO_WritePin(DIR_X1_GPIO_Port, DIR_X1_Pin, GPIO_PIN_RESET);  // 反方向
        step_x++;
    }

    // 检查是否完成当前步数
    if (step_x >= move_step) {
        HAL_GPIO_WritePin(EN_X1_GPIO_Port, EN_X1_Pin, GPIO_PIN_RESET);  // 关闭电机
        step_x = 0;
        step_changed = 1;  // 标记步骤已切换
    }

    // 步骤切换 + 延时控制
    if (step_changed) {
        step_delay_counter++;  // 计时累加
        
        // 只有当延时时间达到才更新 step_total_x
        if (step_delay_counter >= step_delay_time) {

            if (step_total_x == 3) {step_total_x = 4;}
            else if (step_total_x == 2) {step_total_x = 3;}
            else if (step_total_x == 1) {step_total_x = 2; }
            else if (step_total_x == 0) {step_total_x = 1;}
            
            step_changed = 0;          // 清除标志
            step_delay_counter = 0;    // 重置计时
        }
    }
}

void y_move(int move_step,int dir){

	dir_y=dir;
	
	if(dir_y==1){
		HAL_GPIO_WritePin(EN_Y_GPIO_Port, EN_Y_Pin, GPIO_PIN_SET);   //电机使能
		HAL_GPIO_WritePin(DIR_Y_GPIO_Port, DIR_Y_Pin, GPIO_PIN_SET); //方向使能
		step_y++;}
	if(dir_y==2){
		HAL_GPIO_WritePin(EN_Y_GPIO_Port, EN_Y_Pin, GPIO_PIN_SET);     //电机使能
		HAL_GPIO_WritePin(DIR_Y_GPIO_Port, DIR_Y_Pin, GPIO_PIN_RESET); //方向使能
		step_y++;}	

	if(step_y>=move_step){


	HAL_GPIO_WritePin(EN_Y_GPIO_Port, EN_Y_Pin, GPIO_PIN_RESET); //关电机
		
		step_y=0;
		

	
	//
		 if(step_total_y==3){step_total_y=4;}
	else if(step_total_y==2){step_total_y=3;}
	else if(step_total_y==1){step_total_y=2;}
	else if(step_total_y==0){step_total_y=1;}

	}

}

