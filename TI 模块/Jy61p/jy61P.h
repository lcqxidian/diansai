/*
 * jy61P.h
 *
 *  Created on: Mar 12, 2025
 *      Author: Soki
 */

#ifndef __JY61P_H_
#define __JY61P_H_
#include "ti_msp_dl_config.h"

#define JY61P_UART              UART1               // 串口号
#define JY61P_UART_IRQHandler   UART1_IRQHandler    // 中断服务函数
#define JY61P_UART_IRQN         UART1_INT_IRQn      // 中断向量

int checkSum(uint8_t *buffer);
void jy61P_Init(void);
void jy61P_Calibration(void);
void OLED_showEulerAngle(void);
void OLED_showGryo(void);
void OLED_showAcc(void);

extern float pitch,roll,yaw;
extern float aX,aY,aZ;
extern float gX,gY,gZ;
extern uint8_t Process_Status;

#endif /* JY61P_H_ */
