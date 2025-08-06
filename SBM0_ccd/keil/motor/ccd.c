#include "ti_msp_dl_config.h"
#include <stdlib.h>

#include "my_common_headers.h"


void TSL_CLK(int state);  // 0=低电平, 1=高电平
void TSL_SI(int state);   // 0=低电平, 1=高电平
//GPIO引脚
void TSL_CLK(int state)
{
    if (state) {
        DL_GPIO_setPins(GPIOA, GPIO_CCD_CCD_CLK_PIN);
    } else {
        DL_GPIO_clearPins(GPIOA, GPIO_CCD_CCD_CLK_PIN);
    }
}

void TSL_SI(int state)
{
    if (state) {
        DL_GPIO_setPins(GPIOA, GPIO_CCD_CCD_SI_PIN);
    } else {
        DL_GPIO_clearPins(GPIOA, GPIO_CCD_CCD_SI_PIN);
    }
}


bool gCheckADC;
//读取ADC的数据
unsigned int adc_getValue(void)
{
    unsigned int gAdcResult = 0;
    
    //软件触发ADC开始转换
    DL_ADC12_startConversion(ADC_CCD_INST);
    //如果当前状态为正在转换中则等待转换结束
    while (false == gCheckADC) {
        __WFE();
    }
    //获取数据
    gAdcResult = DL_ADC12_getMemResult(ADC_CCD_INST, ADC_CCD_ADCMEM_ADC_CH0);
    
    //清除标志位
    gCheckADC = false;

    return gAdcResult;
}

//ADC中断服务函数
void ADC_CCD_INST_IRQHandler(void)
{
    //查询并清除ADC中断
    switch (DL_ADC12_getPendingInterrupt(ADC_CCD_INST)) 
    {
        //检查是否完成数据采集
        case DL_ADC12_IIDX_MEM0_RESULT_LOADED:
                        gCheckADC = true;//将标志位置1
                        break;
        default:
                        break;
    }
}

uint16_t CCD_Value[128] = {0};
int CCD_Yuzhi;
int fl_CCD_Zhongzhi;
float CCD_Zhongzhi;

void delay_us1(unsigned int us)
{
  int i=0;
	unsigned int num;
	num=us;
	for(i=num;i>0;i--)
	   __asm__("nop");
}

void Get_CCD_Value(void)
{
    TSL_CLK(1); delay_us1(5);    // TSL_CLK=1;
    TSL_SI(0);                  // TSL_SI=0;  
    delay_us1(10);

    TSL_CLK(0); delay_us1(5);    // TSL_CLK=0;  
    TSL_SI(1);                  // TSL_SI=1;
    delay_us1(30);

    TSL_CLK(1); delay_us1(5);    // TSL_CLK=1; 
    TSL_SI(1);                  // TSL_SI=1;
    delay_us1(10);

    TSL_CLK(1); delay_us1(5);    // TSL_CLK=1; 
    TSL_SI(0);                  // TSL_SI=0; 
    delay_us1(10);
    
    TSL_CLK(0);                 // TSL_CLK=0;  
    delay_us1(100);
   
    for(int i=0; i<128; i++)        // 读取128个像素点电压值
    { 
        TSL_CLK(0);             // TSL_CLK=0;

        delay_us1(50);          // 调节曝光时间
        
        CCD_Value[i] = (adc_getValue()) >> 4; // 右移4位压缩数据范围       
        
        TSL_CLK(1);             // TSL_CLK=1;
        delay_us1(20);
    }
}

void Find_CCD_Zhongzhi(void)
{
    static int i, j, Left, Right;
    //		static int Last_CCD_Zhongzhi;
    static int value1_max, value1_min;

    value1_max = CCD_Value[5]; // 动态阈值算法，读取最大和最小值
    value1_min = CCD_Value[5]; // 最小值
    for (i = 15; i < 113; i++)
    {
        if (value1_max <= CCD_Value[i])
            value1_max = CCD_Value[i];
        if (value1_min >= CCD_Value[i])
            value1_min = CCD_Value[i];
    }
    CCD_Yuzhi = (value1_max + value1_min) / 2; // 计算出本次中线提取的阈值
    for (i = 15; i < 113; i++)                  // 寻找左边跳变沿
    {
        if (CCD_Value[i] > CCD_Yuzhi && CCD_Value[i + 1] > CCD_Yuzhi && CCD_Value[i + 2] > CCD_Yuzhi && \
            CCD_Value[i + 3] < CCD_Yuzhi && CCD_Value[i + 4] < CCD_Yuzhi && CCD_Value[i + 5] < CCD_Yuzhi)
        {
            Left = i;
            break;
        }
    }
    for (j = 113; j > 15; j--) // 寻找右边跳变沿
    {
        if (CCD_Value[j] < CCD_Yuzhi && CCD_Value[j + 1] < CCD_Yuzhi && CCD_Value[j + 2] < CCD_Yuzhi && \
            CCD_Value[j + 3] > CCD_Yuzhi && CCD_Value[j + 4] > CCD_Yuzhi && CCD_Value[j + 5] > CCD_Yuzhi)
        {
            Right = j;
            break;
        }
    }
    CCD_Zhongzhi = (Right + Left) / 2; // 计算中线位置
    //	if(myabs(CCD_Zhongzhi-Last_CCD_Zhongzhi)>90)   //计算中线的偏差，如果太大
    //	CCD_Zhongzhi=Last_CCD_Zhongzhi;    //则取上一次的值
    //	Last_CCD_Zhongzhi=CCD_Zhongzhi;  //保存上一次的偏差
//    SpeedControl(CCD_Zhongzhi);
}

pid_create(CCD,
    -4, 
    0,
    -2.2,
    0, 
    0, 
    0, 
    400);   // 巡线
void trace_line_ccd(int speed_a, int speed_b)
{                                         
    CCD.current = CCD_Zhongzhi;
    CCD.aim = 52;
    PID_delta(&CCD);

    motor_a(speed_a - CCD.output);
    motor_b(speed_b + CCD.output);    
}
