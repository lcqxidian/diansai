#ifndef __UART_H
#define __UART_H

#include "ti_msp_dl_config.h"

void UART_IT_Start(IRQn_Type IRQn);
void UART_Printf(UART_Regs *uartInstance, const char *format, ...);
void UART_SendString(UART_Regs *uartInstance, const char *str, int lenght);




#endif