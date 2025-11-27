#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f10x.h"
#include "pin_config.h"

void AINandBIN_Init(void);
void Motor_A_SetSpeed(int8_t speed);
void Motor_B_SetSpeed(int8_t speed);
void Motor_StopAll(void);

#endif
