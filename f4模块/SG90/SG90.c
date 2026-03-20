/* SG90.c */
#include "SG90.h"
#include "stm32f4xx.h"
#include "delay.h"

#define PWM_PERIOD 2000  // 20ms周期（50Hz）

void TIM4_PWM_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
    TIM_OCInitTypeDef TIM_OCInitStruct;

    // 1. 使能时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);  // TIM4时钟（APB1总线）
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE); // GPIOD时钟

    // 2. 配置PD14为复用功能（TIM4_CH3）
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_14;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;        // 复用模式
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;  // 高速模式
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;      // 推挽输出
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;        // 上拉
    GPIO_Init(GPIOD, &GPIO_InitStruct);
    
    // 3. 引脚复用映射（TIM4_CH3使用AF2）
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource14, GPIO_AF_TIM4);

    // 4. 配置时基单元
    TIM_TimeBaseStruct.TIM_Prescaler = 840 - 1;     // 84MHz/84 = 1MHz（1us/计数）
    TIM_TimeBaseStruct.TIM_Period = PWM_PERIOD - 1; // 2000个计数 = 20ms
    TIM_TimeBaseStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStruct);

    // 5. 配置PWM通道3
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;     // PWM模式1
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable; // 使能输出
    TIM_OCInitStruct.TIM_Pulse = 0;                // 初始1.5ms（中间位置）
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High; // 高电平有效
    TIM_OC3Init(TIM4, &TIM_OCInitStruct);

    // 6. 使能预装载和定时器
    TIM_OC3PreloadConfig(TIM4, TIM_OCPreload_Enable);  // 使能通道3预装载
    TIM_ARRPreloadConfig(TIM4, ENABLE);                // 使能自动重载预装载
    TIM_Cmd(TIM4, ENABLE);                             // 使能定时器
}

void SG90(float jiaodu)
{
		 float Duty;
	 uint32_t pulse;
	jiaodu+=90;
	 Duty = jiaodu / 180 * 0.1 + 0.025;
     pulse = (int)(Duty * PWM_PERIOD);
     // 1MHz时钟下，1us对应1个计数值
     TIM_SetCompare3(TIM4, pulse); 
}
