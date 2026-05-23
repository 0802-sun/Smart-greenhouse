#ifndef __BH1750_H
#define __BH1750_H

#include "stm32f10x.h"
#include "i2c.h"

void BH1750_Init(void);
float BH1750_ReadLight(void);

#endif