#ifndef __COMMAND_PARSER_H
#define __COMMAND_PARSER_H

#include "stm32f10x.h"

void CommandParser_Init(void);
void Process_USART_Command(void);

#endif
