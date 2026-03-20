#ifndef __MOTOR_H__
#define __MOTOR_H__
#include "ti_msp_dl_config.h"

#define MOTOR_SPEED_MAX                                                   (255)
#define MOTOR_TIMER_FREQUENCY                                           (10000)
#define MOTOR_TIM                                                       (TIMA0) 
#define MOTOR_CHANNEL0                                                  DL_TIMER_CC_0_INDEX
#define MOTOR_CHANNEL1                                                  DL_TIMER_CC_1_INDEX

int ABS(int x);
void Motor_Init(void);
void Motor_Load(int motor1, int motor2);
void Motor_SetSpeed(float m1, float m2);
void Motor_Stop(void);
#endif