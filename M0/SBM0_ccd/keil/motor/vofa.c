//#include "ti_msp_dl_config.h"
//// #include <empty_huidu/ti_msp_dl_config.h>

//#include "my_common_headers.h"

//typedef union
//{
//  float fdata;
//  int idata;
//  short sdata;
//  uint32_t ldata;
//} LongType;

//void Float_to_Byte(float f, unsigned char byte[])
//{
//	LongType fl;
//	fl.fdata = f;
//	byte[0] = (unsigned char)fl.ldata;
//	byte[1] = (unsigned char)(fl.ldata >> 8);
//	byte[2] = (unsigned char)(fl.ldata >> 16);
//	byte[3] = (unsigned char)(fl.ldata >> 24);
//}

//void vofa_data(float f)
//{
//	unsigned char byte[4] = {0};

//	Float_to_Byte(f, byte);

//    for(int i = 0; i < 4; i++)
//        DL_UART_Main_transmitDataBlocking(UART_0_INST,byte[i]);
////    UART0_Console_write(byte, 4);
////    delay_ms(1);
//}

//void vofa_tail(void)
//{
//	unsigned char byte[4] = {0x00, 0x00, 0x80, 0x7f};

//    for(int i = 0; i < 4; i++)
//        DL_UART_Main_transmitDataBlocking(UART_0_INST,byte[i]);
////    UART0_Console_write(byte, 4);
////    delay_ms(1);
//}

///*
//*用户无需修改
//*/
//#define VOFA_RXSIZE 256		  
//uint8_t vofa_rx_cnt = 0;			 
//uint8_t vofa_rx_buff;			  
//unsigned char shujv[12];
//int vofa_i = 0, vofa_I = 0;
//float vofa_float;

//volatile bool gConsoleTxDMATransmitted = false;
//volatile bool gConsoleTxTransmitted = false;

///*
//*用户增添变量区
//*/
//float p;
//           
////发送数据
//void vofa_send(void)			
//{
//    //在此处添加发送变量	

//    vofa_data(1234);
//    
//    vofa_data(speed_pid.current);
//    vofa_data(speed_pid.error);

//    vofa_tail();
//}


////接收数据
//void UART_0_INST_IRQHandler(void)
//{
//    uint8_t dat;
//    switch (DL_UART_Main_getPendingInterrupt(UART_0_INST))
//    {
//        case DL_UART_MAIN_IIDX_RX:
//            vofa_rx_buff = DL_UART_Main_receiveData(UART_0_INST);
//            if (vofa_rx_cnt >= VOFA_RXSIZE - 1)
//            {
//                vofa_rx_cnt = 0;
//            }
//            else
//            {
//                dat = vofa_rx_buff;
//                shujv[vofa_I++] = dat;
//                int i = 0;
//                if (dat == 0x0A)
//                {
//                    int is_negative = 0;
//                    if (shujv[2] == '-') // 检查负号
//                    {
//                        is_negative = 1;
//                        i = 3; // 跳过负号
//                    }
//                    else
//                    {
//                        i = 2;
//                    }

//                    for (; i < vofa_I; i++)
//                    {
//                        if (shujv[i] == 0x2E)
//                            break;
//                    }
//                    if (i != vofa_I)
//                    {
//                        int j;
//                        for (vofa_i = is_negative ? 3 : 2, vofa_float = 0; vofa_i < i; vofa_i++)
//                            vofa_float = 10 * vofa_float + (shujv[vofa_i] - '0');

//                        for (j = vofa_i + 1; j <= vofa_I - 2; j++)
//                            vofa_float += (shujv[j] - '0') * 0.1;
//                    }
//                    else if (i == vofa_I)
//                    {
//                        for (vofa_i = is_negative ? 3 : 2, vofa_float = 0; vofa_i < vofa_I - 1; vofa_i++)
//                            vofa_float = 10 * vofa_float + (shujv[vofa_i] - '0');
//                    }

//                    if (is_negative)
//                    {
//                        vofa_float = -vofa_float;
//                    }

//                    vofa_I = 0;
//                    if (shujv[1] == 0x3A)
//                    {
//                        switch (shujv[0])
//                        {
//                        // 在此添加接收变量
//                        case 'p':
//                            speed_pid.p = vofa_float;
//                            break;
//                        }
//                    }
//                    vofa_rx_cnt = 0;
//                }
//            }

