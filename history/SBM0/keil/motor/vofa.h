#ifndef __VOFA_H
#define __VOFA_H

void vofa_send(void);
void UART0_Console_write(uint8_t *data, uint16_t size);

#define DATANUM_TX_4B 3 // 用户修改部分 
#define DATANUM_RX_4B 3 // 用户修改部分
#define DATANUM_TX_1B 0 // 用户修改部分
#define DATANUM_RX_1B 2 // 用户修改部分
#define USART_TX_LEN 3 + 4 * DATANUM_TX_4B + DATANUM_TX_1B // 用户无需更改
#define USART_RX_LEN 3 + 4 * DATANUM_RX_4B + DATANUM_RX_1B // 用户无需更改

void Float_to_Byte_lanya(float f, uint8_t byte[], int Lcnt);
void Int_to_Byte(int i, uint8_t byte[], int Lcnt);
void Short_to_Byte(short s, uint8_t byte[], int Lcnt);

void Bl_Send_Data(void);
void Bl_Rec_Data(void);

void uart1_bluetooth_init(void);
void uart3_bluetooth_init(void);

#endif
