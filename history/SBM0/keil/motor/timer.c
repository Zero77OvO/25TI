/*
 * @Author: zzz
 * @Date: 2024-07-13 18:06:26
 * @LastEditors: zzz
 * @LastEditTime: 2024-07-21 21:11:52
 * @FilePath: \empty_huidu\myCode\timer.c
 * @Description:
 * 
 * Copyright (c) 2024 by ${鸽急摆}, All Rights Reserved. 
 */
#include "ti_msp_dl_config.h"

#include "my_common_headers.h"
int counter_a=0;
int counter_b=0;
int speed_a=0;
int speed_b=0;

void timer_init(void)
{
    NVIC_EnableIRQ(PIT_FOR_CUSTOM_INST_INT_IRQN);
    DL_TimerG_startCounter(PIT_FOR_CUSTOM_INST); //定时器中断启用
}
void PIT_FOR_CUSTOM_INST_IRQHandler(void)
{
	static int count = 0;
	
    switch( DL_TimerG_getPendingInterrupt(PIT_FOR_CUSTOM_INST) )
    {
        case DL_TIMER_IIDX_LOAD:
            
        
        
        
		    //IMU pose calculate task(every 5ms)
			count++;
		    if(count >= 5)//200hz
			{					 				 
                count = 0;
                speed_a = encoder1_num - counter_a;
                speed_b = encoder2_num - counter_b;
                counter_a = encoder1_num;
                counter_b = encoder2_num;
//                        speed_pwm(3000);
			}

            
            break;
			
        default:
            break;
    }
}

