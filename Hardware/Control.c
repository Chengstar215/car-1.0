#include "control.h"
#include "Motor.h"
#include "MPU6050.h"
#include "Delay.h"
#include <math.h>
#include "system_tick.h"  // 包含system_tick头文件

SystemState_t system_state = STATE_IDLE;
float current_angle = 0.0f;
float target_angle = 0.0f;

#define ROTATION_TOLERANCE   2.0f
#define ROTATION_SPEED       50

void RotationControl_Init(void)
{
    system_state = STATE_IDLE;
    current_angle = 0.0f;
    target_angle = 0.0f;
}

void RotationControl_Update(void)
{
    static uint32_t last_update = 0;
    uint32_t current_time = Get_System_Tick();  // 使用正确的函数
    
    if(current_time - last_update < 20) return;
    
    // 更新当前角度
    MPU6050_Data mpu_data;
    MPU6050_ReadData(&mpu_data);
    MPU6050_ComplementaryFilter(&mpu_data, 0.02f);
    current_angle = mpu_data.Yaw;
    
    if(system_state != STATE_ROTATING) return;
    
    // 计算角度误差
    float error = target_angle - current_angle;
    
    // 处理角度循环
    if(error > 180.0f) error -= 360.0f;
    else if(error < -180.0f) error += 360.0f;
    
    // 检查是否完成
    if(fabsf(error) <= ROTATION_TOLERANCE)
    {
        Motor_StopAll();
        system_state = STATE_IDLE;
        return;
    }
    
    // 简单P控制
    if(error > 0)
    {
        // 需要左转
        Motor_A_SetSpeed(-ROTATION_SPEED);
        Motor_B_SetSpeed(ROTATION_SPEED);
    }
    else
    {
        // 需要右转
        Motor_A_SetSpeed(ROTATION_SPEED);
        Motor_B_SetSpeed(-ROTATION_SPEED);
    }
    
    last_update = current_time;
}

void Set_Rotation_Command(uint8_t direction, uint8_t angle)
{
    if(angle > 180) angle = 180;
    
    if(direction == 0)  // 左转
    {
        target_angle = current_angle + angle;
    }
    else  // 右转
    {
        target_angle = current_angle - angle;
    }
    
    // 规范化目标角度
    while(target_angle > 180.0f) target_angle -= 360.0f;
    while(target_angle < -180.0f) target_angle += 360.0f;
    
    system_state = STATE_ROTATING;
}

void Stop_Rotation(void)
{
    Motor_StopAll();
    system_state = STATE_IDLE;
}
