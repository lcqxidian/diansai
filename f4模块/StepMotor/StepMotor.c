#include "StepMotor.h"
#include "stm32f4xx.h"





// TIM 1,2,3,5




void ATD5984_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // GPIOB时钟使能
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    // RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);

    // 配置PB12，PB13，PB14,PB15推挽输出模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;  //推挽输出模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;  // IO频率
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;   // 无上下拉
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // // 配置PD2推挽输出模式
    // GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    // GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    // GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    // GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    // GPIO_Init(GPIOD, &GPIO_InitStructure);

    // 初始化引脚状态
    GPIO_SetBits(GPIOB, GPIO_Pin_15); // 控制步进电机B的ATD5984的SLEEP引脚
    GPIO_SetBits(GPIOB, GPIO_Pin_12); // 控制步进电机A的ATD5984的DIR引脚
    GPIO_SetBits(GPIOB, GPIO_Pin_14); // 控制步进电机B的ATD5984的DIR引脚
    GPIO_SetBits(GPIOB, GPIO_Pin_13);  // 控制步进电机A的ATD5984的SLEEP引脚
}

void STEP12_PWM_Init(u16 arr, u16 psc,u16 arr2)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;

    // 启用GPIOE,GPIOB和TIM1,TIM2的时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    // 配置PE13和PB10为复用推挽输出
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // F4系列推荐设置速度
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // F4系列推荐设置速度
    GPIO_Init(GPIOB, &GPIO_InitStructure);
	// ??????
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource13, GPIO_AF_TIM1); // PE13 -> TIM1_CH3
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_TIM2); // PB10 -> TIM2_CH3
//    GPIO_PinAFConfig(GPIOE, GPIO_PinSource14, GPIO_AF_TIM1); // PE14 -> TIM1_CH4

    // 定时器基础配置
    TIM_TimeBaseInitStructure.TIM_Period = arr-1;             // 自动重装载值
    TIM_TimeBaseInitStructure.TIM_Prescaler = 1000-1;          // 预分频值
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;        // 时钟分割
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; // 向上计数
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);

    TIM_TimeBaseInitStructure.TIM_Period = arr2-1;             // 自动重装载值
    TIM_TimeBaseInitStructure.TIM_Prescaler = 1000-1;          // 预分频值
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;        // 时钟分割
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; // 向上计数
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

    // PWM通道配置
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;               // PWM模式1
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;       // 输出极性高
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;   // 比较输出使能
    TIM_OCInitStructure.TIM_Pulse = 50;                             // 初始脉宽

    // 初始化通道3和4
    TIM_OC3Init(TIM1, &TIM_OCInitStructure);
    TIM_OC3PreloadConfig(TIM1, TIM_OCPreload_Enable); // 启用预装载

    TIM_OC4Init(TIM1, &TIM_OCInitStructure);
    TIM_OC4PreloadConfig(TIM1, TIM_OCPreload_Enable); // 启用预装载

    TIM_OC3Init(TIM2, &TIM_OCInitStructure);
    TIM_OC3PreloadConfig(TIM2, TIM_OCPreload_Enable); // 启用预装载

    // 使能自动重载预装载
    TIM_ARRPreloadConfig(TIM1, ENABLE);

    TIM_ARRPreloadConfig(TIM2, ENABLE);


    // 启动PWM输出
    TIM_CtrlPWMOutputs(TIM1, ENABLE);

    TIM_CtrlPWMOutputs(TIM2, ENABLE);
    // 启动定时器
    TIM_Cmd(TIM1, DISABLE);
    TIM_Cmd(TIM2, DISABLE);
    //TIM_Cmd(TIM8, ENABLE);
}

