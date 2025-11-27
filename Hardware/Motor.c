#include "Motor.h"
#include "PWM.h"

void AINandBIN_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(MOTOR_GPIO_CLK, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = MOTOR_A_IN1_PIN | MOTOR_A_IN2_PIN | 
                                  MOTOR_B_IN1_PIN | MOTOR_B_IN2_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MOTOR_GPIO_PORT, &GPIO_InitStructure);
    
    GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_A_IN1_PIN | MOTOR_A_IN2_PIN | 
                                    MOTOR_B_IN1_PIN | MOTOR_B_IN2_PIN);
}

void Motor_A_SetSpeed(int8_t speed)
{
    if(speed > 100) speed = 100;
    if(speed < -100) speed = -100;
    
    if(speed > 0)
    {
        GPIO_SetBits(MOTOR_GPIO_PORT, MOTOR_A_IN1_PIN);
        GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_A_IN2_PIN);
        PWM_SetCompare4((uint16_t)speed * 18);
    }
    else if(speed < 0)
    {
        GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_A_IN1_PIN);
        GPIO_SetBits(MOTOR_GPIO_PORT, MOTOR_A_IN2_PIN);
        PWM_SetCompare4((uint16_t)(-speed) * 18);
    }
    else
    {
        GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_A_IN1_PIN);
        GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_A_IN2_PIN);
        PWM_SetCompare4(0);
    }
}

void Motor_B_SetSpeed(int8_t speed)
{
    if(speed > 100) speed = 100;
    if(speed < -100) speed = -100;
    
    if(speed > 0)
    {
        GPIO_SetBits(MOTOR_GPIO_PORT, MOTOR_B_IN1_PIN);
        GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_B_IN2_PIN);
        PWM_SetCompare1((uint16_t)speed * 18);
    }
    else if(speed < 0)
    {
        GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_B_IN1_PIN);
        GPIO_SetBits(MOTOR_GPIO_PORT, MOTOR_B_IN2_PIN);
        PWM_SetCompare1((uint16_t)(-speed) * 18);
    }
    else
    {
        GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_B_IN1_PIN);
        GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_B_IN2_PIN);
        PWM_SetCompare1(0);
    }
}

void Motor_StopAll(void)
{
    GPIO_ResetBits(MOTOR_GPIO_PORT, MOTOR_A_IN1_PIN | MOTOR_A_IN2_PIN | 
                                    MOTOR_B_IN1_PIN | MOTOR_B_IN2_PIN);
    PWM_SetCompare1(0);
    PWM_SetCompare4(0);
}
