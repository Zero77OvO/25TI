/*
 * @Author: zzz
 * @Date: 2024-07-14 17:08:03
 * @LastEditors: zzz
 * @LastEditTime: 2024-07-14 21:17:49
 * @FilePath: \empty_灰度\myCode\my_app.c
 * @Description: 
 * 
 * Copyright (c) 2024 by ${鸽急摆}, All Rights Reserved. 
 */
#include "ti_msp_dl_config.h"
#include <stdlib.h>

#include "my_common_headers.h"

// 全局变量（或状态结构体成员）
TurnSubStage turn_sub_stage = TURN_STAGE_STOP;  // 初始子阶段
uint32_t count_turn = 0;  // 转弯阶段专用计数器（避免与其他计数冲突）

#define BLACK 1   // 检测到黑线
#define WHITE 0   // 检测到白线（离开黑线）
         
uint8_t initialize = 0;
uint8_t seg = 0;
int times = 0, choice = 0, start = 0;

#define DGJ 200
#define MOVE_ERR 10
int encoder_temp_b;
int encoder_temp_a;

int bias_a, bias_b = 0;

// 90度左转函数（分阶段实现）
void left_turn_90deg(void) {
    left_turn_complete = 0;  // 重置完成标志  

    switch (turn_sub_stage) {
        // 阶段1：停车等待（count_turn <=500，根据主循环周期调整）
        case TURN_STAGE_STOP:
//            count_turn++;
//            motor_a(0);
//            motor_b(0);  // 停车
//            if (count_turn > 10) {  // 停车时间到
//                count_turn = 0;  // 重置计数器
//                turn_sub_stage = TURN_STAGE_MOVE_FORWARD;  // 进入下一阶段
//            }
            turn_sub_stage = TURN_STAGE_MOVE_FORWARD;  // 进入下一阶段
            break;

        // 阶段2：前进一小段，直到所有传感器离开黑线（全为WHITE=0）
        case TURN_STAGE_MOVE_FORWARD:
            if(!initialize)
            {
               encoder_temp_b = encoder_b;
               encoder_temp_a = encoder_a;
               initialize = 1; 
            }
            
            bias_a = DGJ - (encoder_a - encoder_temp_a);
            motor_a(600);  
            motor_b(600);
            if(fabs((float)bias_a) < MOVE_ERR)
            {
               turn_sub_stage = TURN_STAGE_TURNING; 
            }
            break;

        // 阶段3：执行左转，直到中间传感器回到黑线（3和4为BLACK=1）
        case TURN_STAGE_TURNING:
            initialize = 0;
            // 原地左转
            motor_a(300); 
            motor_b(-1050);   

            // 检查转弯结束条件：中间两个传感器回到黑线
            if (grey_state_1[3] == BLACK && grey_state_1[4] == BLACK) {
                motor_a(0);
                motor_b(0);  // 停止转弯
                left_turn_complete = 1;  // 标记完成
                turn_sub_stage = TURN_STAGE_STOP;  // 重置子阶段（下次用）
                count_turn = 0;
            }
            break;
    }
}
