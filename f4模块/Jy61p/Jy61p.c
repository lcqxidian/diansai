#include "Jy61p.h"
#include "stm32f4xx.h"
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "OLED.h"

// 函数声明
void USART_SendBuffer(USART_TypeDef* USARTx, const uint8_t *pData, uint16_t Size);


// 指令定义
const uint8_t unlock[5] = {0xFF,0xAA,0x69,0x88,0xB5};
const uint8_t ACCCALSW[5] = {0xFF,0xAA,0x01,0x01,0x00};
const uint8_t yaw_to_zero[5] = {0xFF,0xAA,0x01,0x04,0x00};
const uint8_t all_to_zero[5] = {0xFF,0xAA,0x01,0x08,0x00};
const uint8_t SAVACALSW[5] = {0xFF,0xAA,0x00,0x00,0x00};
const uint8_t read_acc[5] = {0xFF,0xAA,0x27,0x34,0x00};
const uint8_t read_gyro[5] = {0xFF,0xAA,0x27,0x37,0x00};
const uint8_t read_angle[5] = {0xFF,0xAA,0x27,0x3d,0x00};
const uint8_t sleep[5] = {0xFF,0xAA,0x22,0x01,0x00};
const uint8_t band_width[5] = {0xFF,0xAA,0x1F,0x02,0x00};
const uint8_t six_axis[5] = {0xFF,0xAA,0x24,0x01,0x00};
const uint8_t acc_gyro_angle[5] = {0xFF,0xAA,0x02,0x0E,0x00};

// 全局变量
uint8_t RxBuffer[34];
uint8_t RxIndex = 0;
volatile uint8_t Uart5_Receive_buf;
float pitch, roll, yaw;
float aX, aY, aZ;
float gX, gY, gZ;
uint8_t RxSucceeflag;
uint8_t Process_Status = 0;
int yaw1=0;
int flag_zw=0;


int checkSum(uint8_t *buffer) {
    int i;
    uint8_t sum = 0;
    for (i = 0; i < 10; i++) {
        sum += buffer[i];
    }
    return (sum == buffer[10]) ? 1 : 0;
}


void jy61P_ALL_Calibration(void) {
    USART_SendBuffer(USART3, unlock, sizeof(unlock));
    delay_ms(200);
//    USART_SendBuffer(USART3, all_to_zero, sizeof(all_to_zero));
//    delay_ms(3000);
//    USART_SendBuffer(USART3, SAVACALSW, sizeof(SAVACALSW));
}


void jy61P_Init(void) {
    NVIC_InitTypeDef NVIC_InitStruct;
    jy61P_ALL_Calibration();
    
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
    
    NVIC_InitStruct.NVIC_IRQChannel = USART3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
}


void USART3_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct;
    USART_InitTypeDef USART_InitStruct;


    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOD, &GPIO_InitStruct);
    
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOD, &GPIO_InitStruct);
    

    GPIO_PinAFConfig(GPIOD, GPIO_PinSource8, GPIO_AF_USART3);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource9, GPIO_AF_USART3);


    USART_InitStruct.USART_BaudRate = 115200;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART3, &USART_InitStruct);

    USART_Cmd(USART3, ENABLE);
}


void USART_SendBuffer(USART_TypeDef* USARTx, const uint8_t *pData, uint16_t Size) {
    while(Size--) {

        USART_SendData(USARTx, (uint16_t)*pData++);
        

        while(USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET);
    }
}


void jy61P_DeInit(void) {
 
	    NVIC_InitTypeDef NVIC_InitStruct;
    USART_ITConfig(USART3, USART_IT_RXNE, DISABLE);
    
    // 2. ??NVIC????

    NVIC_InitStruct.NVIC_IRQChannel = USART3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelCmd = DISABLE;
    NVIC_Init(&NVIC_InitStruct);
    
    // 3. ??:??USART3??
    USART_Cmd(USART3, DISABLE);  // ??USART3??
    USART_DeInit(USART3);       // ??USART3????
}






void USART3_IRQHandler(void) {
    uint8_t temp_buffer[20];
    int i;
    int16_t aX_raw, aY_raw, aZ_raw;
    int16_t gX_raw, gY_raw, gZ_raw;
    int16_t roll_raw, pitch_raw, yaw_raw;

    if (USART_GetITStatus(USART3, USART_IT_RXNE) != RESET) {
        Uart5_Receive_buf = USART_ReceiveData(USART3);
        USART_ClearITPendingBit(USART3, USART_IT_RXNE);
        
        RxBuffer[RxIndex++] = Uart5_Receive_buf;
        
        if (RxIndex == 2) {
            if (RxBuffer[0] == 0x55 && RxBuffer[1] == 0x51) {
                RxSucceeflag = 1;
            } else {
                RxIndex = 0;
                RxSucceeflag = 0;
                Process_Status = 0;
            }
        }
        
        if (RxSucceeflag == 1) {
            if (RxIndex >= 33) {
                RxIndex = 0;
                Process_Status = 1;
                
                if (RxBuffer[0] == 0x55 && RxBuffer[1] == 0x51) {
                    memset(temp_buffer, 0x00, sizeof(temp_buffer));
                    for(i=0; i<11; i++)
                        temp_buffer[i] = RxBuffer[i];
                    if(checkSum(temp_buffer)) {
                        aX_raw = (RxBuffer[3] << 8) | RxBuffer[2];
                        aY_raw = (RxBuffer[5] << 8) | RxBuffer[4];
                        aZ_raw = (RxBuffer[7] << 8) | RxBuffer[6];

                        aX = (float)aX_raw / 32768.0f * 16.0f * 9.8f;
                        aY = (float)aY_raw / 32768.0f * 16.0f * 9.8f;
                        aZ = (float)aZ_raw / 32768.0f * 16.0f * 9.8f;
                    }
                }
                
                if (RxBuffer[11] == 0x55 && RxBuffer[12] == 0x52) {
                    memset(temp_buffer, 0x00, sizeof(temp_buffer));
                    for(i=0; i<11; i++)
                        temp_buffer[i] = RxBuffer[i+11];
                    if(checkSum(temp_buffer)) {
                        gX_raw = (RxBuffer[14] << 8) | RxBuffer[13];
                        gY_raw = (RxBuffer[16] << 8) | RxBuffer[15];
                        gZ_raw = (RxBuffer[18] << 8) | RxBuffer[17];

                        gX = (float)gX_raw / 32768.0f * 2000.0f;
                        gY = (float)gY_raw / 32768.0f * 2000.0f;
                        gZ = (float)gZ_raw / 32768.0f * 2000.0f;
                    }
                }
                
                if (RxBuffer[22] == 0x55 && RxBuffer[23] == 0x53) {
                    memset(temp_buffer, 0x00, sizeof(temp_buffer));
                    for(i=0; i<11; i++)
                        temp_buffer[i] = RxBuffer[i+22];
                    if(checkSum(temp_buffer)) {
                        roll_raw = (RxBuffer[25] << 8) | RxBuffer[24];
                        pitch_raw = (RxBuffer[27] << 8) | RxBuffer[26];
                        yaw_raw = (RxBuffer[29] << 8) | RxBuffer[28];

                        roll = (float)roll_raw / 32768.0f * 180.0f;
                        pitch = (float)pitch_raw / 32768.0f * 180.0f;
                        yaw = (float)yaw_raw / 32768.0f * 180.0f;
                    }
                }
                memset(RxBuffer, 0x00, sizeof(RxBuffer));
            }
        }
    }
}