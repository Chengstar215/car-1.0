#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h"
#include "pin_config.h"

void PWM_Init(void);
void PWM_SetCompare1(uint16_t Compare1);
void PWM_SetCompare4(uint16_t Compare4);

#endif
