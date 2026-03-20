#ifndef __PID_H_
#define __PID_H_

#include "stm32f4xx.h"



typedef struct {
    float Kp;          // 比例增益
    float Ki;          // 积分增益
    float Kd;          // 微分增益

    float setpoint;    // 设定值
    float current;     // 当前值

    float error;       // 误差
    float prev_error;  // 上一次的误差

    float integral;    // 积分项
    float integral_max;// 积分限幅
    float output_max;  // 输出限幅
    
    float output;      // 控制器输出
    uint8_t is_angle;  // 是否为角度控制(0:普通, 1:角度)
} PID_HandleTypeDef;

// PID框架函数
void PID_Init(PID_HandleTypeDef *pid, float Kp, float Ki, float Kd, float setpoint, float integral_max, float output_max);
void PID_Update(PID_HandleTypeDef *pid, float current);
void PID_setParam(PID_HandleTypeDef *pid, float kkp, float kki, float kkd);
void PID_Clear(PID_HandleTypeDef *pid);
void PID_delete(PID_HandleTypeDef **pid);


#endif /* PID_H_ */
