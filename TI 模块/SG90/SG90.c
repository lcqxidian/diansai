/*
 * SG90.c
 *
 *  Created on: Feb 19, 2025
 *      Author: Soki
 */

#include "SG90.h"

#include "ti_msp_dl_config.h"

// 设置PWM频率为50Hz // 计数周期设置1000
int Period = 1000;
void SG90_Init(void)
{
	DL_TimerG_startCounter(SG90_TIM);
    SG90_SetAngle(0, SG90_CHANNEL1);
	SG90_SetAngle(0, SG90_CHANNEL2);
}

void SG90_SetAngle(float angle, DL_TIMER_CC_INDEX SG90_CHANNEL)
{
	if(angle > 180)
	{
		angle = 180;
	}
	else if(angle < 0)
	{
		angle = 0;
	}
	float Duty = angle*0.1/180.0 + 0.025;
	DL_TimerG_setCaptureCompareValue(SG90_TIM, (int)(Duty*Period), SG90_CHANNEL);
}
