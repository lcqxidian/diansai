#include "usart1.h"
#include <stdio.h>
#include <string.h>
#include "OLED.h"

uint8_t data_bluetooth=' ';

void USART1_Init(uint32_t baudrate)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    USART_InitTypeDef USART_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    /* 1. 使能时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);    // GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);  // USART1时钟

    /* 2. 配置GPIO */
    // PA9: USART1_TX, PA10: USART1_RX
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;        // 复用模式
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;   // 速度
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;      // 推挽输出
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;        // 上拉
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 3. 引脚复用映射 */
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1);   // PA9 -> USART1_TX
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1);  // PA10 -> USART1_RX

    /* 4. 配置USART参数 */
    USART_InitStruct.USART_BaudRate = baudrate;                // 波特率
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;   // 8位数据
    USART_InitStruct.USART_StopBits = USART_StopBits_1;        // 1位停止位
    USART_InitStruct.USART_Parity = USART_Parity_No;           // 无校验
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无流控
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx; // 收发模式
    USART_Init(USART1, &USART_InitStruct);

    /* 5. 中断配置 */
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);  // 使能接收中断
    
    NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;          // 中断通道
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;  // 抢占优先级
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;         // 子优先级
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;            // 使能中断
    NVIC_Init(&NVIC_InitStruct);

    /* 6. 使能USART */
    USART_Cmd(USART1, ENABLE);
}

/* 中断服务函数 */
void USART1_IRQHandler(void)
{
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        /* 接收数据 */
        data_bluetooth = USART_ReceiveData(USART1);
        USART_ClearITPendingBit(USART1, USART_IT_RXNE); // 清除中断标志
    }
}

/* 发送单个字符 */
void USART1_SendChar(uint8_t data)
{
    USART_SendData(USART1, data);
    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET); // 等待发送完成
}

/* 发送字符串 */
void USART1_SendString(char *str)
{
    while(*str){
        USART1_SendChar(*str++);
    }
}

