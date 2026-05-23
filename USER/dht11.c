#include "dht11.h"

#define DHT11_PIN GPIO_Pin_0
#define DHT11_PORT GPIOA

void DHT11_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitStruct.GPIO_Pin=DHT11_PIN;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(DHT11_PORT,&GPIO_InitStruct);
	GPIO_SetBits(DHT11_PORT,DHT11_PIN);
}

u8 DHT11_ReadByte(void)
{
	u8 i,dat=0;
	for(i=0;i<8;i++)
	{
		while(GPIO_ReadInputDataBit(DHT11_PORT,DHT11_PIN)==0);
		delay_us(40);
		dat<<=1;
		if(GPIO_ReadInputDataBit(DHT11_PORT,DHT11_PIN)) dat|=1;
		while(GPIO_ReadInputDataBit(DHT11_PORT,DHT11_PIN)==1);
	}
	return dat;
}

u8 DHT11_ReadData(u8 *temp,u8 *humi)
{
	u8 buf[5];
	GPIO_ResetBits(DHT11_PORT,DHT11_PIN);
	delay_ms(18);
	GPIO_SetBits(DHT11_PORT,DHT11_PIN);
	delay_us(40);
	
	if(GPIO_ReadInputDataBit(DHT11_PORT,DHT11_PIN)==0)
	{
		while(GPIO_ReadInputDataBit(DHT11_PORT,DHT11_PIN)==0);
		while(GPIO_ReadInputDataBit(DHT11_PORT,DHT11_PIN)==1);
		
		buf[0]=DHT11_ReadByte();
		buf[1]=DHT11_ReadByte();
		buf[2]=DHT11_ReadByte();
		buf[3]=DHT11_ReadByte();
		buf[4]=DHT11_ReadByte();
		
		if(buf[0]+buf[1]+buf[2]+buf[3]==buf[4])
		{
			*humi=buf[0];
			*temp=buf[2];
			return 1;
		}
	}
	return 0;
}