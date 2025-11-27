#include "stm32f10x.h"
#include "PWM.h"
#include "Motor.h"
#include "MPU6050.h"
#include "Delay.h"
#include "usart.h"
#include "control.h"
#include "command_parser.h"
#include "i2c.h"
#include "system_tick.h"

void System_Init(void)
{
    SystemInit();
    Delay_Init();
    SystemTick_Init();
    
    USART3_Init(115200);
    SI2C_Init();
    
    AINandBIN_Init();
    PWM_Init();
    
    MPU6050_Init();
    Delay_ms(500);
    MPU6050_Calibrate();
    
    RotationControl_Init();
    CommandParser_Init();
}

int main(void)
{
    System_Init();
    
    while(1)
    {
        Process_USART_Command();
        RotationControl_Update();
        Delay_ms(10);
    }
    
    return 0;
}
