#ifndef  _JY61P_H
#define  _JY61P_H
#include "stm32f4xx.h"
#include "sys.h" 
#include "delay.h"

void USART_SendBuffer(USART_TypeDef* USARTx, const uint8_t *pData, uint16_t Size);
int checkSum(uint8_t *buffer) ;
void jy61P_ALL_Calibration(void);
void jy61P_Init(void);
void USART3_Init(void);
void USART_SendBuffer(USART_TypeDef* USARTx, const uint8_t *pData, uint16_t Size);
void USART3_IRQHandler(void);
void Turn_SetAngle(float angle);
void jy61P_DeInit(void);

extern float yaw;
extern float pitch;
extern int yaw1;
extern int flag_zw;

#endif
