// #include "my_common_headers.h"

// void Read_Encoder_A(void)
// {
//     int Encoder_TIM;
//     Encoder_TIM = TIM2->CNT; // 读取计数
//     if (Encoder_TIM > 0xefff)
//         Encoder_TIM = Encoder_TIM - 0xffff; // 转化计数值为有方向的值，大于0正转，小于0反转。
//                                             // TIM4->CNT范围为0-0xffff，初值为0。
//     encoder_a_sum += Encoder_TIM;
//     TIM2->CNT = 0; // 读取完后计数清零
// }

// void Read_Encoder_B(void)
// {
//     int Encoder_TIM;
//     Encoder_TIM = TIM3->CNT; // 读取计数
//     if (Encoder_TIM > 0xefff)
//         Encoder_TIM = Encoder_TIM - 0xffff; // 转化计数值为有方向的值，大于0正转，小于0反转。
//                                             // TIM4->CNT范围为0-0xffff，初值为0。


//     encoder_b_sum -= Encoder_TIM;
//     TIM3->CNT = 0; // 读取完后计数清零
// }

// void Speed_a_Get(void)
// {
//     static int encoder_pre = 0;

//     Read_Encoder_A();
//     speed_a = (float)(encoder_a_sum - encoder_pre + 5) * 10;
//     encoder_pre = encoder_a_sum;
// }

// void Speed_b_Get(void)
// {
//     static int encoder_pre = 0;

//     Read_Encoder_B();

//     speed_b = (float)(encoder_b_sum - encoder_pre) / (4 * 13 * 20u) * 100 * 60;
//     encoder_pre = encoder_b_sum;
// }

// void Speed_Get(void)
// {
//     Speed_a_Get();
//     Speed_b_Get();
// }

