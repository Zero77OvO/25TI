/*
 * @Author: zzz
 * @Date: 2024-07-16 02:00:41
 * @LastEditors: zzz
 * @LastEditTime: 2024-07-16 02:28:37
 * @FilePath: \MDK-ARMd:\新建文件夹\比赛资料\TI-2024\F407_CAR1\myCode\uart.h
 * @Description: 
 * 
 * Copyright (c) 2024 by ${鸽急摆}, All Rights Reserved. 
 */
#ifndef __UART_H
#define __UART_H


#define USART6_REC_LEN_1  200
extern uint8_t USART6_RX_BUF_1[USART6_REC_LEN_1];
extern uint16_t USART6_RX_STA_1;
extern uint8_t USART6_NewData;
extern uint8_t RxState6_1 ;



#define USART3_REC_LEN  200
extern uint8_t  USART3_RX_BUF[USART3_REC_LEN];
extern uint16_t USART3_RX_STA;
extern uint8_t USART3_NewData;
extern uint8_t RxState3; 

#define USART1_REC_LEN  200
extern uint8_t  USART1_RX_BUF[USART1_REC_LEN];
extern uint16_t USART1_RX_STA;
extern uint8_t USART1_NewData;
extern uint8_t RxState1; 


extern uint8_t uart1_RxBuf, uart2_RxBuf;

extern uint8_t uart3_receive[4];


extern int received_x1, received_y1;
extern int received_x2, received_y2;

extern int x1 ;
extern int y1 ;
extern int length_x ;

void vofa_send(void);

#endif
