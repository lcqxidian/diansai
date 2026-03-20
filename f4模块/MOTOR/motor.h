#ifndef  _MOTOR_H
#define  _MOTOR_H

#include "sys.h" 







#define Ain1  PBout(14)
#define Ain2  PBout(15)

#define Bin1  PBout(13)
#define Bin2  PBout(12)
#define PWM_MAX 7200
#define PWM_MIN -7200



void Stop(void);
void Motor_Init(void);
void Limit(int *motoA,int *motoB);
void Load(int moto1,int moto2);
int GFP_abs(int p);
void Limit(int *motoA, int *motoB);
#endif

