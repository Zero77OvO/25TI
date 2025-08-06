#include "my_common_headers.h"


#define USART6_REC_LEN_1  200
uint8_t USART6_RX_BUF_1[USART6_REC_LEN_1];
uint16_t USART6_RX_STA_1=0;
uint8_t USART6_NewData;
uint8_t RxState6_1 = 0;

#define USART3_REC_LEN  200
uint8_t  USART3_RX_BUF[USART3_REC_LEN];
uint16_t USART3_RX_STA;
uint8_t USART3_NewData;
uint8_t RxState3;

#define USART1_REC_LEN  200
uint8_t  USART1_RX_BUF[USART1_REC_LEN];
uint16_t USART1_RX_STA;
uint8_t USART1_NewData;
uint8_t RxState1;

uint8_t uart1_RxBuf = 0;
uint8_t uart2_RxBuf = 0;
int encoder_a_sum = 0, encoder_b_sum = 0;



int received_x1 = 0, received_y1 = 0;
int received_x2 = 0, received_y2 = 0;

typedef union
{
    float fdata;
    int idata;
    short sdata;
    uint32_t ldata;
} LongType;

void Float_to_Byte(float f, unsigned char byte[])
{
    LongType fl;
    fl.fdata = f;
    byte[0] = (unsigned char)fl.ldata;
    byte[1] = (unsigned char)(fl.ldata >> 8);
    byte[2] = (unsigned char)(fl.ldata >> 16);
    byte[3] = (unsigned char)(fl.ldata >> 24);
}

void vofa_data(float f)
{
    unsigned char byte[4] = {0};

    Float_to_Byte(f, byte);

    HAL_UART_Transmit_DMA(&huart2, (uint8_t *)byte, sizeof(byte));
    HAL_Delay(1);
}

void vofa_tail(void)
{
    unsigned char byte[4] = {0x00, 0x00, 0x80, 0x7f};

    HAL_UART_Transmit_DMA(&huart2, (uint8_t *)byte, sizeof(byte));
    HAL_Delay(1);
}

/*
 *用户无需修改
 */
#define VOFA_RXSIZE 256
uint8_t vofa_rx_cnt = 0;
uint8_t vofa_rx_buff;
unsigned char shujv[12];
int vofa_i = 0, vofa_I = 0;
float vofa_float;

/*
 *用户增添变量区
 */
extern int p;
// extern float last_angle;
// 发送数据





int x1 ;
int y1 ;

float fx, fy;

KalmanFilter kf;
uint8_t kalman_initialized = 0;


