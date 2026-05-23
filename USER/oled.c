#include "oled.h"
#include "delay.h"

#define OLED_ADDR 0x78

void OLED_WriteCmd(u8 cmd)
{
    I2C_Start();
    I2C_SendByte(OLED_ADDR);
    I2C_WaitAck();
    I2C_SendByte(0x00);
    I2C_WaitAck();
    I2C_SendByte(cmd);
    I2C_WaitAck();
    I2C_Stop();
}

void OLED_WriteData(u8 data)
{
    I2C_Start();
    I2C_SendByte(OLED_ADDR);
    I2C_WaitAck();
    I2C_SendByte(0x40);
    I2C_WaitAck();
    I2C_SendByte(data);
    I2C_WaitAck();
    I2C_Stop();
}

void OLED_Init(void)
{
    delay_ms(100);
    OLED_WriteCmd(0xAE);
    OLED_WriteCmd(0xD5);
    OLED_WriteCmd(0x80);
    OLED_WriteCmd(0xA8);
    OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0xD3);
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0x8D);
    OLED_WriteCmd(0x14);
    OLED_WriteCmd(0x20);
    OLED_WriteCmd(0x02);
    OLED_WriteCmd(0xA1);
    OLED_WriteCmd(0xC8);
    OLED_WriteCmd(0xDA);
    OLED_WriteCmd(0x12);
    OLED_WriteCmd(0x81);
    OLED_WriteCmd(0xCF);
    OLED_WriteCmd(0xD9);
    OLED_WriteCmd(0xF1);
    OLED_WriteCmd(0xDB);
    OLED_WriteCmd(0x30);
    OLED_WriteCmd(0xA4);
    OLED_WriteCmd(0xA6);
    OLED_WriteCmd(0xAF);
    OLED_Clear();
}

void OLED_Clear(void)
{
    u8 i,n;
    for(i=0;i<8;i++)
    {
        OLED_WriteCmd(0xB0+i);
        OLED_WriteCmd(0x00);
        OLED_WriteCmd(0x10);
        for(n=0;n<128;n++) OLED_WriteData(0x00);
    }
}

void OLED_ShowChar(u8 x,u8 y,u8 chr,u8 size)
{
    u8 c=0,i=0;
    c=chr-' ';
    if(size==16)
    {
        OLED_Set_Pos(x,y);
        for(i=0;i<8;i++) OLED_WriteData(asc2_1608[c][i]);
        OLED_Set_Pos(x,y+1);
        for(i=0;i<8;i++) OLED_WriteData(asc2_1608[c][i+8]);
    }
}

void OLED_ShowString(u8 x,u8 y,u8 *chr,u8 size)
{
    while(*chr)
    {
        OLED_ShowChar(x,y,*chr,size);
        x+=8;
        if(x>120) {x=0;y+=2;}
        chr++;
    }
}

void OLED_ShowNum(u8 x,u8 y,u32 num,u8 len,u8 size)
{
    u8 t;
    for(t=0;t<len;t++)
    {
        OLED_ShowChar(x,y,num%10+'0',size);
        x+=8;
        num/=10;
    }
}