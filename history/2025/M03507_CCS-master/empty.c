#include "ti_msp_dl_config.h"

#include "my_common_headers.h"

int main(void)
{
    SYSCFG_DL_init();
    delay_ms(10);	
	
    oled_init();
	  delay_ms(10);
	
    uart_init(); 
    delay_ms(10);	
	
    timer_init(); 
    delay_ms(10);	
	
    EXTI_Init(); 
    delay_ms(10);
	
    motor_init();
    delay_ms(10);	
		
	

	
    while (1) 
        
   
    {
        display_6_8_number(0,1,speed_a);
        display_6_8_number(0,2,speed_b);
			  display_6_8_number(0,3,t);
//        display_6_8_number(0,3,speed_pid.p);
  

//		motor_a(5000);
//		motor_b(5000);
//        speed_pwm(3000);
        delay_ms(10);
			
		    	t++;
				if(t>=200){			vofa_send();t=0;
					
				}
//        DL_UART_Main_transmitDataBlocking(UART_0_INST,111);

		
    }
}