void Timer_Init(u16 arr, u16 psc,u16 arr2) // 脉冲计数定时器
{ 	
		NVIC_InitTypeDef NVIC_InitStructure;
		TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    TIM_InternalClockConfig(TIM3);
    
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE); // 使能TIM5时钟
    TIM_InternalClockConfig(TIM5);
	
	
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period = arr-1;
    TIM_TimeBaseInitStructure.TIM_Prescaler = 1000-1; // F4主频通常为168MHz，(168M / (Prescaler + 1)) -> 20kHz
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period = arr2-1;
    TIM_TimeBaseInitStructure.TIM_Prescaler = 1000-1; // F4主频通常为168MHz，(168M / (Prescaler + 1)) -> 20kHz
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM5, &TIM_TimeBaseInitStructure);

    TIM_ClearFlag(TIM3, TIM_FLAG_Update);
    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);

    TIM_ClearFlag(TIM5, TIM_FLAG_Update);
    TIM_ITConfig(TIM5, TIM_IT_Update, ENABLE);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); // 设置优先级分组

    
    NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = TIM5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;   //子优先级设置，避免冲突
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);


    TIM_Cmd(TIM3, DISABLE);
    TIM_Cmd(TIM5, DISABLE);
}


 void Step_Stop(void)
 {
 	    TIM_Cmd(TIM1, DISABLE);
      TIM_Cmd(TIM3, DISABLE);
      TIM_Cmd(TIM2, DISABLE);
      TIM_Cmd(TIM5, DISABLE);
	 
	
 }



// void Step_Start(void)
// {
// 	GPIO_SetBits(GPIOC, GPIO_Pin_12);   // 控制步进电机B的ATD5984的SLEEP引脚
// 	GPIO_SetBits(GPIOD, GPIO_Pin_2);    // 控制步进电机A的ATD5984的SLEEP引脚
// } 


// void Step_Load(uint16_t new_ARR, uint16_t new_PSC,int8_t Direction)     //定时器8
// {
	
// 		Num=0;
// 		Step_angle=0;
//     // 停止定时器
// //    TIM_Cmd(TIM8, DISABLE);
// //    TIM_Cmd(TIM3, DISABLE);

//     // 设置新的预分频系数
//     // TIM8->PSC = new_PSC;
//     // TIM3->PSC = new_PSC;

//     TIM1->PSC = 1000 - 1;
//     TIM3->PSC = 1000 - 1;

//     // 设置新的自动重载值
//     TIM1->ARR = new_ARR - 1;
//     TIM3->ARR = new_ARR - 1;

//     // 设置方向
//     if (Direction > 0)
// 	{
// 				GPIO_SetBits(GPIOB, GPIO_Pin_12);
//         GPIO_SetBits(GPIOB, GPIO_Pin_14);

// 	}
// 	else if (Direction <0)
// 	{
// 				GPIO_ResetBits(GPIOB, GPIO_Pin_12);
//         GPIO_ResetBits(GPIOB, GPIO_Pin_14);


// 	}

//     // 使能定时器
//     TIM_Cmd(TIM1, ENABLE);
//     TIM_Cmd(TIM3, ENABLE);

// }

void Motor_angle(int16_t angle)//固定角度
{
	
	TIM_Cmd(TIM3, DISABLE);
	TIM_Cmd(TIM1, DISABLE);
	
	Step_Num=0;
	Step_angle = angle * 2;
	TIM_Cmd(TIM3, ENABLE);
	TIM_Cmd(TIM1, ENABLE);
	
}

void Motor2_angle(int16_t angle)//固定角度
{
	
	TIM_Cmd(TIM2, DISABLE);
	TIM_Cmd(TIM5, DISABLE);
	
	Step_Num2 = 0;
	Step_angle2 = angle * 4;
	TIM_Cmd(TIM2, ENABLE);
	TIM_Cmd(TIM5, ENABLE);
	
}


void TIM3_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) == SET)
    {
        Step_Num ++;
        if (Step_angle > 0)
        {
            GPIO_SetBits(GPIOB, GPIO_Pin_12);
						// GPIO_SetBits(GPIOB, GPIO_Pin_14); // 设置方向
            if(Step_Num == Step_angle / 1.8)
            {
                TIM_Cmd(TIM1, DISABLE);
								TIM_Cmd(TIM3, DISABLE);
                Step_Num = 0;
            }
        }
        else if (Step_angle < 0)
        {
            GPIO_ResetBits(GPIOB, GPIO_Pin_12);
						// GPIO_ResetBits(GPIOB, GPIO_Pin_14);
            if(Step_Num == (-Step_angle) / 1.8)
            {
                TIM_Cmd(TIM1, DISABLE);
								TIM_Cmd(TIM3, DISABLE);
                Step_Num = 0;
            }
        }else
				{
					
				}

        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
//				TIM_ClearITPendingBit(TIM3, TIM_FLAG_Update);
				
    }
}

