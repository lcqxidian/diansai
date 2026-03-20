#include "Motor.h"
//绝对值函数
int ABS(int x)
{
    if(x>=0)
    {
        return x;
    }
    else
    {
        return -x;
    }
}

void Motor_Init(void)
{
    DL_Timer_startCounter(MOTOR_TIM);
}

void Motor_Load(int motor2, int motor1)
{
    if (motor1 < 0)
    {
        DL_GPIO_setPins(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN);
        DL_GPIO_clearPins(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN);
    }
    else
    {
        DL_GPIO_setPins(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN);
        DL_GPIO_clearPins(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN);
    }
	
    if (motor2 > 0)
    {
        DL_GPIO_setPins(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN);
        DL_GPIO_clearPins(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN);
    }
    else
    {
        DL_GPIO_setPins(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN);
        DL_GPIO_clearPins(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN);
    }
    
    DL_Timer_setCaptureCompareValue(MOTOR_TIM, ABS(motor1), MOTOR_CHANNEL0);
    DL_Timer_setCaptureCompareValue(MOTOR_TIM, ABS(motor2), MOTOR_CHANNEL1);

}

void Motor_Stop(void)
{
    DL_GPIO_clearPins(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN);
    DL_GPIO_clearPins(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN);
    DL_GPIO_clearPins(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN);
    DL_GPIO_clearPins(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN);
}

void Motor_SetSpeed(float m1, float m2)
{
    Motor_Load((int)(m1*24644.4/2.5), (int)(m2*24844.4/2.5));
}