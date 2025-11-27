#ifndef __I2C_H
#define __I2C_H

#include "stm32f10x.h"
#include "pin_config.h"

void SI2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Ack(void);
void I2C_NAck(void);
uint8_t I2C_Wait_Ack(void);
void I2C_SendByte(uint8_t data);
uint8_t I2C_ReadByte(void);

#endif
