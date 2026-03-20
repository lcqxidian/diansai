/*
 * jy61P.c
 *
 *  Created on: Mar 12, 2025
 *      Author: Soki
 */

#include "jy61P.h"
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "UART.h"
#include "OLED.h"


//用到的指令,全部列出来了
char unlock[5] = {0xFF,0xAA,0x69,0x88,0xB5};//解锁
char ACCCALSW[5] = {0xFF,0xAA,0x01,0x01,0x00};//进入加速度校准模式
char yaw_to_zero[5] = {0xFF,0xAA,0x01,0x04,0x00};// 航向角置零
char all_to_zero[5] = {0xFF,0xAA,0x01,0x08,0x00};// 三轴角度置零
char SAVACALSW[5]= {0xFF,0xAA,0x00,0x00,0x00};//保存当前配置
char read_acc[5] = {0xFF,0xAA,0x27,0x34,0x00};//读取三轴加速度
char read_gyro[5] = {0xFF,0xAA,0x27,0x37,0x00};//读取三轴角速度
char read_angle[5] = {0xFF,0xAA,0x27,0x3d,0x00};//读取三轴角度
char sleep[5] = {0xFF,0xAA,0x22,0x01,0x00};//休眠
char band_width[5] = {0xFF,0xAA,0x1F,0x02,0x00};//带宽98Hz
char six_axis[5] = {0xFF,0xAA,0x24,0x01,0x00};//六轴算法
char acc_gyro_angle[5] = {0xFF,0xAA,0x02,0x0E,0x00};//指定输出加速度角速度角度


uint8_t RxBuffer[34];
uint8_t RxIndex = 0; // 用于跟踪接收到的数据数量
volatile uint8_t Uart5_Receive_buf; // 串口4接收中断数据存放的缓冲区
float pitch,roll,yaw;
float aX,aY,aZ;
float gX,gY,gZ;
uint8_t RxSucceeflag;
uint8_t Process_Status = 0;
int checkSum(uint8_t *buffer)
{
    uint8_t sum = 0;
    for (int i = 0; i < 10; i++) // 不包括最后一个字节（校验和）
    {
        sum += buffer[i];
    }
    if (sum == buffer[10]) return 1; // 比较计算出的校验和与实际的校验和
    return 0;
}

void jy61P_ALL_Calibration(void)
{
    UART_SendString(JY61P_UART, unlock, sizeof(unlock));
    Delay_ms(200);
    UART_SendString(JY61P_UART, all_to_zero, sizeof(all_to_zero));
    Delay_ms(3000);
    UART_SendString(JY61P_UART, SAVACALSW, sizeof(SAVACALSW));
}

void jy61P_Z_Calibration(void)
{
    UART_SendString(JY61P_UART, unlock, sizeof(unlock));
    Delay_ms(100);
    UART_SendString(JY61P_UART, yaw_to_zero, sizeof(yaw_to_zero));
    Delay_ms(100);
    UART_SendString(JY61P_UART, SAVACALSW, sizeof(SAVACALSW));
}

void jy61P_Init(void)
{
    jy61P_ALL_Calibration();
    // NVIC_ClearPendingIRQ(JY61P_UART_IRQN); //不希望运行两次中断函数，则可以在从中断函数返回之前调用NVIC_ClearPendingIRQ。
    NVIC_EnableIRQ(JY61P_UART_IRQN);
    
}

