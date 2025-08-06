/*
 * @Author: zzz
 * @Date: 2024-07-16 02:00:41
 * @LastEditors: zzz
 * @LastEditTime: 2024-07-16 22:51:10
 * @FilePath: \MDK-ARMd:\新建文件夹\比赛资料\TI-2024\F407_CAR1\myCode\moto.h
 * @Description: 
 * 
 * Copyright (c) 2024 by ${鸽急摆}, All Rights Reserved. 
 */
#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "stdint.h"




//三个步进的移动方向
extern int dir_x;
extern int dir_y;
extern int dir_z;

//三个步进的移动距离
extern int step_x;
extern int step_y;
extern int step_z;

//题目结算时 需清零
extern int step_total_x;	
extern int step_total_y;
extern int step_total_z;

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

float angle_jiaozhun(void);

float moving_average_filtre_x(float xn);
float moving_average_filtre_y(float yn);




void x_move(int move_step,int dir);
void y_move(int move_step,int dir);

#endif