void vofa_send(void)
{
    // 在此处添加发送变量
    vofa_data(Trans[0]);     //pitch
    vofa_data(Trans[1]);     //row
    vofa_data(Trans[2]);     //yaw
    vofa_tail();
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    // uint8_t dat;
    
    // if (huart == &huart6)
	// {
		

	//     flag_uart6_y = 1;

    //     // if(RxState6_1 ==0&&USART6_NewData==0x01){
	// 	// 		USART6_RX_BUF_1[USART6_RX_STA_1]=USART6_NewData; 
	// 	// 		RxState6_1 = 1;  
	// 	// 						}

	// 	// 		else if(RxState6_1 ==1&&USART6_NewData==0xFD){ 
	// 	// 		USART6_RX_BUF_1[USART6_RX_STA_1++]=USART6_NewData;
	// 	// 		RxState6_1 = 2;
	// 	// 		}

	// 	// 		else if(RxState6_1 ==2){
	// 	// 		USART6_RX_BUF_1[USART6_RX_STA_1++]=USART6_NewData;
	// 	// 		if(USART6_RX_BUF_1[USART6_RX_STA_1-1]== 0x6B){
					
    //     //             flag_uart6_y = 1;

	// 	// 				RxState6_1=3; 
	// 	// 				}
	// 	// 		}

	// 	// 		else if(RxState6_1==3){
	// 	// 				USART6_RX_STA_1=0;
	// 	// 				memset(USART6_RX_BUF_1,0,sizeof(USART6_RX_BUF_1));
	// 	// 				RxState6_1=0;
	// 	// 		}
	// 	// 		if(USART6_RX_STA_1>(USART6_REC_LEN_1-1)){
	// 	// 				USART6_RX_STA_1=0;
	// 	// 					memset(USART6_RX_BUF_1,0,sizeof(USART6_RX_BUF_1));
	// 	// 						RxState6_1=0;
	// 				// }

    //      HAL_UART_Receive_IT(&huart6, (uint8_t *)&USART6_NewData, 1); // 再开启接收中断       
	// }
//piid  增量 用卡尔曼

	if (huart == &huart6)
	{  
        



		flag_uart3_x = 1;//找到框了

        init_tracking_system();
        if(RxState3 ==0&&USART3_NewData==0x01){
				USART3_RX_BUF[USART3_RX_STA]=USART3_NewData; 
				RxState3 = 1;  
								}

				else if(RxState3 ==1&&USART3_NewData==0xFD){ 
				USART3_RX_BUF[USART3_RX_STA++]=USART3_NewData;
				RxState3 = 2;
				}

				else if(RxState3 ==2){
				USART3_RX_BUF[USART3_RX_STA++]=USART3_NewData;
				if(USART3_RX_BUF[USART3_RX_STA-1]== 0x6B){
					
                   
                    x1 = (USART3_RX_BUF[USART3_RX_STA-5] << 8) | USART3_RX_BUF[USART3_RX_STA-4];
                    y1 = (USART3_RX_BUF[USART3_RX_STA-3] << 8) | USART3_RX_BUF[USART3_RX_STA-2];

                    

                    // if (kalman_initialized == 0) {
                    //     kalman_init(&kf, x1, y1);
                    //     kalman_initialized = 1;
                    // }

                    // // 执行卡尔曼滤波
                    // kalman_predict(&kf);
                    // kalman_update(&kf, x1, y1);

                    
                    // kalman_get_xy(&kf, &fx, &fy);

                    // // 使用滤波后位置
                    // update_laser_position((int)fx, (int)fy);

                    update_laser_position((int)x1, (int)y1);
						RxState3=3; 
						}
				}

				else if(RxState3==3){
						USART3_RX_STA=0;
						memset(USART3_RX_BUF,0,sizeof(USART3_RX_BUF));
						RxState3=0;
				}
				if(USART3_RX_STA>(USART3_REC_LEN-1)){
						USART3_RX_STA=0;
							memset(USART3_RX_BUF,0,sizeof(USART3_RX_BUF));
								RxState3=0;
					}

        HAL_UART_Receive_IT(&huart6, (uint8_t *)&USART3_NewData, 1);  

	}
    
    
    //  if (huart == &huart1)          //vofa
    //  {
    //      vofa_rx_buff = uart1_RxBuf;
    //      if (vofa_rx_cnt >= VOFA_RXSIZE - 1)
    //      {
    //          vofa_rx_cnt = 0;
    //      }
    //      else
    //      {
    //          dat = vofa_rx_buff;
    //          shujv[vofa_I++] = dat;
    //          int i = 0;
    //          if (dat == 0x0A)
    //          {
    //              int is_negative = 0;
    //              if (shujv[2] == '-') // 检查负号
    //              {
    //                  is_negative = 1;
    //                  i = 3; // 跳过负号
    //              }
    //              else
    //              {
    //                  i = 2;
    //              }

    //              for (; i < vofa_I; i++)
    //              {
    //                  if (shujv[i] == 0x2E)
    //                      break;
    //              }
    //              if (i != vofa_I)
    //              {
    //                  int j;
    //                  for (vofa_i = is_negative ? 3 : 2, vofa_float = 0; vofa_i < i; vofa_i++)
    //                      vofa_float = 10 * vofa_float + (shujv[vofa_i] - '0');

    //                  for (j = vofa_i + 1; j <= vofa_I - 2; j++)
    //                      vofa_float += (shujv[j] - '0') * 0.1;
    //              }
    //              else if (i == vofa_I)
    //              {
    //                  for (vofa_i = is_negative ? 3 : 2, vofa_float = 0; vofa_i < vofa_I - 1; vofa_i++)
    //                      vofa_float = 10 * vofa_float + (shujv[vofa_i] - '0');
    //              }

    //              if (is_negative)
    //              {
    //                  vofa_float = -vofa_float;
    //              }

    //              vofa_I = 0;
    //              if (shujv[1] == 0x3A)
    //              {
    //                  switch (shujv[0])
    //                  {
    //                      // 在此添加接收变量
    //                      // case 'f':
    //                      //     p = (int)vofa_float;
    //                      //     break;
                                                               
    //                     case 'x':
    //                         temp_target1_x = vofa_float;
    //                         break;
    //                     case 'y':
    //                         temp_target1_y = vofa_float;
    //                         break;
    //                     case 'X':
    //                         temp_target2_x = vofa_float;
    //                     case 'Y':
    //                         temp_target2_y = vofa_float;
    //                         break;
    //                     }
    //              }
    //              vofa_rx_cnt = 0;
    //          }
    //      }
    //      HAL_UART_Receive_IT(&huart1, (uint8_t *)&uart2_RxBuf, 1); // 再开启接收中断
    //  }



    // if (huart == &huart1)         
    // {


    //     if(RxState1 ==0&&USART1_NewData==0x2B){//帧头1验证
	// 			USART1_RX_BUF[USART1_RX_STA]=USART1_NewData; 
	// 			RxState1 = 1;  
	// 							}

	// 			else if(RxState1 ==1&&USART1_NewData==0xDD){ //帧头2验证
	// 			USART1_RX_BUF[USART1_RX_STA++]=USART1_NewData;
	// 			RxState1 = 2;
	// 			}

	// 			else if(RxState1 ==2){
	// 			USART1_RX_BUF[USART1_RX_STA++]=USART1_NewData;

	// 			if(USART1_RX_BUF[USART1_RX_STA-1]== 0x25){//帧尾验证
					

    //                     //在此处补充
    //                 received_x1 = (USART1_RX_BUF[2] << 8) | USART1_RX_BUF[3]; // x1_high + x1_low
    //                 received_y1 = (USART1_RX_BUF[4] << 8) | USART1_RX_BUF[5]; // y1_high + y1_low
                    
    //                 // 解析第二组坐标 (x2,y2)
    //                 received_x2 = (USART1_RX_BUF[6] << 8) | USART1_RX_BUF[7]; // x2_high + x2_low
    //                 received_y2 = (USART1_RX_BUF[8] << 8) | USART1_RX_BUF[9]; // y2_high + y2_low                  

	// 				RxState1=3; 
	// 				}


	// 			}

	// 			else if(RxState1==3){
	// 					USART1_RX_STA=0;
	// 					memset(USART1_RX_BUF,0,sizeof(USART1_RX_BUF));
	// 					RxState1=0;
	// 			}
	// 			if(USART1_RX_STA>(USART1_REC_LEN-1)){
	// 					USART1_RX_STA=0;
	// 						memset(USART1_RX_BUF,0,sizeof(USART1_RX_BUF));
	// 							RxState1=0;
	// 				}

    //         HAL_UART_Receive_IT(&huart1, (uint8_t *)&USART1_NewData, 1);

    // }




}

int fputc(int ch, FILE *f) // 串口重定向
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
    return ch;
}