//            break;

//        //串口发送完成
//        case DL_UART_MAIN_IIDX_EOT_DONE:
//            gConsoleTxTransmitted = true;
//            break;
//        //DMA搬运完成
//        case DL_UART_MAIN_IIDX_DMA_DONE_TX:
//            gConsoleTxDMATransmitted = true;
//            break;
//        default:
//            break;

//    }
//}

//void UART0_Console_write(uint8_t *data, uint16_t size)
//{
//    
//    
//    //当串口发送完毕后，才可再次发送
//    if(gConsoleTxTransmitted)
//    {
//        //设置源地址
//        DL_DMA_setSrcAddr(DMA, DMA_CH0_CHAN_ID, (uint32_t)(data));
//    
//        //设置目标地址
//        DL_DMA_setDestAddr(DMA, DMA_CH0_CHAN_ID, (uint32_t)(&UART_0_INST->TXDATA));
//    
//        //设置要搬运的字节数
//        DL_DMA_setTransferSize(DMA, DMA_CH0_CHAN_ID, size);
//    
//        //使能DMA通道
//        DL_DMA_enableChannel(DMA, DMA_CH0_CHAN_ID);
//    
//        gConsoleTxTransmitted    = false;
//        gConsoleTxDMATransmitted = false;
//    }
//}


/////**
//// * @description: 数制转换
//// * @return {*}
//// */
//// 
////uint8_t gEchoData = 0;


////void uart1_bluetooth_init(void)
////{
////	NVIC_ClearPendingIRQ(UART1_INT_IRQn);
////	NVIC_EnableIRQ(UART1_INT_IRQn);
////}


////void uart3_bluetooth_init(void)
////{
////	NVIC_ClearPendingIRQ(UART3_INT_IRQn);
////	NVIC_EnableIRQ(UART3_INT_IRQn);
////}

//// 
////typedef union
////{
////  float fdata;
////  int idata;
////  short sdata;
////  uint32_t ldata;
////} LongType;

////void Float_to_Byte_lanya(float f, uint8_t byte[], int Lcnt)
////{
////  Lcnt = Lcnt * 4 - 3;
////  LongType f1;
////  f1.fdata = f;
////  byte[Lcnt] = (uint8_t)f1.ldata;
////  byte[Lcnt + 1] = (uint8_t)(f1.ldata >> 8);
////  byte[Lcnt + 2] = (uint8_t)(f1.ldata >> 16);
////  byte[Lcnt + 3] = (uint8_t)(f1.ldata >> 24);
////}

////void Int_to_Byte(int i, uint8_t byte[], int Lcnt)
////{
////  Lcnt = Lcnt * 4 - 3;
////  LongType i1;
////  i1.idata = i;
////  byte[Lcnt] = (uint8_t)i1.idata;
////  byte[Lcnt + 1] = (uint8_t)(i1.idata >> 8);
////  byte[Lcnt + 2] = (uint8_t)(i1.idata >> 16);
////  byte[Lcnt + 3] = (uint8_t)(i1.idata >> 24);
////}

////void Short_to_Byte(short s, uint8_t byte[], int Lcnt)
////{
////  Lcnt = Lcnt * 4 - 3;
////  LongType s1;
////  s1.sdata = s;
////  byte[Lcnt] = (uint8_t)s1.sdata;
////  byte[Lcnt + 1] = (uint8_t)(s1.sdata >> 8);
////}

/////**
//// * @description: 蓝牙接收函数
//// * @param 需放在主函数中应用，用户自行修改接收内容
//// * @param char占1byte，short占2byte，int/float占4byte，后三种在使用时需数制转换
//// * @param 注意数据占位
//// * @return {*}
//// */
////uint8_t USART_TX_BUF[USART_TX_LEN];     // 数据包缓存区
////uint8_t USART_RX_BUF[USART_RX_LEN];     // 数据包缓存区     USART_RX_BUF
////uint8_t AAA = 0;

