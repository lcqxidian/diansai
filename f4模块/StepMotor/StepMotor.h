#ifndef _STEPMOTOR_H
#define _STEPMOTOR_H

#include "sys.h"

extern uint16_t Step_Num;//
extern int16_t Step_angle;//
extern uint16_t Step_Num2;//
extern int16_t Step_angle2;//


void ATD5984_Init(void);
void STEP12_PWM_Init(u16 arr, u16 psc,u16 arr2);
void Timer_Init(u16 arr, u16 psc,u16 arr2);
void Step_Stop(void);
void Motor_angle(int16_t angle);//固定角度
void Motor2_angle(int16_t angle);
void Step_Speed(int16_t speed,int16_t speed2) ;


void TIM3_IRQHandler(void);
void TIM5_IRQHandler(void);


#endif
