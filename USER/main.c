//#include "sys.h"
#include "delay.h"
#include "dht11.h"
#include "oled.h"
#include "stdio.h"
#include "usart.h"
#include "adc.h"
#include "string.h"

u8 temp, humi;
u16 light_val;
u16 soil_val;
u16 rain_val;
u16 water_val;
char buf[60];
char water_level[60	];
u8 alarm;

void Check_Water_Level(u16 val)
{
    if(val > 3000) strcpy(water_level,"H ");
    else if(val>1500) strcpy(water_level,"M  ");
    else strcpy(water_level,"L  ");
}

void ESP8266_Set(u8 *puf)
{
    while(*puf != '\0')
    {
        USART_SendData(USART1, *puf);
        while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
        delay_us(5);
        puf++;
    }
}

void ESP8266_Send_End(void)
{
    USART_SendData(USART1, '\r');
    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    USART_SendData(USART1, '\n');
    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

void ESP8266_init(void)
{
    delay_ms(2000);
    ESP8266_Set((u8 *)"AT");
    ESP8266_Send_End();
    delay_ms(500);
    ESP8266_Set((u8 *)"AT+RST");
    ESP8266_Send_End();
    delay_ms(2000);
    ESP8266_Set((u8 *)"AT+CWMODE=2");
    ESP8266_Send_End();
    delay_ms(1000);
    ESP8266_Set((u8 *)"AT+CWSAP=\"WIFI\",\"12345678\",2,4");
    ESP8266_Send_End();
    delay_ms(2000);
    ESP8266_Set((u8 *)"AT+CIPMUX=1");
    ESP8266_Send_End();
    delay_ms(500);
    ESP8266_Set((u8 *)"AT+CIPSERVER=1,8080");
    ESP8266_Send_End();
    delay_ms(500);
}

int main(void)
{
    delay_init();
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    OLED_Init();
    OLED_Clear();
    DHT11_Init();
    ADCx_Init();
    uart_init(115200);
    ESP8266_init();

    RCC->APB2ENR |= 1<<3;    // ??GPIOB??
    GPIOB->CRL = 0x33333333; // PB0~7??????
    GPIOB->CRH = 0x33333333; // PB8~15??????

    while(1)
    {
        DHT11_ReadData(&temp, &humi);
        light_val = ADC_GetValue(1);
        soil_val  = ADC_GetValue(2);
        rain_val  = ADC_GetValue(3);
        water_val = ADC_GetValue(4);
        Check_Water_Level(water_val);

        // ????
        alarm = 0;
        if(temp > 40)    alarm = 1;
        if(humi > 80)    alarm = 1;
        if(light_val>3000)alarm=1;
        if(soil_val <2000)alarm=1;
        if(rain_val <1500)alarm=1;
        if(water_val>1000)alarm=1;

        if(alarm){
            GPIOB->BSRR = (1<<0)|(1<<1);
        }else{
            GPIOB->BRR  = (1<<0)|(1<<1);
        }

        // ===================== ???:?????? =====================
        if(water_val < 1000)
        {
            GPIOB->BSRR = (1<<12); // PB12 ?????
        }
        else
        {
            GPIOB->BRR  = (1<<12); // PB12 ?????
        }

        // OLED??
        OLED_ShowString(0,0,"Temp:",16);
        sprintf(buf,"%dC",temp);
        OLED_ShowString(37,0,(u8*)buf,16);

        OLED_ShowString(67,0,"Humi:",16);
        sprintf(buf,"%d%%",humi);
        OLED_ShowString(103,0,(u8*)buf,16);

        OLED_ShowString(0,2,"Light:",16);
        sprintf(buf,"%d",light_val);
        OLED_ShowString(45,2,(u8*)buf,16);

        OLED_ShowString(0,4,"S:",16);
        sprintf(buf,"%d",soil_val);
        OLED_ShowString(20,4,(u8*)buf,16);

        OLED_ShowString(75,4,"R:",16);
        sprintf(buf,"%d",rain_val);
        OLED_ShowString(90,4,(u8*)buf,16);

        OLED_ShowString(0,6,"Water:",16);
        OLED_ShowString(45,6,(u8*)water_level,16);

        // WiFi??
        sprintf(buf,"AT+CIPSEND=0,60");
        ESP8266_Set((u8*)buf);
        ESP8266_Send_End();
        delay_ms(50);

        sprintf(buf,"Temp:%dC Humi:%d%%",temp,humi);
        ESP8266_Set((u8*)buf);
        ESP8266_Send_End();

        sprintf(buf,"Light:%d",light_val);
        ESP8266_Set((u8*)buf);
        ESP8266_Send_End();

        sprintf(buf,"Soil:%d",soil_val);
        ESP8266_Set((u8*)buf);
        ESP8266_Send_End();

        sprintf(buf,"Rain:%d",rain_val);
        ESP8266_Set((u8*)buf);
        ESP8266_Send_End();

        sprintf(buf,"Water:%s",water_level);
        ESP8266_Set((u8*)buf);
        ESP8266_Send_End();

        delay_ms(1200);
    }
}