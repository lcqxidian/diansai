#include "motor.h"

/* 电机初始化函数 */
void Motor_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    // 使能GPIOC时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

    // 初始化PC0/PC1/PC2/PC4作为方向控制
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_4;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOC, &GPIO_InitStruct);
}
void Limit(int *motoA, int *motoB)
{
    if (*motoA > PWM_MAX) *motoA = PWM_MAX;
    if (*motoA < PWM_MIN) *motoA = PWM_MIN;

    if (*motoB > PWM_MAX) *motoB = PWM_MAX;
    if (*motoB < PWM_MIN) *motoB = PWM_MIN;
}

int GFP_abs(int p)
{
    return (p > 0) ? p : (-p);
}

void Load(int moto1, int moto2)
{
    // 方向控制改为PC引脚
    if (moto1 > 0)
    {
        GPIO_WriteBit(GPIOC, GPIO_Pin_0, Bit_SET); 
        GPIO_WriteBit(GPIOC, GPIO_Pin_1, Bit_RESET);
    }
    else
    {
        GPIO_WriteBit(GPIOC, GPIO_Pin_0, Bit_RESET); 
        GPIO_WriteBit(GPIOC, GPIO_Pin_1, Bit_SET);
    }
    
    // 修改为TIM2的PWM设置
    TIM_SetCompare3(TIM2, GFP_abs(moto1));

    if (moto2 > 0)
    {
        GPIO_WriteBit(GPIOC, GPIO_Pin_2, Bit_SET);
        GPIO_WriteBit(GPIOC, GPIO_Pin_4, Bit_RESET);
    }
    else
    {
        GPIO_WriteBit(GPIOC, GPIO_Pin_2, Bit_RESET);
        GPIO_WriteBit(GPIOC, GPIO_Pin_4, Bit_SET);
    }
    
    TIM_SetCompare4(TIM2, GFP_abs(moto2));
}

char PWM_Zero = 0, stop = 0;

void Stop(void)
{
         GPIO_WriteBit(GPIOC, GPIO_Pin_0, Bit_RESET); 
        GPIO_WriteBit(GPIOC, GPIO_Pin_1, Bit_RESET);
	        GPIO_WriteBit(GPIOC, GPIO_Pin_2, Bit_RESET);
        GPIO_WriteBit(GPIOC, GPIO_Pin_4, Bit_RESET);
}