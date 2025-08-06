/*
 * @Author: zzz
 * @Date: 2024-07-13 18:06:26
 * @LastEditors: zzz
 * @LastEditTime: 2024-07-21 20:04:10
 * @FilePath: \empty_huidu\myCode\uart.c
 * @Description:
 *
 * Copyright (c) 2024 by ${鸽急摆}, All Rights Reserved.
 */
#include "ti_msp_dl_config.h"
// #include <empty_huidu/ti_msp_dl_config.h>

#include "my_common_headers.h"
void uart_init(void)
{
    // 串口0初始化
    NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
//    DL_DMA_enableChannel(DMA, DMA_CH0_CHAN_ID);
    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);

//    NVIC_ClearPendingIRQ(UART_2_INST_INT_IRQN);
//    NVIC_EnableIRQ(UART_2_INST_INT_IRQN);
//    printf("UART_0 init OK!\r\n");
}
//int fputc(int c, FILE* stream)
//{
//    DL_UART_Main_transmitDataBlocking(UART_0_INST, c);
//    return c;
//}
// 
//int fputs(const char* restrict s, FILE* restrict stream)
//{
//    uint16_t i, len;
//    len = strlen(s);
//    for(i=0; i<len; i++)
//    {
//        DL_UART_Main_transmitDataBlocking(UART_0_INST, s[i]);
//    }
//    return len;
//}
