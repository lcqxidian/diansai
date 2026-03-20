#include "visio.h"
#include <stdio.h>
#include <string.h>
#include "OLED.h"
#include <math.h>

uint8_t data[100];
char data_processed[100];
int data_size = 0;
int receive_flag = 0;
int showsize = 0;
int b=0;
int c=0;
int x=0;
void uart4_init(u32 bound)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    USART_InitTypeDef UART_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    // 1. 使能时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);  // GPIOA时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);  // UART4时钟（APB1总线）

    // 2. 配置PA0和PA1为复用功能
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;    // PA0(TX), PA1(RX)
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. 引脚复用映射（UART4使用AF8）
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource0, GPIO_AF_UART4);  // PA0 -> UART4_TX
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource1, GPIO_AF_UART4);  // PA1 -> UART4_RX

    // 4. 配置UART参数
    UART_InitStruct.USART_BaudRate = bound;
    UART_InitStruct.USART_WordLength = USART_WordLength_8b;
    UART_InitStruct.USART_StopBits = USART_StopBits_1;
    UART_InitStruct.USART_Parity = USART_Parity_No;
    UART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    UART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(UART4, &UART_InitStruct);

    // 5. 中断配置
    USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);  // 使能接收中断
    
    NVIC_InitStruct.NVIC_IRQChannel = UART4_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // 6. 使能UART
    USART_Cmd(UART4, ENABLE);
}

// 中断处理函数
void UART4_IRQHandler(void)
{
    if(USART_GetITStatus(UART4, USART_IT_RXNE) != RESET)
    {
        uint8_t data_receive = USART_ReceiveData(UART4);
       x++;
        // 协议处理（与原始代码相同）
        if(data_receive == 'B'){
            receive_flag = 0;
            showsize = data_size;
            data_size = 0;
            strcpy(data_processed, (char*)data);
					data_handle();
        }
        if(receive_flag == 1){
            if(data_size < sizeof(data)-1) {
                data[data_size++] = data_receive;
            }
        }
        if(data_receive == 'A'){
            receive_flag = 1;
        }
        
        USART_ClearITPendingBit(UART4, USART_IT_RXNE);
    }
}

// 发送单个字符
void UART4_Send_Char(char data)
{
    USART_SendData(UART4, data);
    while(USART_GetFlagStatus(UART4, USART_FLAG_TC) == RESET);
}

// 发送字符串
void UART4_Send_String(char *str)
{
    while(*str)
    {
        UART4_Send_Char(*str++);
    }
}

void data_handle(void)
{
	  int i=0;
    int temp[10];
    int sign=0;
    int count=0;
    int ccount=0;
	int data_handled[100];
	for(i=0;i<showsize;i++)
	{
		if(i==0){
		b=0;
		c=0;
		}
    if(count==0){
    if(data_processed[i]=='-'){
        sign=1;
    }
    if('0'<=data_processed[i]&&data_processed[i]<='9'){
        ccount++;
        temp[ccount-1]=(int)(data_processed[i]-'0');
    }
    if(data_processed[i]==','){
			int j=0;
        for(j=0;j<ccount;j++){
            b+=temp[j]*pow(10,ccount-j-1);
        }
        if(sign==1){
            b=-b;
        }
        ccount=0;
        count=1;
        sign=0;
    }
    }else{
        if(data_processed[i]=='-'){
        sign=1;
    }
    if('0'<=data_processed[i]&&data_processed[i]<='9'){
        ccount++;
        temp[ccount-1]=(int)(data_processed[i]-'0');
    }
    if(i==showsize-1){
			int n=0;
        for(n=0;n<ccount;n++){
            c+=temp[n]*pow(10,ccount-n-1);
        }
        if(sign==1){
            c=-c;
        }
        ccount=0;
    }

    }
	}
}





