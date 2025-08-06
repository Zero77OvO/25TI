/*
 * @Author: WSY
 * @Date: 2023-06-10 09:18:39
 * @LastEditors: zzz
 * @LastEditTime: 2023-11-20 00:27:58
 * @FilePath: \MDK-ARMc:\Users\Canoe\Desktop\SYao\Core\Inc\IMU_FLITER.h
 * @Description: ...
 * 日落飞景秀长河,天地壮我行色
 * Copyright (c) 2023 by WSY, All Rights Reserved.
 */
#ifndef __IMU_FLITER_H
#define __IMU_FLITER_H

#include "mpu6050.h"

extern float speed, speed1, speed2, gx0, gy0, gz0, Trans[3];

extern short aacx, aacy, aacz;    // 加速度计
extern short gyrox, gyroy, gyroz; // 角速度计

void IMU_AHRSupdate_noMagnetic(float gx, float gy, float gz, float ax, float ay, float az);
float invSqrt(float x);
void Angle_get(void);

void IMUFliter(void);
void GetImuMsg(void);
#endif
