#ifndef __I2C_H
#define __I2C_H

#include "stm32f10x.h"

void Soft_I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
u8 I2C_WaitAck(void);
void I2C_SendByte(u8 byte);
u8 I2C_ReadByte(void);

#endif