/*
 * @Author: zzz
 * @Date: 2024-07-13 18:06:26
 * @LastEditors: zzz
 * @LastEditTime: 2025-07-19 10:12:40
 * @FilePath: \MDK-ARMd:\新建文件夹\比赛资料\TI-2025\F407_CAR\Core\my_code\uart.c
 * @Description:
 *
 * Copyright (c) 2024 by ${鸽急摆}, All Rights Reserved.
 */

#include "my_common_headers.h"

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
    uint8_t dat;
    if (huart == &huart2)          //vofa
    {
        vofa_rx_buff = uart2_RxBuf;
        if (vofa_rx_cnt >= VOFA_RXSIZE - 1)
        {
            vofa_rx_cnt = 0;
        }
        else
        {
            dat = vofa_rx_buff;
            shujv[vofa_I++] = dat;
            int i = 0;
            if (dat == 0x0A)
            {
                int is_negative = 0;
                if (shujv[2] == '-') // 检查负号
                {
                    is_negative = 1;
                    i = 3; // 跳过负号
                }
                else
                {
                    i = 2;
                }

                for (; i < vofa_I; i++)
                {
                    if (shujv[i] == 0x2E)
                        break;
                }
                if (i != vofa_I)
                {
                    int j;
                    for (vofa_i = is_negative ? 3 : 2, vofa_float = 0; vofa_i < i; vofa_i++)
                        vofa_float = 10 * vofa_float + (shujv[vofa_i] - '0');

                    for (j = vofa_i + 1; j <= vofa_I - 2; j++)
                        vofa_float += (shujv[j] - '0') * 0.1;
                }
                else if (i == vofa_I)
                {
                    for (vofa_i = is_negative ? 3 : 2, vofa_float = 0; vofa_i < vofa_I - 1; vofa_i++)
                        vofa_float = 10 * vofa_float + (shujv[vofa_i] - '0');
                }

                if (is_negative)
                {
                    vofa_float = -vofa_float;
                }

                vofa_I = 0;
                if (shujv[1] == 0x3A)
                {
                    switch (shujv[0])
                    {
                        // 在此添加接收变量
                        // case 'f':
                        //     p = (int)vofa_float;
                        //     break;
                        
                       case 'p':
                           speed_pid.p = vofa_float;
                           break;
                       case 'i':
                           speed_pid.i = vofa_float;
                           break;
                       case 'd':
                           speed_pid.d = vofa_float;
                           break;
                       }
                }
                vofa_rx_cnt = 0;
            }
        }
        HAL_UART_Receive_IT(&huart2, (uint8_t *)&uart2_RxBuf, 1); // 再开启接收中断
    }
    
    
//    static int step = 0;
//    static int i = 0;
//    if (huart == &huart1)
//    {
//        openmv_rx = uart2_RxBuf;

//        if (openmv_rx == 0xF9 && step == 0) // 将接收到的数据进行判断，正确则存入数组
//            step++;
//        else if (openmv_rx == 0xF8 && step == 1)
//        {
//            step++;
//            i = 0;
//        }
//        else if (step == 2) // 帧头判断成功进入
//        {
//            if (openmv_rx != 0xF7) // 如果不为帧尾进行数据处理
//            {

//                if (i < 4) // 小于3位时正常处理
//                    OPENMV_RXDATA_BUF[i++] = openmv_rx;
//                else if (i >= 4) // 大于3位说明数据异常 退出接收
//                    step = 0;
//            }
//            else if (openmv_rx == 0xF7 && g_recive_state == 1) // 帧尾 接收状态
//            {
////                if (g_can_uart_pwm)
////                {
////                    g_openmv_pwm = (int)(OPENMV_RXDATA_BUF[0] - 30) * 10;
////                    g_red_sum = (int)OPENMV_RXDATA_BUF[1];
////                    g_black_sum = (int)OPENMV_RXDATA_BUF[2];
////                    g_shape = (int)OPENMV_RXDATA_BUF[3];
////                }
//                step = 0;
//            }
//            else if (openmv_rx == 0xF7 && g_recive_state == 0) // 帧尾 拒绝接收状态
//                step = 0;
//        }
//        HAL_UART_Receive_IT(&huart2, (uint8_t *)&uart2_RxBuf, 1); // 再开启接收中断
//    }
}

int fputc(int ch, FILE *f) // 串口重定向
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
    return ch;
}
