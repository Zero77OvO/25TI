#ifndef __TIMER_H
#define __TIMER_H



extern int choice_topic;


extern uint8_t g_can_turn, g_can_rho;
void timer_init(void);
void HAL_Delay_us(uint16_t us);

#endif
