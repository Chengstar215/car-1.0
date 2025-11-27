#ifndef __SYSTEM_TICK_H
#define __SYSTEM_TICK_H

#include "stm32f10x.h"

void SystemTick_Init(void);
uint32_t Get_System_Tick(void);
void Delay_ms(uint32_t nms);

#endif
