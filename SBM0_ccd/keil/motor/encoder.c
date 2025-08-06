#include "ti_msp_dl_config.h"

#include "my_common_headers.h"

uint32_t encoder_a = 0;
uint32_t encoder_b = 0;
uint32_t M1_Enter_Is = 0;
uint32_t M2_Enter_Is = 0;

volatile float speed_a = 0, speed_b = 0;


void Speed_a_Get(void)
{ 
    static int encoder_pre = 0;

    speed_a = (float)(encoder_a - encoder_pre) / (4 * 13 * 20u) * 100 * 60 * 5;
    encoder_pre = encoder_a;
}

void Speed_b_Get(void)
{
    static int encoder_pre = 0;

    speed_b = (float)(encoder_b - encoder_pre) / (4 * 13 * 20u) * 100 * 60 * 5;
    encoder_pre = encoder_b;
}

void Speed_Get(void)
{
    Speed_a_Get();
    Speed_b_Get();
}

// 通用编码器处理函数
void process_encoder(uint32_t ti1_pin, uint32_t ti2_pin, uint32_t* encoder) {
    uint32_t pin_state = DL_GPIO_readPins(GPIOB, ti1_pin);
    uint32_t other_pin_state = DL_GPIO_readPins(GPIOB, ti2_pin);
    
    if (pin_state == ti1_pin)    // 上升沿
    {
        if (other_pin_state == ti2_pin) {
            (*encoder)++;
        } else {
            (*encoder)--;
        }
    } 
    
    if(pin_state == ti2_pin)  // 下降沿
    { 
        if (other_pin_state == ti1_pin) {
            (*encoder)--;
        } else {
            (*encoder)++;
        }
    }
}


//四倍频
void GROUP1_IRQHandler(void)
{
	
	switch(DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1))
	{
		case DL_INTERRUPT_GROUP1_IIDX_GPIOB:
		{
			M1_Enter_Is = DL_GPIO_getEnabledInterruptStatus(GPIOB, M1_Encoder_Ti1 | M1_Encoder_Ti2);
			M2_Enter_Is = DL_GPIO_getEnabledInterruptStatus(GPIOB, M2_Encoder_Ti1 | M2_Encoder_Ti2);
            if ((M1_Enter_Is) == M1_Encoder_Ti1) 
            {
                M1_Enter_Is = 0;
                process_encoder(M1_Encoder_Ti1, M1_Encoder_Ti2, &encoder_a);
            } 
            else if ((M2_Enter_Is) == M2_Encoder_Ti2) 
            {
                M2_Enter_Is = 0;
                process_encoder(M2_Encoder_Ti2, M2_Encoder_Ti1, &encoder_b);
            }
        }break;
		
		default:break;
	}
	M1_Enter_Is = 0;
	M2_Enter_Is = 0;
	
	DL_GPIO_clearInterruptStatus(GPIOB,M1_Encoder_Ti1 | M1_Encoder_Ti2 | M2_Encoder_Ti1 | M2_Encoder_Ti2);

    
}

void exti_init(void)
{
	NVIC_EnableIRQ(GPIOB_INT_IRQn);
}
