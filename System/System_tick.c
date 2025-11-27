#include "system_tick.h"

static volatile uint32_t system_tick = 0;

void SystemTick_Init(void)
{
    // 配置SysTick为1ms中断
    if (SysTick_Config(SystemCoreClock / 1000))
    {
        while (1);
    }
}

uint32_t Get_System_Tick(void)
{
    return system_tick;
}

void Delay_ms(uint32_t nms)
{
    uint32_t start_time = system_tick;
    while((system_tick - start_time) < nms);
}

/*void SysTick_Handler(void)
{
    system_tick++;
}*/
