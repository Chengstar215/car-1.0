#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"
#include "pin_config.h"

void USART3_Init(uint32_t baudrate);
void USART_SendByte(uint8_t data);
void USART_SendString(char* str);

#endif
