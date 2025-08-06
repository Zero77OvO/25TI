#include "my_common_headers.h"
#include "ti_msp_dl_config.h"
struct keys key[5] = {0};
//up:PE5   right:PE6    down:PE4   left:PE3   center:PE2
void key_button()
{

    key[0].key_sta = DL_GPIO_readPins(GPIOB, GPIO_Bottons_PIN_0_PIN); //center
    key[1].key_sta = DL_GPIO_readPins(GPIOB, GPIO_Bottons_PIN_1_PIN); //up
    key[2].key_sta = DL_GPIO_readPins(GPIOB, GPIO_Bottons_PIN_6_PIN); //down
    key[3].key_sta = DL_GPIO_readPins(GPIOB, GPIO_Bottons_PIN_7_PIN); //left
    key[4].key_sta = DL_GPIO_readPins(GPIOB, GPIO_Bottons_PIN_9_PIN); //right       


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

