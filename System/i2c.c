#include "i2c.h"
#include "Delay.h"

// 简化延时函数
static void I2C_Delay(void)
{
    for(volatile int i = 0; i < 10; i++);
}

void SI2C_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(I2C_GPIO_CLK, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = I2C_SCL_PIN | I2C_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(I2C_GPIO_PORT, &GPIO_InitStructure);
    
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
}

void I2C_Start(void)
{
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
    
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
    I2C_Delay();
    
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
}

void I2C_Stop(void)
{
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
    
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
    
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
    I2C_Delay();
}

void I2C_Ack(void)
{
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
    
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
    I2C_Delay();
    
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
    
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
}

void I2C_NAck(void)
{
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
    
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
    I2C_Delay();
    
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
    
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
}

uint8_t I2C_Wait_Ack(void)
{
    uint8_t ack = 0;
    
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
    I2C_Delay();
    
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    I2C_Delay();
    
    if(GPIO_ReadInputDataBit(I2C_GPIO_PORT, I2C_SDA_PIN) == Bit_SET)
        ack = 1;
    
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    
    return ack;
}

void I2C_SendByte(uint8_t data)
{
    uint8_t i;
    
    for(i = 0; i < 8; i++)
    {
        GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
        
        if(data & 0x80)
            GPIO_SetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
        else
            GPIO_ResetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
        
        I2C_Delay();
        
        GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
        I2C_Delay();
        
        data <<= 1;
    }
    
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
}

uint8_t I2C_ReadByte(void)
{
    uint8_t i, data = 0;
    
    for(i = 0; i < 8; i++)
    {
        GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
        I2C_Delay();
        
        GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
        I2C_Delay();
        
        data <<= 1;
        
        if(GPIO_ReadInputDataBit(I2C_GPIO_PORT, I2C_SDA_PIN) == Bit_SET)
            data |= 0x01;
        
        I2C_Delay();
    }
    
    GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    
    return data;
}
