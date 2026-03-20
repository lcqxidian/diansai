#include "UART.h"

#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

void UART_IT_Start(IRQn_Type IRQn)
{
    // NVIC_ClearPendingIRQ(IRQn);
    NVIC_EnableIRQ(IRQn);
}


/**
 * @brief 发送格式化字符串到指定的串口
 *
 * 该函数类似于标准库中的 printf，但将格式化后的字符串发送到指定的串口。
 *
 * @param uartInstance 串口号，标识要发送数据的串口实例。
 * @param format 格式化字符串，类似于 printf 中的格式化字符串。
 * @param ... 可变参数列表，用于填充格式化字符串中的占位符。
 */
void UART_Printf(UART_Regs *uartInstance, const char *format, ...)
{
    va_list args;
    char buffer[256]; // 假设缓冲区大小为256字节

    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    // 发送格式化后的字符串
    for (int i = 0; buffer[i] != '\0'; i++) {
        DL_UART_Main_transmitDataBlocking(uartInstance, buffer[i]);
    }
}

void UART_SendString(UART_Regs *uartInstance, const char *str, int lenght)
{
    for (int i = 0; i < lenght; i++)
    {
        DL_UART_Main_transmitDataBlocking(uartInstance, str[i]);
    }
   
}
