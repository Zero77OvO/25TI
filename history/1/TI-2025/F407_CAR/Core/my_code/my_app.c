#include "my_common_headers.h"

uint8_t uart1_RxBuf = 0, uart2_RxBuf = 0;
int encoder_a_sum = 0, encoder_b_sum = 0;

int aim_speed_a, aim_speed_b;

volatile float speed_a = 0;
volatile float speed_b = 0;
// 1 push  2 right 3 left 4 down 5 up
void main_menu(void)
{
    if(key[3].single_flag)
    {
        aim_speed_a += 50;
        key[3].single_flag = 0;
    }

    if(key[4].single_flag)
    {
        aim_speed_a -= 50;
        key[4].single_flag = 0;
    }

}


