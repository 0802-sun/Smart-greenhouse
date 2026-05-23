#include "i2c.h"
#include "delay.h"

#define I2C_SCL_PIN GPIO_Pin_6
#define I2C_SDA_PIN GPIO_Pin_7
#define I2C_GPIO_PORT GPIOB
#define I2C_GPIO_CLK RCC_APB2Periph_GPIOB

void Soft_I2C_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    RCC_APB2PeriphClockCmd(I2C_GPIO_CLK,ENABLE);
    
    GPIO_InitStruct.GPIO_Pin=I2C_SCL_PIN|I2C_SDA_PIN;
    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(I2C_GPIO_PORT,&GPIO_InitStruct);
    
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN|I2C_SDA_PIN);
}

void I2C_SDA_IN(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin=I2C_SDA_PIN;
    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
    GPIO_Init(I2C_GPIO_PORT,&GPIO_InitStruct);
}

void I2C_SDA_OUT(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin=I2C_SDA_PIN;
    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(I2C_GPIO_PORT,&GPIO_InitStruct);
}

void I2C_Start(void)
{
    I2C_SDA_OUT();
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    delay_us(4);
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    delay_us(4);
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
}

void I2C_Stop(void)
{
    I2C_SDA_OUT();
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    delay_us(4);
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    delay_us(4);
}

u8 I2C_WaitAck(void)
{
    u8 err=0;
    I2C_SDA_IN();
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    delay_us(1);
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    delay_us(1);
    if(GPIO_ReadInputDataBit(I2C_GPIO_PORT,I2C_SDA_PIN)) err=1;
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    return err;
}

void I2C_SendByte(u8 byte)
{
    u8 i;
    I2C_SDA_OUT();
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    for(i=0;i<8;i++)
    {
        if(byte&0x80) GPIO_SetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
        else GPIO_ResetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
        byte<<=1;
        delay_us(2);
        GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
        delay_us(2);
        GPIO_ResetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
        delay_us(2);
    }
}

u8 I2C_ReadByte(void)
{
    u8 i,receive=0;
    I2C_SDA_IN();
    for(i=0;i<8;i++ )
    {
        receive<<=1;
        GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
        delay_us(2);
        if(GPIO_ReadInputDataBit(I2C_GPIO_PORT,I2C_SDA_PIN))receive++;
        GPIO_ResetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
        delay_us(2);
    }
    return receive;
}