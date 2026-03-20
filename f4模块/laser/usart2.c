#include "usart2.h"
#include <string.h>
#include "usart1.h"


LidarPointTypedef Pack_Data[12];/* 雷达接收的数据储存在这个变量之中 */
LidarPointTypedef Pack_sum;     /* 输出结果储存 */
int ss=0;
u16 receive_cnt = 0;    // ????
u8 confidence = 0;      // ???
u16 distance = 0;       // ??
u16 noise = 0;          // ????
u32 peak = 0;           // ??????
u32 intg = 0;           // ????
u16 reftof = 0;         // ?????
void USART3_IRQHandler(void);

#include "stm32f4xx.h"
int GetDistance(void){
  return distance;
}
void USART2_IRQHandler(void);

void USART2_Init(uint32_t baudrate)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    USART_InitTypeDef USART_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    // 1. ????
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);  // GPIOA?? (STM32F4??AHB1??)
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE); // USART2??

    // 2. ??GPIO
    // TX(PA2)??????
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;              // STM32F4???????????
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;            // ????
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;              // ??
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // RX(PA3)????
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;              // STM32F4???????????
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;          // ????
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. ?????? (STM32F4????????????)
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource2, GPIO_AF_USART2); // PA2 -> USART2_TX
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_USART2); // PA3 -> USART2_RX

    // 4. ??USART??
    USART_InitStruct.USART_BaudRate = baudrate;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART2, &USART_InitStruct);

    // 5. ??????
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

    // 6. ??NVIC
    NVIC_InitStruct.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // 7. ??USART
    USART_Cmd(USART2, ENABLE);
}

// 中断服务函数
void USART2_IRQHandler(void)
{ static u8 state = 0;			//状态位	
	static u8 crc = 0;				//校验和
	static u8 cnt = 0;				//用于一帧12个点的计数
	static u8 PACK_FLAG = 0;  //命令标志位
	static u8 data_len  = 0;  //数据长度
	static u32 timestamp = 0; //时间戳
	static u8 state_flag = 1; //转入数据接收标志位
	u8 temp_data;
    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
		temp_data=USART_ReceiveData(USART2); 	
        USART_ClearITPendingBit(USART2,USART_IT_RXNE); 				 /* 清除中断标志位 */
        /* 自定义处理逻辑示例：
        // 回传接收到的数据（ECHO功能）
        USART_SendData(USART2, data);
        while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
        */
			ss++;
		if(state< 4) 																					 /* 起始符验证 前4个数据均为0xAA */
		{                                          
				if(temp_data == HEADER) state ++;
				else state = 0;
		}
		else if(state<10&&state>3)
		{
				switch(state)
				{
						case 4:   
							if(temp_data == device_address)              /* 设备地址验证  */
							{							
											state ++;
											crc = crc + temp_data;									
											break;        
							} 
							else state = 0,crc = 0;
						case 5:   
							if(temp_data == PACK_GET_DISTANCE)					 /* 获取测量数据命令 */
							{  
											PACK_FLAG = PACK_GET_DISTANCE;
											state ++;	
											crc = crc + temp_data;	
											break;									
							}		 

							else if(temp_data == PACK_RESET_SYSTEM) 		 /* 复位命令 */
							{
											PACK_FLAG = PACK_RESET_SYSTEM;
											state ++; 
											crc = crc + temp_data;	
											break;	
							}
							else if(temp_data == PACK_STOP)							 /* 停止测量数据传输命令 */
							{ 
											PACK_FLAG = PACK_STOP;
											state ++; 
											crc = crc + temp_data;	
											break;
							}
							else if(temp_data == PACK_ACK)							 /* 应答码命令 */
							{  
											PACK_FLAG = PACK_ACK;
											state ++;
											crc = crc + temp_data;	
											break;
							}			 				 
							else if(temp_data == PACK_VERSION)					 /* 获取传感器信息命令 */
							{ 
											PACK_FLAG = PACK_VERSION,
											state ++,
											crc = crc + temp_data;	   	     
											break;
							}
							else state = 0,crc = 0;
						case 6: if(temp_data == chunk_offset)          /* 偏移地址 */
										{  
											state ++;
											crc = crc + temp_data;
											break; 	  
										}	
										else state = 0,crc = 0;
						case 7: if(temp_data == chunk_offset)
										{  
											state ++;
											crc = crc + temp_data;
											break;
										}
										else state = 0,crc = 0;
						case 8: 
								data_len = (u16)temp_data;								 /* 数据长度低八位 */
								state ++; 
								crc = crc + temp_data;
								break;																			 
						case 9: 
								data_len = data_len + ((u16)temp_data<<8); 			 /* 数据长度高八位 */
								state ++;
								crc = crc + temp_data;
								break; 
						default: break;
				}
		}
		else if(state == 10 ) state_flag = 0;                    /*由switch跳出来时state为10，但temp_data仍为距离长度高八位数据，需跳过一次中断*/
		if(PACK_FLAG == PACK_GET_DISTANCE&&state_flag == 0)      /* 获取一帧数据并校验 */
		{
				if(state>9)
				{
						if(state<190)
						{
								static u8 state_num;
								state_num = (state-10)%15;
								switch(state_num)
								{
										case 0: 
											Pack_Data[cnt].distance = (u16)temp_data ;				 /* 距离数据低八位 */
											crc = crc + temp_data;
											state++;
											break;        
										case 1: 
											Pack_Data[cnt].distance = ((u16)temp_data<<8) + Pack_Data[cnt].distance;	 /* 距离数据 */
											crc = crc + temp_data;
											state++;
											break; 
										case 2:
											Pack_Data[cnt].noise = (u16)temp_data;				 /* 环境噪音低八位 */
											crc = crc + temp_data;
											state++;
											break; 
										case 3:
											Pack_Data[cnt].noise = ((u16)temp_data<<8) + Pack_Data[cnt].noise;				 /* 环境噪音 */
											crc = crc + temp_data;
											state++;
											break; 
										case 4:
											Pack_Data[cnt].peak = (u32)temp_data;				 										 /* 接受强度信息低八位 */
											crc = crc + temp_data;
											state++;
											break; 
										case 5:
											Pack_Data[cnt].peak = ((u32)temp_data<<8) + Pack_Data[cnt].peak;
											crc = crc + temp_data;
											state++;
											break; 
										case 6:
											Pack_Data[cnt].peak = ((u32)temp_data<<16) + Pack_Data[cnt].peak;	
											crc = crc + temp_data;
											state++;
											break; 
										case 7:
											Pack_Data[cnt].peak = ((u32)temp_data<<24) + Pack_Data[cnt].peak;				    /* 接受强度信息 */
											crc = crc + temp_data;
											state++;
											break; 
										case 8:
											Pack_Data[cnt].confidence = temp_data;				 /* 置信度 */
											crc = crc + temp_data;
											state++;
											break; 
										case 9:
											Pack_Data[cnt].intg = (u32)temp_data;															/* 积分次数低八位 */
											crc = crc + temp_data;
											state++;
											break; 
										case 10:
											Pack_Data[cnt].intg = ((u32)temp_data<<8) + Pack_Data[cnt].intg;
											crc = crc + temp_data;
											state++;
											break; 
										case 11:
											Pack_Data[cnt].intg = ((u32)temp_data<<16) + Pack_Data[cnt].intg;
											crc = crc + temp_data;
											state++;
											break; 
										case 12:
											Pack_Data[cnt].intg = ((u32)temp_data<<24) + Pack_Data[cnt].intg;				  	 /* 积分次数 */
											crc = crc + temp_data;
											state++;
											break; 
										case 13:
											Pack_Data[cnt].reftof = (int16_t)temp_data;				 								 /* 温度表征值低八位 */
											crc = crc + temp_data;
											state++;
											break; 
										case 14:
											Pack_Data[cnt].reftof = ((int16_t)temp_data<<8) +Pack_Data[cnt].reftof;			/* 温度表征值 */
											crc = crc + temp_data;
											state++;
											cnt++;							 /* 进入下一个测量点 */
											break; 
										default: break;
								}
					}
								/* 时间戳 */
								if(state == 190) timestamp = temp_data,state++,crc = crc + temp_data;
								else if(state == 191) timestamp = ((u32)temp_data<<8) + timestamp,state++,crc = crc + temp_data; 
								else if(state == 192) timestamp = ((u32)temp_data<<16) + timestamp,state++,crc = crc + temp_data;
								else if(state == 193) timestamp = ((u32)temp_data<<24) + timestamp,state++,crc = crc + temp_data; 
								else if(state==194)
								{
											if(temp_data == crc)   /* 校验成功 */
											{
													data_process();  	 /* 数据处理函数，完成一帧之后可进行数据处理 */
													receive_cnt++;	 	 /* 输出接收到正确数据的次数 */
											}
											distance = Pack_Data[0].distance;
											crc = 0;
											state = 0;
											state_flag = 1;
											cnt = 0; 							 /* 复位*/
								}
					
				}
		}
}
}


