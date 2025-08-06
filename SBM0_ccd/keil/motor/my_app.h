/*
 * @Author: zzz
 * @Date: 2024-07-14 12:33:06
 * @LastEditors: zzz
 * @LastEditTime: 2024-07-14 13:26:28
 * @FilePath: \empty\myCode\my_app.h
 * @Description:—
 * 
 * Copyright (c) 2024 by ${鸽急摆}, All Rights Reserved. 
 */
#ifndef __MY_APP_H
#define __MY_APP_H


extern uint8_t initialize;
extern uint8_t seg;

extern int encoder_temp_b;
extern int encoder_temp_a;

extern int times, choice, start;

void my_func1(void);
void left_turn_90deg(void);

extern uint32_t count_turn;

typedef enum {
    TURN_STAGE_STOP,          // 阶段1：停车等待
    TURN_STAGE_MOVE_FORWARD,  // 阶段2：前进离开黑线
    TURN_STAGE_TURNING        // 阶段3：执行左转
} TurnSubStage;

extern TurnSubStage turn_sub_stage;  // 关键：声明变量

#endif