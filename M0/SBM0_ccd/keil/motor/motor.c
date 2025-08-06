#include "my_common_headers.h"
#include "ti_msp_dl_config.h"


void motor_init(void)
{
	DL_TimerA_startCounter(TIMA0);
	DL_TimerA_setCaptureCompareValue(TIMA0,0, DL_TIMER_CC_0_INDEX);
	DL_TimerA_setCaptureCompareValue(TIMA0,0, DL_TIMER_CC_1_INDEX);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_31);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_30);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_29);
	DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_28);	
}

//void motor_b(int pwm)
//{
//	if(pwm < 0)
//	{
//		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_30);
//		DL_GPIO_setPins(GPIOA,DL_GPIO_PIN_31);
//		
//		pwm = -pwm;
//	}
//	else
//	{
//		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_31);
//		DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_30);
//	}
//	DL_TimerA_setCaptureCompareValue(TIMA0,pwm, DL_TIMER_CC_0_INDEX);
//}

//void motor_a(int pwm)
//{
//	if(pwm < 0)
//	{
//		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_28);
//		DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_29);
//		pwm = -pwm;
//	}
//	else
//	{
//		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_29);
//		DL_GPIO_setPins(GPIOA,DL_GPIO_PIN_28);
//	}
//	DL_TimerA_setCaptureCompareValue(TIMA0, pwm, DL_TIMER_CC_1_INDEX);
//}

void motor_b(int pwm)
{
	if(pwm > 0)
	{
		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_30);
		DL_GPIO_setPins(GPIOA,DL_GPIO_PIN_31);
	}
	else
	{
		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_31);
		DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_30);
        pwm = -pwm;
	}
	DL_TimerA_setCaptureCompareValue(TIMA0,pwm, DL_TIMER_CC_0_INDEX);
}

void motor_a(int pwm)
{
	if(pwm > 0)
	{
		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_28);
		DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_29);
	}
	else
	{
		DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_29);
		DL_GPIO_setPins(GPIOA,DL_GPIO_PIN_28);
        pwm = -pwm;
	}
	DL_TimerA_setCaptureCompareValue(TIMA0, pwm, DL_TIMER_CC_1_INDEX);
}



void break_b(void)
{
    DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_30);
    DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_31);
    DL_TimerA_setCaptureCompareValue(TIMA0, 0, DL_TIMER_CC_1_INDEX);
}
#define MVF_LENGTH 5
float moving_average_filtre(float x)
{
	static int index = -1;
	static float buffer[MVF_LENGTH];
	static float sum = 0;
	float out = 0;
	int i = 0;
	if (index == -1)
	{
		for (i = 0; i < MVF_LENGTH; i++)
		{
			buffer[i] = x;
		}
		sum = x * MVF_LENGTH;
		index = 0;
	}
	else
	{
		sum -= buffer[index];
		buffer[index] = x;
		sum += x;
		index++;
		if (index >= MVF_LENGTH)
		{
			index = 0;
		}
	}
	out = sum / MVF_LENGTH;
	return out;
 }

pid_create(speed_pid, // name
		   1.4,		  // P  //1.4
		   0.02,		  // I  //0.1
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

//	speed_out = speed_pid.output;

//	forward();

//	DL_Timer_setCaptureCompareValue(TIMA0, speed_out, DL_TIMER_CC_0_INDEX);
//	DL_Timer_setCaptureCompareValue(TIMA0, speed_out, DL_TIMER_CC_1_INDEX);
}