/**************************************************************************
Function: Receive interrupt function
Input   : none
Output  : none
函数功能：串口3接收中断
入口参数：无
返回  值：无
**************************************************************************/
void data_process(void)/*数据处理函数，完成一帧之后可进行数据处理*/
{
		/* 计算距离 */
		static u8 cnt = 0;
		u8 i;
		static u16 count = 0;
		static u32 sum = 0;
		LidarPointTypedef Pack_sum;
		for(i=0;i<12;i++)									/* 12个点取平均 */
		{
				if(Pack_Data[i].distance != 0)  /* 去除0的点 */
				{
						count++;
						Pack_sum.distance += Pack_Data[i].distance;
						Pack_sum.noise += Pack_Data[i].noise;
						Pack_sum.peak += Pack_Data[i].peak;
						Pack_sum.confidence += Pack_Data[i].confidence;
						Pack_sum.intg += Pack_Data[i].intg;
						Pack_sum.reftof += Pack_Data[i].reftof;
				}
		}
		if(count !=0)
		{

					distance = Pack_sum.distance/count;
					noise = Pack_sum.noise/count;
					peak = Pack_sum.peak/count;
					confidence = Pack_sum.confidence/count;
					intg = Pack_sum.intg/count;
					reftof = Pack_sum.reftof/count;
					Pack_sum.distance = 0;
					Pack_sum.noise = 0;
					Pack_sum.peak = 0;
					Pack_sum.confidence = 0;
					Pack_sum.intg = 0;
					Pack_sum.reftof = 0;
					count = 0;
		}
}

void DistanceWarn(void){
		if(distance<200){
		USART1_SendChar('p');
		}
		if(distance<100){
		USART1_SendChar('P');
		}		
}
	






