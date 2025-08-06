#ifndef MOTOR
#define MOTOR

#include "pid.h"
void motor_init(void);
void motor_a(int pwm);
void motor_b(int pwm);
void break_b(void);
void speed_pwm(float target_velo);
void forward(void);

float moving_average_filtre(float x);
void turnleft(void);
pid_extern(speed_pid);

#endif