#ifndef __PIN_CONFIG_H
#define __PIN_CONFIG_H

#include "stm32f10x.h"

// I2C引脚配置 (软件模拟)
#define I2C_SCL_PIN          GPIO_Pin_4
#define I2C_SDA_PIN          GPIO_Pin_3
#define I2C_GPIO_PORT        GPIOB
#define I2C_GPIO_CLK         RCC_APB2Periph_GPIOB

// USART3引脚配置
#define USART3_TX_PIN        GPIO_Pin_10
#define USART3_RX_PIN        GPIO_Pin_11
#define USART3_GPIO_PORT     GPIOB
#define USART3_GPIO_CLK      RCC_APB2Periph_GPIOB
#define USART3_CLK           RCC_APB1Periph_USART3

// 电机控制引脚配置
#define MOTOR_A_IN1_PIN      GPIO_Pin_12
#define MOTOR_A_IN2_PIN      GPIO_Pin_13
#define MOTOR_B_IN1_PIN      GPIO_Pin_14
#define MOTOR_B_IN2_PIN      GPIO_Pin_15
#define MOTOR_GPIO_PORT      GPIOB
#define MOTOR_GPIO_CLK       RCC_APB2Periph_GPIOB

// PWM引脚配置
#define PWM_MOTOR_A_PIN      GPIO_Pin_11  // TIM1_CH4 - PA11
#define PWM_MOTOR_B_PIN      GPIO_Pin_8   // TIM1_CH1 - PA8
#define PWM_GPIO_PORT        GPIOA
#define PWM_GPIO_CLK         RCC_APB2Periph_GPIOA

#endif
