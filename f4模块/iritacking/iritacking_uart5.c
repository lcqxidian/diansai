#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "Delay.h"
#include "OLED.h"
#include <string.h>
#include "iritacking_uart5.h"  // 头文件名修改

u8 rx_buff[Package_size];
u8 new_package[Package_size];
u8 g_new_package_flag = 0;
uint8_t Rx_Temp = ' ';
u8 IR_Data_number[IR_Num];
u16 IR_Data_Anglo[IR_Num];
u8 g_Amode_Data = 0;
u8 g_Dmode_Data = 0;
int g=2;

void UART5_init(u32 baudrate)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    USART_InitTypeDef USART_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    // 1. 使能时钟（UART5在APB1总线）
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5, ENABLE);

    // 2. GPIO复用配置
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource12, GPIO_AF_UART5);  // TX
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource2, GPIO_AF_UART5);   // RX

    // 3. 配置TX引脚(PC12)
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 4. 配置RX引脚(PD2)
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOD, &GPIO_InitStruct);

    // 5. UART参数配置
    USART_InitStruct.USART_BaudRate = baudrate;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(UART5, &USART_InitStruct);

    // 6. 使能UART
    USART_Cmd(UART5, ENABLE);

    // 7. 配置NVIC中断
    NVIC_InitStruct.NVIC_IRQChannel = UART5_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // 8. 使能接收中断
    USART_ITConfig(UART5, USART_IT_RXNE, ENABLE);
}

void UART5_IRQHandler(void)
{
    if(USART_GetITStatus(UART5, USART_IT_RXNE) != RESET)
    {
			g=1;
        Rx_Temp = USART_ReceiveData(UART5);
        Deal_IR_Usart(Rx_Temp);
    }
}

void UART5_Send_U8(uint8_t ch)
{
    while(USART_GetFlagStatus(UART5, USART_FLAG_TXE) == RESET);
    USART_SendData(UART5, ch);
}

void UART5_Send_ArrayU8(uint8_t *BufferPtr, uint16_t Length)
{
    while(Length--)
    {
        UART5_Send_U8(*BufferPtr);
        BufferPtr++;
    }
}

void Get_IR_Data(uint8_t *a)
{
    a[0] = (int)(new_package[6]) - 8;
    a[1] = (int)(new_package[11]) - 8;
    a[2] = (int)(new_package[16]) - 8;
    a[3] = (int)(new_package[21]) - 8;
    a[4] = (int)(new_package[26]) - 8;
    a[5] = (int)(new_package[31]) - 8;
    a[6] = (int)(new_package[36]) - 8;
    a[7] = (int)(new_package[41]) - 8;
}

void send_control_data(uint8_t adjust, uint8_t aData, uint8_t dData)
{
	int i=0;
    uint8_t send_buf[8] = "$0,0,0#";
    if (adjust == 1) // 校准命令
    {
        send_buf[1] = '1';
    }
    else
    {
        send_buf[1] = '0';
    }
    if (aData == 1) // 模拟值数据
    {
        send_buf[3] = '1';
        g_Amode_Data = 1;
    }
    else
    {
        send_buf[3] = '0';
        g_Amode_Data = 0;
    }
    if (dData == 1) // 数字值数据
    {
        send_buf[5] = '1';
        g_Dmode_Data = 1;
    }
    else
    {
        send_buf[5] = '0';
        g_Dmode_Data = 0;
    }

    // 使用标准库发送数据
    for (i = 0; i < sizeof(send_buf); i++)
    {
        USART_SendData(UART5, send_buf[i]); // 发送数据
        while (USART_GetFlagStatus(UART5, USART_FLAG_TXE) == RESET); // 等待发送完成
    }
}
void Deal_IR_Usart(u8 rxtemp)
{
    static u8 g_start = 0;
    static u8 step = 0;

    if(rxtemp == '$')
    {
        g_start = 1;
        step = 0;
    }

    if(g_start)
    {
        if(step < Package_size)
        {
            rx_buff[step++] = rxtemp;
        }

        if(rxtemp == '#' || step >= Package_size)
        {
            memcpy(new_package, rx_buff, Package_size);
            g_new_package_flag = 1;
            memset(rx_buff, 0, Package_size);
            g_start = 0;
            step = 0;
        }
    }
}