void JY61P_UART_IRQHandler(void)
{
    
    Uart5_Receive_buf = DL_UART_Main_receiveData(JY61P_UART);
    RxBuffer[RxIndex++] = Uart5_Receive_buf; // 将接收到的数据存储到缓冲区
    if (RxIndex == 2)
    {
      if (RxBuffer[0] == 0x55 && RxBuffer[1] == 0x51)RxSucceeflag = 1;
      else
      {
        RxIndex = 0;
        RxSucceeflag = 0;
        Process_Status = 0;
      }
    }
    if (RxSucceeflag == 1)
    {
      if (RxIndex >= 33)
      {
        RxIndex = 0;
        Process_Status = 1;
        uint8_t temp_buffer[20];
        if (RxBuffer[0] == 0x55 && RxBuffer[1] == 0x51)
        {
            memset(temp_buffer,0x00,sizeof(temp_buffer)); //清空数组
            for(int i=0; i<11; i++)
                temp_buffer[i] = RxBuffer[i];
            if(checkSum(temp_buffer)) //校验
            {
                int16_t aX_raw = (RxBuffer[3] << 8) | RxBuffer[2];
                int16_t aY_raw = (RxBuffer[5] << 8) | RxBuffer[4];
                int16_t aZ_raw = (RxBuffer[7] << 8) | RxBuffer[6];

                aX = (float)aX_raw / 32768.0 * 16 * 9.8;
                aY = (float)aY_raw / 32768.0 * 16 * 9.8;
                aZ = (float)aZ_raw / 32768.0 * 16 * 9.8;
            }
        }
        if (RxBuffer[11] == 0x55 && RxBuffer[12] == 0x52)
        {
            memset(temp_buffer,0x00,sizeof(temp_buffer));
            for(int i=0; i<11; i++)
                temp_buffer[i] = RxBuffer[i+11];
            if(checkSum(temp_buffer)) //校验
            {
                int16_t gX_raw = (RxBuffer[14] << 8) | RxBuffer[13];
                int16_t gY_raw = (RxBuffer[16] << 8) | RxBuffer[15];
                int16_t gZ_raw = (RxBuffer[18] << 8) | RxBuffer[17];

                gX = (float)gX_raw / 32768.0 * 2000;
                gY = (float)gY_raw / 32768.0 * 2000;
                gZ = (float)gZ_raw / 32768.0 * 2000;
            }
        }
        if (RxBuffer[22] == 0x55 && RxBuffer[23] == 0x53)
        {
            memset(temp_buffer,0x00,sizeof(temp_buffer));
            for(int i=0; i<11; i++)
                temp_buffer[i] = RxBuffer[i+22];
            if(checkSum(temp_buffer)) //校验
            {
              int16_t roll_raw = (RxBuffer[25] << 8) | RxBuffer[24];
              int16_t pitch_raw = (RxBuffer[27] << 8) | RxBuffer[26];
              int16_t yaw_raw = (RxBuffer[29] << 8) | RxBuffer[28];

              roll = (float)roll_raw / 32768.0 * 180;
              pitch = (float)pitch_raw / 32768.0 * 180;
              yaw = (float)yaw_raw / 32768.0 * 180;
            }
        }
        memset(RxBuffer,0x00,sizeof(RxBuffer));
      }
    }
}




void OLED_showEulerAngle(void)
{
    OLED_Clear();
    OLED_Printf(0, 0, 8, "Roll:%.3f", roll);
    OLED_Printf(0, 16, 8, "Pitch:%.3f", pitch);
    OLED_Printf(0, 32, 8, "Yaw:%.3f", yaw);
    OLED_Printf(0, 48, 8, "is_OK:%d", Process_Status);
    OLED_Update();
}

void OLED_showGryo(void)
{
    OLED_Clear();
    OLED_Printf(0, 0, 8, "gX:%.3f", gX);
    OLED_Printf(0, 16, 8, "gY:%.3f", gY);
    OLED_Printf(0, 32, 8, "gZ:%.3f", gZ);
    OLED_Printf(0, 48, 8, "is_OK:%d", Process_Status);
    OLED_Update();
}
 
void OLED_showAcc(void)
{
    OLED_Clear();
    OLED_Printf(0, 0, 8, "aX:%.3f", aX);
    OLED_Printf(0, 16, 8, "aY:%.3f", aY);
    OLED_Printf(0, 32, 8, "aZ:%.3f", aZ);
    OLED_Printf(0, 48, 8, "is_OK:%d", Process_Status);
    OLED_Update();
}