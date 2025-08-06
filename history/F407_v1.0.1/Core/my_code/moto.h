#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "stdint.h"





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

void Emm_V50_Pos_Control(UART_HandleTypeDef *huart, uint8_t dir, uint32_t vel, uint32_t dushu);
void Emm_V50_stop(UART_HandleTypeDef *huart);
void Emm_V5_Origin_Set_O(UART_HandleTypeDef *huart);
void Emm_V5_Origin_Trigger_Return(UART_HandleTypeDef *huart);



#endif
