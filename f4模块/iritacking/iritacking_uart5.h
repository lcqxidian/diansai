#ifndef _IRITACKING_USART6_H
#define _IRITACKING_USART6_H

#include "stm32f4xx.h"

#define Package_size 100
#define IR_Num 8

extern uint8_t Rx_Temp;
extern u8 new_package[Package_size];
extern int g;
void send_control_data(uint8_t adjust, uint8_t aData, uint8_t dData);
void Get_IR_Data(uint8_t *a);
void UART5_init(u32 baudrate);
void Deal_IR_Usart(u8 rxtemp);


#endif
