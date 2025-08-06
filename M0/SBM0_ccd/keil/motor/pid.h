/*
 * @Author: zzz
 * @Date: 2024-03-31 01:30:46
 * @LastEditors: zzz
 * @LastEditTime: 2024-04-02 03:21:16
 * @FilePath: \MDK-ARMc:\Users\Canoe\Desktop\YYHD\Core\Inc\pid.h
 * @Description: 
 * 
 * Copyright (c) 2024 by ${????}, All Rights Reserved. 
 */
#ifndef __PID_H__
#define __PID_H__

#ifdef __cplusplus
extern "C" {
#endif

#define ABS(x) ((x) < 0 ? -(x) : (x))
	

struct pid_struct
{	
	float p;
	float i;
	float d;
	float i_sp;
	float i_limit;
	float out_limit;
	float dynamic;
	float aim;
	float current;
	float error;
	float error_pre;
	float error_pre_pre;
	float error_sum;
	float k;
	float output;
	void (*init)(struct pid_struct *pid);
};
                                   
typedef struct pid_struct spid_struct;
void PID_position(spid_struct *pid);  
void PID_delta(spid_struct *pid);
void PID_init(spid_struct *pid);

#define pid_create(x,xP,xI,xD,xDynamic,xI_sp,xI_limit_data,xOut_limit_data) 		\
spid_struct x = {																\
	.p = xP,																			\
	.i = xI,																			\
	.d = xD,																			\
	.dynamic = xDynamic,   \
	.i_sp = xI_sp,																\
	.i_limit = xI_limit_data,											\
	.out_limit = xOut_limit_data,									\
	.aim = 0,																			\
	.current = 0,																	\
	.error = 0,																		\
	.error_pre = 0,																\
	.error_pre_pre = 0,														\
	.error_sum = 0,																\
	.output = 0,																	\
	.k = 0,																				\
	.init = PID_init,															\
};
#define pid_extern(x) extern spid_struct x

#ifdef __cplusplus
}
#endif
#endif
