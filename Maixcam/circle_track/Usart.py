from maix import time

from maix import app, uart,pinmap,gpio




class python_usart:
    
    move_flag=1
    # qipan_flag=0
    # qizi_flag=0  

    def __init__(self, Pin_1, Pin_2, Rx, Tx, bitrate,device):

        pinmap.set_pin_function(Pin_1, Rx)
        pinmap.set_pin_function(Pin_2, Tx) 

        
        self.device = device
        self.serial = uart.UART(self.device, bitrate)

        
        self.USART_REC_LEN = 200
        self.USART_RX_BUF = [0] * 100
        self.USART_RX_STA = 0
        self.USART_NewData = None
        self.RxState = 0

        
        # self.serial.write("hello 1\r\n".encode())
        # self.serial.write_str("hello 2\r\n") 
        
              
   

        # self.publish_oceancat(self.Send_topic,Send_message)
        
                     
    def usart_receive(self):
        

        data = self.serial.read()
        if data:
            # print("Received, type: {}, len: {}, data: {}".format(type(data), len(data), data))
            
            self.move_flag=1
            print(self.move_flag)
            
            # for byte in data:
            #     # print(hex(byte))
            #     if self.RxState == 0 and byte== 0x2c:
            #         self.USART_RX_BUF[self.USART_RX_STA]=byte
            #         self.RxState = 1			
                    
            #     elif self.RxState == 1 and byte== 0x12:
            #         self.USART_RX_STA+=1
            #         self.USART_RX_BUF[self.USART_RX_STA]=byte
            #         self.RxState = 2; 
            #         # print(hex(byte))

            #     elif self.RxState ==2:
            #         self.USART_RX_STA+=1
            #         self.USART_RX_BUF[self.USART_RX_STA]=byte
            #         if self.USART_RX_BUF[self.USART_RX_STA-1]== 0x5b: 
                        
            #             self.qipan_flag= self.USART_RX_BUF[self.USART_RX_STA-3]
            #             self.qizi_flag = self.USART_RX_BUF[self.USART_RX_STA-2]
                        
                        

                        
            #             self.RxState=3; 
            #             time.sleep_ms(10) 
                    
            #     elif self.RxState==3:
            #         self.USART_RX_STA=0
            #         self.USART_RX_BUF = [0] * 100
            #         self.RxState=0
                    






    

###############USART##################
###############USART##################
Usart0_Pin_1="A17"
Usart0_Pin_2 ="A16"
Usart0_Rx="UART0_RX" 
Usart0_Tx="UART0_TX"
Usart0_device="/dev/ttyS0"
bitrate=115200



Usart2_Pin_1="A29"
Usart2_Pin_2 ="A28"
Usart2_Rx="UART2_RX" 
Usart2_Tx="UART2_TX"
Usart2_device="/dev/ttyS2"
bitrate=115200


Usart3_Pin_1="P20"
Usart3_Pin_2 ="P19"
Usart3_Rx="UART3_RX" 
Usart3_Tx="UART3_TX"
Usart3_device="/dev/ttyS3"
bitrate=115200

# qipan_open_flag=python_usart.qipan_flag
# qizi_open_flag=python_usart.qizi_flag

Usart1=python_usart(Usart0_Pin_1, Usart0_Pin_2, Usart0_Rx, Usart0_Tx, bitrate,Usart0_device)

# Usart2=python_usart(Usart2_Pin_1, Usart2_Pin_2, Usart2_Rx, Usart2_Tx, bitrate,Usart2_device)

# Usart3=python_usart(Usart3_Pin_1, Usart3_Pin_2, Usart3_Rx, Usart3_Tx, bitrate,Usart3_device)
###############USART##################
###############USART##################