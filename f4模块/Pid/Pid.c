/*
 * PID.c
 *
 *  Created on: Mar 26, 2025
 *      Author: Soki
 */

#include "Pid.h"
#include <stdlib.h>
#include <math.h>
/**
 * @brief 初始化PID控制器
 *
 * 该函数用于初始化一个PID控制器结构体，设置其比例增益（Kp）、积分增益（Ki）、微分增益（Kd），
 * 设定值（setpoint）、积分限幅（integral_max）和输出限幅（output_max）。
 *
 * @param pid 指向PID_HandleTypeDef结构体的指针，该结构体将被初始化
 * @param Kp 比例增益，用于调整控制器对误差的响应速度
 * @param Ki 积分增益，用于消除稳态误差
 * @param Kd 微分增益，用于减少超调量和提高响应速度
 * @param setpoint 设定值，即控制器希望达到的目标值
 * @param integral_max 积分项的最大值，用于防止积分饱和
 * @param output_max 控制器输出的最大值，用于限制输出范围
 */
void PID_Init(PID_HandleTypeDef *pid, float Kp, float Ki, float Kd, float setpoint, float integral_max, float output_max)
{
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;

    pid->setpoint = setpoint;
    pid->current = 0.0f;

    pid->error = 0.0f;
    pid->prev_error = 0.0f;

    pid->integral = 0.0f;
    pid->integral_max = integral_max;

    pid->output_max = output_max;
    pid->output = 0.0f;
}

/**
 * @brief 更新PID控制器
 *
 * 该函数根据当前值更新PID控制器的状态，并计算新的输出值。
 * 它计算误差、积分项、微分项，并根据PID公式计算最终的输出。
 *
 * @param pid 指向PID_HandleTypeDef结构体的指针，该结构体将被更新
 * @param current 当前值，即控制器当前测量到的值
 */
void PID_Update(PID_HandleTypeDef *pid, float current) 
{
    if (pid == NULL)return;
    pid->current = current;
    pid->error = pid->setpoint - pid->current;

    // 积分项累加
    pid->integral += pid->error;

    // 积分限幅
    if (pid->integral > pid->integral_max) {
        pid->integral = pid->integral_max;
    } else if (pid->integral < -pid->integral_max) {
        pid->integral = -pid->integral_max;
    }

    // 微分项计算
    float derivative = pid->error - pid->prev_error;

    // 计算输出
    pid->output = (pid->Kp * pid->error) + (pid->Ki * pid->integral) + (pid->Kd * derivative);

    // 输出限幅
    if (pid->output > pid->output_max) {
        pid->output = pid->output_max;
    } else if (pid->output < -pid->output_max) {
        pid->output = -pid->output_max;
    }

    // 更新上一次误差
    pid->prev_error = pid->error;
}

/**
 * @brief 清除PID控制器的状态
 *
 * 该函数将PID控制器的所有状态变量重置为初始值。
 * 包括输出、积分项、误差和当前值等。
 *
 * @param pid 指向PID_HandleTypeDef结构体的指针，该结构体的状态将被清除
 */
void PID_Clear(PID_HandleTypeDef *pid)
{
    
    if (pid == NULL)
    {
        return;
    }

    pid->output = 0.0f;                 // 输出清零
    pid->integral = 0.0f;               // 积分清零
    
    pid->error = pid->prev_error = 0.0f;    // 误差清零
    pid->current = pid->setpoint = 0.0f;    // 当前值和目标值清零
    pid->is_angle = 0;                  // 重置角度控制标志
}

void PID_delete(PID_HandleTypeDef **pid)
{
    *pid = NULL;
}

void PID_setParam(PID_HandleTypeDef *pid, float kkp, float kki, float kkd)
{
    if (pid == NULL)return;
    pid->Kp = kkp;
    pid->Ki = kki;
    pid->Kd = kkd;
}





