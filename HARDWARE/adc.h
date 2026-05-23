#ifndef __ADC_H
#define __ADC_H

#include "sys.h"

void ADCx_Init(void);
u16 ADC_GetValue(u8 ch);

#endif