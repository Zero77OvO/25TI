#include "my_common_headers.h"



//在这 可以写题的流程


int step=0;

//直接开锁
void topic_2(){

    if (topic_count == 0) {
        // 第一次执行时发送原点触发指令
        Emm_V5_Origin_Trigger_Return(&huart2);
        topic_count++;  // 增加计数，确保这部分只执行一次
    }
    else {
			delay_time++;
        if (delay_time > delay_control_time) {
            
            
            

              tracking_loop_true_mpu();
            

        }
    }

}






int topic_count = 0;

int delay_time = 0;

int delay_control_time = 40;

void topic_3_1() {
    
    
    if (topic_count == 0) {
        // 第一次执行时发送原点触发指令
        Emm_V5_Origin_Trigger_Return(&huart2);
        topic_count++;  // 增加计数，确保这部分只执行一次
    }
    else {
			delay_time++;
        if (delay_time > delay_control_time) {
            
            
            // 如果找到目标且有有效坐标
            if (flag_uart3_x == 1 && abs(length_x) < 250 && length_x != 0) {
                tracking_loop_true();
            }
            // 如果没找到目标且延迟时间在范围内
            else if (delay_time < 1000) {
               
                Emm_V50_Pos_Control(&huart3, 0, 15, 200);
            }
        }
    }
}




//右摆头
void topic_3_2(){
	
	
    if (topic_count == 0) {
        // 第一次执行时发送原点触发指令
        Emm_V5_Origin_Trigger_Return(&huart2);
        topic_count++;  // 增加计数，确保这部分只执行一次
    }
    else {
			delay_time++;
        if (delay_time > delay_control_time) {
            
            
            // 如果找到目标且有有效坐标
            if (flag_uart3_x == 1 && abs(length_x) < 250 && length_x != 0) {
                tracking_loop_true();
							
            }
            // 如果没找到目标且延迟时间在范围内
            else if (delay_time < 1500) {
              
                Emm_V50_Pos_Control(&huart3, 1, 15, 200);
            }
        }
    }	
}


void topic_4(){
	
	
    if (topic_count == 0) {
        // 第一次执行时发送原点触发指令
        Emm_V5_Origin_Trigger_Return(&huart2);
        topic_count++;  // 增加计数，确保这部分只执行一次
    }
    else {
			delay_time++;
        if (delay_time > delay_control_time) {
                tracking_loop_true_mpu();
        }
    }	
}




void reset_num(){



laser_x = 0, laser_y = 0;
tracking_active = 0;

move_x=0;
move_y=0;

total_error = 0;
flag_uart3_x=0;

choice_topic=98;
}



