#ifndef __VISIO_H
#define __VISIO_H

#include "sys.h" 

extern uint8_t data[];
extern char data_processed[];
void data_handle(void);
extern int b;
extern int c;   
extern int x;
extern int showsize;
void UART4_Send_String(char *String);
void uart4_init(u32 bound);					//串口1初始化函数
void UART4_IRQHandler(void);     	//串口1中断服务程序
#endif
