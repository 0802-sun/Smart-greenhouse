#ifndef __DHT11_H
#define __DHT11_H

#include "sys.h"
#include "delay.h"

#define DHT11_GPIO_PORT    GPIOA
#define DHT11_GPIO_PIN     GPIO_Pin_0
#define DHT11_GPIO_CLK     RCC_APB2Periph_GPIOA

void DHT11_Init(void);
u8 DHT11_ReadData(u8 *temp,u8 *humi);

#endif