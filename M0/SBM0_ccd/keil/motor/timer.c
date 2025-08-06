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

void timer_init(void)
{
    NVIC_EnableIRQ(PIT_FOR_CUSTOM_INST_INT_IRQN);
    DL_TimerG_startCounter(PIT_FOR_CUSTOM_INST); //定时器中断启用
}
int angle_times = 0;
int rounds = 0;
void PIT_FOR_CUSTOM_INST_IRQHandler(void)
{
	static int count1 = 0;
	static int count2 = 0;  
	
	
    switch( DL_TimerG_getPendingInterrupt(PIT_FOR_CUSTOM_INST) )
    {
        case DL_TIMER_IIDX_LOAD:
            

        read_grayscale_sensors();
        switch (current_state) {
            
            case STATE_NORMAL_TRACING:                  // 正常巡线

//                trace_line_grey((int)speed_pid.output, (int)speed_pid.output);
                trace_line_grey(800, 750 );

            
                if (left_count >= 3)     // 检查转向条件（left_count >=3 时触发左转）
                {
                    current_state = STATE_TURNING_LEFT;
                    // 进入转弯状态时，初始化子阶段和计数器
                    turn_sub_stage = TURN_STAGE_STOP;
                    count_turn = 0;
                    left_turn_complete = 0;
                }
                break;
            
            case STATE_TURNING_LEFT:
                // 执行左转90°
                 left_turn_90deg(); 
            
                // 转向完成后切换状态
                if (left_turn_complete) 
                {
                    current_state = STATE_NORMAL_TRACING;  // 恢复巡线
										angle_times++;
										if(angle_times == 4)
										{
											rounds++;
										}
										if(rounds == choice)
										{
											current_state = STATE_MISSION_COMPLETE;
										}
                    left_count = 0;  // 清零计数，避免重复触发
                }
                break;
            
						case STATE_TURNING_LEFT:
								break;
            default:
                break;
        }
            

//            trace_line_grey(700, 700);
//            motor_a((int)speed_pid.output);
//            motor_b((int)speed_pid.output);           
			count1++;
		    if(count1 >= 10)//50ms
			{					 				 
                count1 = 0;
                Speed_Get();
                if(current_state == STATE_NORMAL_TRACING)
                {
//                    Speed_Get();
                    speed_pwm(1000);                 
                }
                else 
                {
                    PID_init(&speed_pid);
                    
                }

			}
            
//            
//            
//            

//			count2++;
//            if(count2 < 1000)
//                trace_line_grey(1000,1000);
//            else 
//            {
//                motor_a(0);
//                break_b();            
//            }

//		    if(count2 >= 20)//100hz
//			{					 				 
//                count2 = 0;
//                
//                key_button();
//			}            
            break;
			
        default:
            break;
    }
}