void TIM5_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM5, TIM_IT_Update) == SET)
    {
        Step_Num2 ++;
        if (Step_angle2 > 0)
        {
          //  GPIO_SetBits(GPIOB, GPIO_Pin_12);
						GPIO_SetBits(GPIOB, GPIO_Pin_14); // 设置方向
            if(Step_Num2 == Step_angle2 / 1.8)
            {
                TIM_Cmd(TIM2, DISABLE);
								TIM_Cmd(TIM5, DISABLE);
                Step_Num2 = 0;
            }
        }
        else if (Step_angle2 < 0)
        {
          //  GPIO_ResetBits(GPIOB, GPIO_Pin_12);
						GPIO_ResetBits(GPIOB, GPIO_Pin_14);
            if(Step_Num2 == (-Step_angle2) / 1.8)
            {
                TIM_Cmd(TIM2, DISABLE);
								TIM_Cmd(TIM5, DISABLE);
                Step_Num2 = 0;
            }
        }else
				{
					
				}

        TIM_ClearITPendingBit(TIM5, TIM_IT_Update);
//				TIM_ClearITPendingBit(TIM3, TIM_FLAG_Update);
				
    }
}


void Step_Speed(int16_t speed,int16_t speed2)   //角度
{
    Step_Num=0;
		Step_angle=0;
    Step_Num2=0;
		Step_angle2=0;
    // 停止定时器
    TIM_Cmd(TIM1, DISABLE);
    TIM_Cmd(TIM3, DISABLE);
    TIM_Cmd(TIM2, DISABLE);
    TIM_Cmd(TIM5, DISABLE);
//			TIM_Cmd(TIM1, ENABLE);
//			TIM_Cmd(TIM3, ENABLE);
    speed2 = speed2 * 2;



    // 设置方向
    if (speed > 0)
	{
				GPIO_SetBits(GPIOB, GPIO_Pin_12);
      //  GPIO_SetBits(GPIOB, GPIO_Pin_14);

        // 设置新的预分频系数
        TIM1->ARR = (75600 / speed) - 1;
        TIM3->ARR = (75600 / speed) - 1;
		
		    // 使能定时器
				TIM_Cmd(TIM1, ENABLE);
				TIM_Cmd(TIM3, ENABLE);
	}
	else if (speed <0)
	{
				GPIO_ResetBits(GPIOB, GPIO_Pin_12);
      //  GPIO_ResetBits(GPIOB, GPIO_Pin_14);
        // 设置新的预分频系数
        TIM1->ARR = (75600 / (-speed)) - 1;
        TIM3->ARR = (75600 / (-speed)) - 1;
		
		    // 使能定时器
				TIM_Cmd(TIM1, ENABLE);
				TIM_Cmd(TIM3, ENABLE);
	
	}else if (speed == 0)
  {
        TIM_Cmd(TIM1, DISABLE);
        TIM_Cmd(TIM3, DISABLE);

  }

  
if (speed2 > 0)
	{
			//	GPIO_SetBits(GPIOB, GPIO_Pin_12);
        GPIO_SetBits(GPIOB, GPIO_Pin_14);

        // 设置新的预分频系数
        TIM2->ARR = (75600 / speed2) - 1;
        TIM5->ARR = (75600 / speed2) - 1;
		
		    // 使能定时器
				TIM_Cmd(TIM2, ENABLE);
				TIM_Cmd(TIM5, ENABLE);
	}
	else if (speed2 <0)
	{
			//	GPIO_ResetBits(GPIOB, GPIO_Pin_12);
        GPIO_ResetBits(GPIOB, GPIO_Pin_14);
        // 设置新的预分频系数
        TIM2->ARR = (75600 / (-speed2)) - 1;
        TIM5->ARR = (75600 / (-speed2)) - 1;
		
		    // 使能定时器
				TIM_Cmd(TIM2, ENABLE);
				TIM_Cmd(TIM5, ENABLE);
	
	}else if (speed2 == 0)
  {
        TIM_Cmd(TIM2, DISABLE);
        TIM_Cmd(TIM5, DISABLE);

  }
//    // 使能定时器
//    TIM_Cmd(TIM8, ENABLE);
//    TIM_Cmd(TIM3, ENABLE);

}



