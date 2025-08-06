/*
 * @Author: zzz
 * @Date: 2024-07-16 02:00:41
 * @LastEditors: zzz
 * @LastEditTime: 2024-07-17 17:49:34
 * @FilePath: \MDK-ARMd:\新建文件夹\比赛资料\TI-2024\F407_CAR1\myCode\my_app.h
 * @Description: 
 * 
 * Copyright (c) 2024 by ${鸽急摆}, All Rights Reserved. 
 */
#ifndef __MY_APP_H
#define __MY_APP_H

extern uint8_t uart1_RxBuf, uart2_RxBuf;
extern int encoder_a_sum, encoder_b_sum, aim_speed_a, aim_speed_b;

extern volatile float speed_a, speed_b;
void main_menu(void);
#endif
