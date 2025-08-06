#include "ti_msp_dl_config.h"

#include "my_common_headers.h"


int t = 0;
int main(void)
{
    SYSCFG_DL_init();
        //ADC init
    NVIC_EnableIRQ(ADC_CCD_INST_INT_IRQN);
    oled_init();
    uart_init();    
    timer_init();        
    exti_init();   
    motor_init();
    int ccd = 0;
//    delay_ms(50);	
    while (1)    
    {   

//        t++;
//        if(t<1000)
//    motor_b(1000);


//        break_b();
            delay_ms(50);
//        printf("left_count:%d\r\n",left_count);  
//        printf("count_turn:%d\r\n",count_turn); 
////        
//        printf("outer_state:%d\r\n",current_state); 
//        printf("inner_state:%d\r\n",turn_sub_stage);       
//        printf("encoder_a:%d\r\n",encoder_a);
//        printf("encoder_b:%d\r\n",encoder_b);    
//        
//        printf("encoder_temp_a:%d\r\n",encoder_temp_a);
//        printf("encoder_temp_b:%d\r\n",encoder_temp_b); 
//        
//        printf("speed_a:%f\r\n",speed_a);
//        printf("speed_b:%f\r\n",speed_b);  
        
//        if(start == 1)
//        {
//            Get_CCD_Value();
//            Find_CCD_Zhongzhi();
//            my_func1();               
//        }
//        else 
//        {
//            write_6_8_number(0,1,start);
//            write_6_8_number(0,2,choice);
//            delay_ms(20);
//        }
        
//        if(ccd == 1)
//        {
//            Get_CCD_Value();
//            Find_CCD_Zhongzhi();
//            trace_line_ccd(800,800);
//        }
       

        if(key[3].single_flag) 
        {
            choice++;
            key[3].single_flag = 0;
        }

        if(key[4].single_flag)
        {
            choice--;
            key[4].single_flag = 0;
        }
        
        if(key[0].single_flag)
        {
            start = 1;
            key[0].single_flag = 0;
        }
//        if(key[2].single_flag)
//        {
//            ccd = 1;
//            key[2].single_flag = 0;
//        }

    }
}
