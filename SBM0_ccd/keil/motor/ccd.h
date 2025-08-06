#ifndef __CCD_H__
#define __CCD_H__

#include "pid.h"

pid_extern(CCD);
extern uint16_t CCD_Value[128];
extern int CCD_Yuzhi, fl_CCD_Zhongzhi;
extern float CCD_Zhongzhi;
void Get_CCD_Value(void);
void Find_CCD_Zhongzhi(void);
void trace_line_ccd(int speed_a, int speed_b);
//void MotorOutput(int CCD_Zhongzhi);
#endif
