#include "pid.h"

extern float p,i,d;

void PID_position(spid_struct *pid)
{
	float output,inter;
	//得到误差
	pid->error = pid->aim - pid->current;
	//动态参数
	if(pid->dynamic != 0)
	{
		if(ABS(pid->error) <= 48 && pid->error > 0)
			pid->k = 0.05 * pid->error - 0.6;
		else if(ABS(pid->error) <= 48 && pid->error < 0)
			pid->k = -0.05 * pid->error - 0.6;
		else if(ABS(pid->error) > 48 && pid->error > 0)
			pid->k = -0.02 * pid->error + 2.76;
		else if(ABS(pid->error) > 48 && pid->error < 0)
			pid->k = 0.02 * pid->error + 2.76;
		if(pid->k <= 1 / pid->dynamic)pid->k = 1 / pid->dynamic;
		else if(pid->k >= 1 * pid->dynamic)pid->k = 1 * pid->dynamic;	
	}
	else 
		pid->k = 1;
	//积分分离
	if(pid->i_sp == 0)
		pid->error_sum += pid->error;
	else
	{
		if((pid->error < pid->i_sp)&&(pid->error > -pid->i_sp))
		{
			pid->error_sum += pid->error;
		}
		else 
		{
			pid->error_sum = 0;
		}
	}
	inter = (pid->i) * pid->error_sum;
	//积分限幅
	if(pid->i_limit != 0)
	{
		if(inter > pid->i_limit)
			inter = pid->i_limit;
		else if(inter < -pid->i_limit) 
			inter = -pid->i_limit;
	}
	//计算输出
	output = (pid->p) * (pid->error) * (pid->k) + (pid->d) * (pid->error - pid->error_pre) * (pid->k) + inter;
	//更新误差pre
	pid->error_pre = pid->error;
	//输出限幅
	if(pid->out_limit != 0 )
	{
		if(output > pid->out_limit)
		{
			output =  pid->out_limit;
		}
		else if(output < -pid->out_limit)
		{
			output =  -pid->out_limit;
		}
	}
	//更新输出
	pid->output = output;
}
void PID_delta(spid_struct *pid)
{	
	float deriv,increment;
	//得到误差
	pid->error = pid->aim - pid->current;
	//得到增量
	deriv = pid->error - 2 * pid->error_pre + pid->error_pre_pre;
	//计算增量输出
	increment = (pid->p * (pid->error  - pid->error_pre)) + (pid->i) * (pid->error) + (pid->d) * deriv;
	
	pid->output += increment;
	
	//更新误差pre pre_pre
	pid->error_pre_pre = pid->error_pre;
	pid->error_pre = pid->error;
	if(pid->out_limit != 0 )
	{
		//输出限幅
		if(pid->output > pid->out_limit)
		{
			pid->output =  pid->out_limit;
		}
		else if(pid->output < -pid->out_limit)
		{
			pid->output =  -pid->out_limit;
		}
	}
}

void PID_init(spid_struct *pid)
{
	pid->aim = 0;
	pid->error = 0;
	pid->error_pre = 0;
	pid->error_sum = 0;
}