////void Bl_Rec_Data()   
////{
////  uint8_t err = 0;
////  if ((__HAL_UART_GET_FLAG(&huart1, UART_FLAG_RXNE) != RESET)) // 接收中断)
////  {
////    HAL_UART_Receive(&huart1, USART_RX_BUF, USART_RX_LEN, 200);            // 读取串口接收的数据
////    if (USART_RX_BUF[0] == 0xa5 && USART_RX_BUF[USART_RX_LEN - 1] == 0x5a) // 检查帧头帧尾
////    {
////      // 检查校验和
////      for (uint8_t i = 1; i < USART_RX_LEN - 2; i++)
////        err += (uint8_t)USART_RX_BUF[i] & 0xff;
////      if (err != USART_RX_BUF[USART_RX_LEN - 2]) // 返回错误 数据无效
////        memset(USART_RX_BUF, 0, USART_RX_LEN);

////      rc.mode = USART_RX_BUF[1]; // 将buff中的字节数据转换成指定类型
////      AAA = USART_RX_BUF[2]; // 将buff中的字节数据转换成指定类型
////      rc.speed = *((uint16_t *)(&USART_RX_BUF[3]));
////      rc.dir = *((int16_t *)(&USART_RX_BUF[7]));
////      rc.speedf = *((int16_t *)(&USART_RX_BUF[11]));
////    }
////  }
////}




////#define RX_BUFFER_SIZE 32   //4*3+2
////uint8_t bt_buffer[RX_BUFFER_SIZE];
////uint16_t bt_index = 0;
////uint8_t stop_flag = 0,JianSu_flag = 0;
////float abc;

////void UART_3_INST_IRQHandler(void)
////{
////	switch (DL_UART_Main_getPendingInterrupt(UART3)) 
////	{
////		case DL_UART_MAIN_IIDX_RX:
////		{
////			uint8_t blue_rx = DL_UART_Main_receiveData(UART3);
////			
////				if (bt_index < RX_BUFFER_SIZE - 1)
////        {
////            bt_buffer[bt_index++] = blue_rx;
////            uint8_t err = 0;
////            if (bt_buffer[0] == 0xa5 && bt_buffer[bt_index - 1] == 0x5a) // 检查帧头帧尾
////            {
////                // 检查校验和
////                for (uint8_t i = 1; i < bt_index - 2; i++)
////                    err += bt_buffer[i];
////                if (err == bt_buffer[bt_index - 2]) // 校验通过
////                {
////                    // 填充rc结构体
////                    stop_flag = bt_buffer[1];
////                    JianSu_flag = bt_buffer[2];
////                    abc = *((int16_t *)(&bt_buffer[3]));
////                    abc = *((int16_t *)(&bt_buffer[7]));
////                    abc = *((int16_t *)(&bt_buffer[11]));


////                }
////                memset(bt_buffer, 0, bt_index);
////                bt_index = 0;
////            }
////        }
////        else
////        {
////            bt_index = 0; // 防止缓冲区溢出
////        }
////			
////			
////		
////		}
////		
////				break;
////		default:
////				break;
////  }
////	
////}
/////**
//// * @description: 蓝牙发送函数
//// * @param 需放在中断中应用,用户自行修改传输内容
//// * @param 自行添加数制转换，仅支持float和int类型 
//// * @param 单字节变量可直接发送，注意在数组中的位置  
//// * @return {*}
//// */
////void Bl_Send_Data()
////{
////  uint8_t err = 0;
////  USART_TX_BUF[0] = 0XA5;
////  USART_TX_BUF[USART_TX_LEN - 1] = 0X5A;

////  // 用户修改部分
//////  Float_to_Byte(x, USART_TX_BUF, 1);
//////  Float_to_Byte(y, USART_TX_BUF, 2);
//////    USART_TX_BUF[1] = AAA;
//////    USART_TX_BUF[2] = AAA;
//////		Int_to_Byte(g_distance, USART_TX_BUF, 3);
//////		Float_to_Byte_lanya(speed_a, USART_TX_BUF, 1);
//////		Float_to_Byte_lanya(speed_b, USART_TX_BUF, 2);	
//////		Float_to_Byte_lanya(Trans[2], USART_TX_BUF, 3);	
////  // 计算校验和
////  for (uint8_t i = 1; i < USART_TX_LEN - 2; i++)
////    err += (uint8_t)USART_TX_BUF[i];
////  USART_TX_BUF[USART_TX_LEN - 2] = (uint8_t)(err & 0xff);
////	
////	for(int i = 0;i<15;i++)
////	{
////		DL_UART_Main_transmitDataBlocking(UART_3_INST, USART_TX_BUF[i]);
////	}
//////  HAL_UART_Transmit(&huart1, USART_TX_BUF, USART_TX_LEN, 100);
////}

