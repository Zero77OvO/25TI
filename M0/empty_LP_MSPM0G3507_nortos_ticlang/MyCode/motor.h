#ifndef MOTOR
#define MOTOR

#include "pid.h"
void motor_init(void);
void motor_a(int pwm);
void motor_b(int pwm);
void speed_pwm(float target_velo);

pid_extern(speed_pid);

#endif