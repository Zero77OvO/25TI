#include "ti_msp_dl_config.h"

#include "my_common_headers.h"

int main(void)
{
    SYSCFG_DL_init();

    oled_init();
    uart_init();    
    timer_init();        
    EXTI_Init();   
    motor_init();
    
//    delay_ms(50);	
		
    while (1) 
    {
        display_6_8_number(0,1,speed_a);
        display_6_8_number(0,2,speed_b);
        display_6_8_number(0,3,speed_pid.p);
  

//		motor_a(3000);
//		motor_b(3000);
//        speed_pwm(3000);
//        delay_ms(10);
        vofa_send();

    }
}













// #include "ti_msp_dl_config.h"
// #include "my_headfile.h"


// uint8_t status;
// float pitch=0,roll=0,yaw=0;

// int main(void)
// {
// 	board_init();
// 	SYSCFG_DL_init();
// 	MPU6050_Init();

// 	OLED_Init();
// 	OLED_CLS();

//     Timer_A1_init();
//     Timer_A2_init();

//     uart0_init();
    
//     EXTI_Init();
//     uint8_t ret = 1;
          
   

    

//     while(mpu_dmp_init())
//     {
//         printf("dmp error\r\n");
//         Delay_ms(200);
//     }
//     printf("Initialization Data Succeed \r\n");

//     while(1) 
//     {   status = mpu_dmp_get_data(&pitch,&roll,&yaw);
        
//         // if( status == 0 )
//         // { 
//         //     printf("pitch =%d\r\n", (int)pitch);
//         //     printf("roll =%d\r\n", (int)roll);
//         //     printf("yaw =%d\r\n\r\n", (int)yaw);
//         // }
//         // Delay_ms(20);

//         OLED_ShowNum(0, 0, theta, 2,16, 0);OLED_ShowNum(50, 0, high_rho, 3,16, 0);                                                    
//         OLED_ShowNum(0, 2, speed_out_LF, 6,16, 0);OLED_ShowNum(50, 2, low_rho, 3,16, 0);
//         OLED_ShowNum(0, 4, encoder1_num, 6,16, 0);
//         OLED_ShowNum(0, 6, encoder2_num, 6,16, 0);
//         if(yaw>=0){OLED_ShowNum(80, 0, yaw, 6,16, 0);}
//         else{OLED_ShowNum(80, 0, -yaw, 6,16, 0);}

//         // motor_set_L(speed_out_LF);    
//         // motor_set_R(speed_out_rt);
//         // motor_set_L(2000);

        


//         VOFATransmit();
//     }
   
// }

