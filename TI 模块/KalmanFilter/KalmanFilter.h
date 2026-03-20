#ifndef __KALMANFILTER_H_
#define __KALMANFILTER_H_
#include "ti_msp_dl_config.h"     
#include <stdio.h>
#include <stdlib.h>
#include "Pid.h"

typedef struct {
    double x;   // 状态估计
    double P;   // 估计误差协方差
    double Q;   // 过程噪声协方差
    double R;   // 测量噪声协方差
    double K;   // 卡尔曼增益
} KalmanFilter;

extern float Pid_Output_Last;
extern float Pid_Output_Last_Last;

void KalmanFilter_Init(KalmanFilter *kf, double init_x, double init_P, double Q, double R);
double KalmanFilter_Update(KalmanFilter *kf, double z);
int Pid_Filt(PID_HandleTypeDef *pid);


#endif 
