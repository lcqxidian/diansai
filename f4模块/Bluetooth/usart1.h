#ifndef __USART1_H
#define __USART1_H

#include "sys.h" 

extern uint8_t data_bluetooth;

void USART1_Send_String(char *String);
void USART1_Init(uint32_t baudrate);				//串口1初始化函数
void USART1_IRQHandler(void);     	//串口1中断服务程序
#endif
