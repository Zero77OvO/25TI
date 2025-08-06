/*
 * @Author: zzz
 * @Date: 2025-07-24 19:28:48
 * @LastEditors: zzz
 * @LastEditTime: 2025-07-28 16:56:21
 * @FilePath: \MDK-ARMc:\Users\Canoe\Desktop\F407_v1.0.0\Core\my_code\moto.h
 * @Description: 
 * 
 * Copyright (c) 2025 by ${鸽急摆}, All Rights Reserved. 
 */
#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "stdint.h"

extern int initialized_line;

// pid_extern(pos_pid);
pid_extern(speed_pid);
// pid_extern(angle_pid);
// pid_extern(rho_pid);

void motor_init(void);

void speed_pwm(void);
// void pos_pwm(uint32_t aim_position);
void angle_pwm(void);
void Set_PWM_left(int motor_left);
void Set_PWM_right(int motor_right);


void draw_point(int mode);


float angle_jiaozhun(void);

float moving_average_filtre_x(float xn);
float moving_average_filtre_y(float yn);

void point_to_point(int target_x, int target_y);
    
void Emm_V50_Pos_Control(UART_HandleTypeDef *huart, uint8_t dir, uint32_t vel, uint32_t dushu);
void Emm_V50_stop(UART_HandleTypeDef *huart);
void Emm_V5_Origin_Set_O(UART_HandleTypeDef *huart);
void Emm_V5_Origin_Trigger_Return(UART_HandleTypeDef *huart);

// 定义边的枚举
typedef enum {
    TOP_EDGE,    // 上边: 从(0.5, 0.5)到(-0.5, 0.5)
    LEFT_EDGE,   // 左边: 从(-0.5, 0.5)到(-0.5, -0.5)
    BOTTOM_EDGE, // 下边: 从(-0.5, -0.5)到(0.5, -0.5)
    RIGHT_EDGE   // 右边: 从(0.5, -0.5)到(0.5, 0.5)
} EdgeType;

extern EdgeType currentEdge;  
float calculatePTZAngularVelocity(EdgeType edge); 



#endif
