#include "dht11.h"

// ????
static void DHT11_IO_OUT(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = DHT11_GPIO_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_GPIO_PORT,&GPIO_InitStruct);
}

// ?????????? ????(??????!)
static void DHT11_IO_IN(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = DHT11_GPIO_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU; // ? ????,????
    GPIO_Init(DHT11_GPIO_PORT,&GPIO_InitStruct);
}

// ????
static void DHT11_RST(void)
{
    DHT11_IO_OUT();
    DHT11_GPIO_PORT->BRR = DHT11_GPIO_PIN; // ??
    delay_ms(25);
    DHT11_GPIO_PORT->BSRR = DHT11_GPIO_PIN; // ??
    delay_us(40);
}

// ????
static u8 DHT11_Check(void)
{
    u8 retry = 0;
    DHT11_IO_IN();

    while(DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN && retry < 200)
    {
        retry++;
        delay_us(1);
    }
    if(retry >= 200) return 1;

    retry = 0;
    while(!(DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN) && retry < 200)
    {
        retry++;
        delay_us(1);
    }
    if(retry >= 200) return 1;

    return 0;
}

// ???
static u8 DHT11_ReadBit(void)
{
    u8 retry = 0;
    while(DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN && retry < 100)
    {
        retry++;
        delay_us(1);
    }

    retry = 0;
    while(!(DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN) && retry < 100)
    {
        retry++;
        delay_us(1);
    }

    delay_us(45);
    return (DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN) ? 1 : 0;
}

// ????
static u8 DHT11_ReadByte(void)
{
    u8 i, dat = 0;
    for(i=0; i<8; i++)
    {
        dat <<= 1;
        dat |= DHT11_ReadBit();
    }
    return dat;
}

// ???
void DHT11_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    RCC_APB2PeriphClockCmd(DHT11_GPIO_CLK, ENABLE);

    DHT11_IO_OUT();
    DHT11_GPIO_PORT->BSRR = DHT11_GPIO_PIN;
    DHT11_RST();
}

// ?????
u8 DHT11_ReadData(u8 *temp, u8 *humi)
{
    u8 buf[5];
    u8 i;

    DHT11_RST();
    if(DHT11_Check() == 0)
    {
        for(i=0; i<5; i++)
        {
            buf[i] = DHT11_ReadByte();
        }

        if((buf[0] + buf[1] + buf[2] + buf[3]) == buf[4])
        {
            *humi = buf[0];
            *temp = buf[2];
            return 1;
        }
    }
    return 0;
}