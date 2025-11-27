#include "command_parser.h"
#include "usart.h"
#include "control.h"
#include "MPU6050.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

uint8_t command_buffer[32];
uint8_t command_index = 0;
uint8_t command_ready = 0;

void CommandParser_Init(void)
{
    command_index = 0;
    command_ready = 0;
}

void Process_USART_Command(void)
{
    if(!command_ready) return;
    
    char* cmd = (char*)command_buffer;
    
    // 转换为大写
    for(uint8_t i = 0; i < command_index; i++)
    {
        if(cmd[i] >= 'a' && cmd[i] <= 'z')
            cmd[i] = cmd[i] - 32;
    }
    
    // 解析指令
    if(strcmp(cmd, "S") == 0)
    {
        Stop_Rotation();
    }
    else if(strcmp(cmd, "C") == 0)
    {
        MPU6050_Calibrate();
    }
    else if(cmd[0] == 'L' || cmd[0] == 'R')
    {
        // 解析角度
        char* num_ptr = cmd + 1;
        int angle = atoi(num_ptr);
        
        if(angle > 0 && angle <= 180)
        {
            if(cmd[0] == 'L')
                Set_Rotation_Command(0, (uint8_t)angle);  // 左转
            else
                Set_Rotation_Command(1, (uint8_t)angle);  // 右转
        }
    }
    
    command_ready = 0;
    command_index = 0;
}

void USART3_IRQHandler(void)
{
    if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
    {
        uint8_t received_char = USART_ReceiveData(USART3);
        
        if(received_char == '\r' || received_char == '\n')
        {
            if(command_index > 0)
            {
                command_buffer[command_index] = '\0';
                command_ready = 1;
            }
        }
        else if(command_index < sizeof(command_buffer) - 1)
        {
            command_buffer[command_index++] = received_char;
        }
        else
        {
            command_index = 0;
        }
        
        USART_ClearITPendingBit(USART3, USART_IT_RXNE);
    }
}
