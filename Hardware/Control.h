#ifndef __CONTROL_H
#define __CONTROL_H

#include "stm32f10x.h"

typedef enum {
    STATE_IDLE = 0,
    STATE_ROTATING
} SystemState_t;

extern SystemState_t system_state;
extern float current_angle;
extern float target_angle;

void RotationControl_Init(void);
void RotationControl_Update(void);
void Set_Rotation_Command(uint8_t direction, uint8_t angle);
void Stop_Rotation(void);

#endif
