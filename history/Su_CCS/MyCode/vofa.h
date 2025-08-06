#ifndef __VOFA_H
#define __VOFA_H

#include "ti_msp_dl_config.h"

void VOFAFloat2Byte(float f, uint8_t byte[], int Lcnt);
void VOFATransmit(void);
void VOFATrail(uint8_t byte[], int Lcnt);

#endif

