#include "my_common_headers.h"

struct keys key[5] = {0};                           
// 1 push  2 up 3 down 4 left 5 right
void key_button()
{

    key[0].key_sta = HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_2);
    key[1].key_sta = HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_5);
    key[2].key_sta = HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_4);
    key[3].key_sta = HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_3);
    key[4].key_sta = HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_6);


    for (int i = 0; i < 5; i++)
    {
        switch (key[i].judge_sta)
        {
            case 0:
            {
                if (key[i].key_sta == 0)
                {
                    key[i].judge_sta = 1;
                    key[i].key_time = 0;                 
                }
            }
            break;

            case 1:
            {
                if (key[i].key_sta == 0)
                    key[i].judge_sta = 2;
                else
                    key[i].judge_sta = 0;
            }
            break;

            case 2:
            {
                if (key[i].key_sta == 1)
                {
                    key[i].judge_sta = 0;
                    if (key[i].key_time < 70)
                        key[i].single_flag = 1;
                    else 
                        key[i].long_flag = 1;
                }
                else
                    key[i].key_time++;
            }
            break;
        }
    }

}

