#include "bh1750.h"
#include "delay.h"

#define BH1750_ADDR 0x46

void BH1750_Init(void)
{
	I2C_Start();
	I2C_SendByte(BH1750_ADDR);
	I2C_WaitAck();
	I2C_SendByte(0x01);
	I2C_WaitAck();
	I2C_Stop();
}

float BH1750_ReadLight(void)
{
	u16 dat;
	I2C_Start();
	I2C_SendByte(BH1750_ADDR);
	I2C_WaitAck();
	I2C_SendByte(0x20);
	I2C_WaitAck();
	I2C_Stop();
	
	delay_ms(180);
	
	I2C_Start();
	I2C_SendByte(BH1750_ADDR|1);
	I2C_WaitAck();
	dat=I2C_ReadByte();
	dat<<=8;
	dat|=I2C_ReadByte();
	I2C_Stop();
	
	return (float)dat/1.2;
}