#include "my_common_headers.h"
#include "ti_msp_dl_config.h"


void motor_init(void)
{
	DL_TimerA_startCounter(TIMA0);
	DL_TimerA_setCaptureCompareValue(TIMA0,2000, DL_TIMER_CC_0_INDEX);
	DL_TimerA_setCaptureCompareValue(TIMA0,2000, DL_TIMER_CC_1_INDEX);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_31);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_30);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_29);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_28);	
}

void motor_a(int pwm)
{
	if(pwm<0)
	{
		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_30);
		DL_GPIO_setPins(GPIOA,DL_GPIO_PIN_31);
		
		pwm = -pwm;
	}
	else
	{
		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_31);
		DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_30);
	}
	DL_TimerA_setCaptureCompareValue(TIMA0,pwm, DL_TIMER_CC_0_INDEX);
}

void motor_b(int pwm)
{
	if(pwm<0)
	{
		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_28);
		DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_29);
		pwm = -pwm;
	}
	else
	{
		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_29);
		DL_GPIO_setPins(GPIOA,DL_GPIO_PIN_28);
	}
	DL_TimerA_setCaptureCompareValue(TIMA0,pwm, DL_TIMER_CC_1_INDEX);
}

void turn90_left(void)
{
}

void turn90_right(void)
{
}

void turn180(void)
{
}

void forward(void)   
{
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_30);
	DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_31);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_28);
	DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_29);
}

void back(void)
{
	DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_30);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_31);
	DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_28);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_29);
}

void turnleft(void)
{
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_30);
	DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_31);
	DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_28);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_29);
}

void turnright(void)   
{
	DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_30);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_31);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_28);
	DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_29);
}


pid_create(pos_pid, // name
		   1,		// P
		   0,		// I
		   0,		// D
		   0,		//
		   0,		//
		   0,		//
		   500);	//


//void pos_pwm(uint32_t aim_position)
//{
//	uint32_t pwm_out;

//	if (g_turn_left)
//	{
//		turnleft();
//		pos_pid.current = encoder_b - encoder_temp_b;
//		pos_pid.aim = aim_position;

//		PID_position(&pos_pid);

//		pwm_out = pos_pid.output;
//		DL_Timer_setCaptureCompareValue(TIMA0, 0, DL_TIMER_CC_0_INDEX);
//		DL_Timer_setCaptureCompareValue(TIMA0, pwm_out, DL_TIMER_CC_1_INDEX);
//	}
//	if (g_turn_right)
//	{
//		turnright();
//		pos_pid.current = encoder_a - encoder_temp_a;
//		pos_pid.aim = aim_position;

//		PID_position(&pos_pid);

//		pwm_out = pos_pid.output;
//		DL_Timer_setCaptureCompareValue(TIMA0, pwm_out, DL_TIMER_CC_0_INDEX);
//		DL_Timer_setCaptureCompareValue(TIMA0, 0, DL_TIMER_CC_1_INDEX);
//	}
//	if (ABS(pos_pid.error) < 100)//结束转弯  暂停数据------------------------------------------------------------------------------------
//	{
//        DL_Timer_setCaptureCompareValue(TIMA0, 0, DL_TIMER_CC_0_INDEX);
//		DL_Timer_setCaptureCompareValue(TIMA0, 0, DL_TIMER_CC_1_INDEX);
////		g_can_uart = 1;
//		g_turn_left = 0;
//		g_turn_right = 0;
////		g_forward_cnt = 0;
//	}
//}

pid_create(speed_pid, // name
		   5,		  // P
		   0,		  // I
		   0,		  // D
		   0,		  //
		   0,		  //
		   0,		  //
		   3000);	  //


void speed_pwm(float target_velo)
{
	float speed_out;
	speed_pid.current = (speed_a + speed_b) / 2;
	speed_pid.aim = target_velo;

	PID_delta(&speed_pid);

	speed_out += speed_pid.output;

	forward();

	DL_Timer_setCaptureCompareValue(TIMA0, speed_out, DL_TIMER_CC_0_INDEX);
	DL_Timer_setCaptureCompareValue(TIMA0, speed_out, DL_TIMER_CC_1_INDEX);
}

