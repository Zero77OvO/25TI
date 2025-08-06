/*
 * @Author: WSY
 * @Date: 2023-05-23 17:56:36
 * @LastEditors: WSY
 * @LastEditTime: 2023-06-10 10:29:14
 * @FilePath: \MPU6050Demo2\Core\Inc\mpuiic.h
 * @Description: ...
 * 日落飞景秀长河,天地壮我行色
 * Copyright (c) 2023 by WSY, All Rights Reserved.
 */
#ifndef __MPUIIC_H
#define __MPUIIC_H
#include "main.h"

#define MPU_SDA_IN() {GPIOB -> MODER&=~(3<<(7*2));GPIOB -> MODER|=0<<7*2;}
#define MPU_SDA_OUT() {GPIOB -> MODER&=~(3<<(7*2));GPIOB -> MODER|=1<<7*2;}
// IO操作函数
// #define MPU_IIC_SCL PBout(10)                             // SCL
// #define MPU_IIC_SDA PBout(11)                             // SDA
#define MPU_READ_SDA HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_7) // 输入SDA
//void MPU_SDA_IN(void);
//void MPU_SDA_OUT(void); 
// IIC所有操作函数
void MPU_IIC_Delay(void);                // MPU IIC延时函数
void MPU_IIC_Init(void);                 // 初始化IIC的IO口
void MPU_IIC_Start(void);                // 发送IIC开始信号
void MPU_IIC_Stop(void);                 // 发送IIC停止信号
void MPU_IIC_Send_Byte(uint8_t txd);          // IIC发送一个字节
uint8_t MPU_IIC_Read_Byte(unsigned char ack); // IIC读取一个字节
uint8_t MPU_IIC_Wait_Ack(void);               // IIC等待ACK信号
void MPU_IIC_Ack(void);                  // IIC发送ACK信号
void MPU_IIC_NAck(void);                 // IIC不发送ACK信号

void IMPU_IC_Write_One_Byte(uint8_t daddr, uint8_t addr, uint8_t data);
uint8_t MPU_IIC_Read_One_Byte(uint8_t daddr, uint8_t addr);
#endif
