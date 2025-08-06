#ifndef __ENCODER_H_
#define __ENCODER_H_

#define M1_Encoder_Ti1 GPIO_Encoders_M1_B3_TI1_PIN
#define M1_Encoder_Ti2 GPIO_Encoders_M1_B2_TI2_PIN

#define M2_Encoder_Ti1 GPIO_Encoders_M2_B0_TI1_PIN
#define M2_Encoder_Ti2 GPIO_Encoders_M2_B1_TI2_PIN

void exti_init(void);
void Speed_Get(void);
extern uint32_t encoder_a, encoder_b;
extern volatile float speed_a, speed_b;

#endif
