#include "ti_msp_dl_config.h"      /* Board_init() 原型就靠它 */
#include <ti/driverlib/dl_gpio.h>  /* DL_GPIO_* API 原型 */
#include <ti/driverlib/dl_timerg.h>
#include "gray_detection.h"
#include "delay.h"


_gray_state gray_state; 

float gray_status[2]={0},gray_status_backup[2][20]={0};//灰度传感器状态与历史值
uint32_t gray_status_worse=0;	//灰度管异常状态计数器


/***************************************************
函数名: void gpio_input_check_channel_12(void)
说明:	12路灰度管gpio检测
入口:	无
出口:	无
备注:	无
作者:	无名创新
****************************************************/
void gpio_input_check_channel_12(void)
{
   // 修改后的读取GPIO代码
   gray_state.gray.bit1 = DL_GPIO_readPins(Gray_Gray0_PORT, Gray_Gray0_PIN)>0 ? 1 : 0;
   gray_state.gray.bit2 = DL_GPIO_readPins(Gray_Gray1_PORT, Gray_Gray1_PIN)>0 ? 1 : 0;
   gray_state.gray.bit3 = DL_GPIO_readPins(Gray_Gray2_PORT, Gray_Gray2_PIN)>0 ? 1 : 0;
   gray_state.gray.bit4 = DL_GPIO_readPins(Gray_Gray3_PORT, Gray_Gray3_PIN)>0 ? 1 : 0;
   gray_state.gray.bit5 = DL_GPIO_readPins(Gray_Gray4_PORT, Gray_Gray4_PIN)>0 ? 1 : 0;
   gray_state.gray.bit6 = DL_GPIO_readPins(Gray_Gray5_PORT, Gray_Gray5_PIN)>0 ? 1 : 0;
   gray_state.gray.bit7 = DL_GPIO_readPins(Gray_Gray6_PORT, Gray_Gray6_PIN)>0 ? 1 : 0;
   gray_state.gray.bit8 = DL_GPIO_readPins(Gray_Gray7_PORT, Gray_Gray7_PIN)>0 ? 1 : 0;
   gray_state.gray.bit9 = DL_GPIO_readPins(Gray_Gray8_PORT, Gray_Gray8_PIN)>0 ? 1 : 0;
   gray_state.gray.bit10 = DL_GPIO_readPins(Gray_Gray9_PORT, Gray_Gray9_PIN)>0 ? 1 : 0;
   gray_state.gray.bit11 = DL_GPIO_readPins(Gray_Gray10_PORT, Gray_Gray10_PIN)>0 ? 1 : 0;
   gray_state.gray.bit12 = DL_GPIO_readPins(Gray_Gray11_PORT, Gray_Gray11_PIN)>0 ? 1 : 0;
	for(uint16_t i=19;i>0;i--)
	{
		gray_status_backup[0][i]=gray_status_backup[0][i-1];
	}
	gray_status_backup[0][0]=gray_status[0];
	switch(gray_state.state)
	{
		case 0x0001:gray_status[0]=-11;gray_status_worse/=2;break;									//000000000001b
		case 0x0003:gray_status[0]=-10;gray_status_worse/=2;break;									//000000000011b
	  case 0x0002:gray_status[0]=-9;	gray_status_worse/=2;break;									//000000000010b
		case 0x0006:gray_status[0]=-8;	gray_status_worse/=2;break;									//000000000110b
		case 0x0004:gray_status[0]=-7;	gray_status_worse/=2;break;									//000000000100b
		case 0x000C:gray_status[0]=-6;	gray_status_worse/=2;break;									//000000001100b
		case 0x0008:gray_status[0]=-5;	gray_status_worse/=2;break;									//000000001000b
		case 0x0018:gray_status[0]=-4;	gray_status_worse/=2;break;									//000000011000b
		case 0x0010:gray_status[0]=-3;	gray_status_worse/=2;break;									//000000010000b
		case 0x0030:gray_status[0]=-2;	gray_status_worse/=2;break;									//000000110000b
		case 0x0020:gray_status[0]=-1;	gray_status_worse/=2;break;									//000000100000b
		case 0x0060:gray_status[0]=0;		gray_status_worse/=2;break;									//000001100000b
		case 0x0040:gray_status[0]=1;		gray_status_worse/=2;break;									//000001000000b
		case 0x00C0:gray_status[0]=2;		gray_status_worse/=2;break;									//000011000000b
		case 0x0080:gray_status[0]=3;		gray_status_worse/=2;break;									//000010000000b
		case 0x0180:gray_status[0]=4;		gray_status_worse/=2;break;									//000110000000b
		case 0x0100:gray_status[0]=5;		gray_status_worse/=2;break;									//000100000000b
		case 0x0300:gray_status[0]=6;		gray_status_worse/=2;break;									//001100000000b
		case 0x0200:gray_status[0]=7;		gray_status_worse/=2;break;									//001000000000b
		case 0x0600:gray_status[0]=8;		gray_status_worse/=2;break;									//011000000000b
		case 0x0400:gray_status[0]=9;		gray_status_worse/=2;break;									//010000000000b
		case 0x0C00:gray_status[0]=10;	gray_status_worse/=2;break;									//110000000000b
		case 0x0800:gray_status[0]=11;	gray_status_worse/=2;break;									//100000000000b
		case 0x0000:gray_status[0]=gray_status_backup[0][0];gray_status_worse++;break; //00000000b
		default://其它特殊情况单独判断
		{
			gray_status[0]=gray_status_backup[0][0];
			gray_status_worse++;
		}
	}	
	
	static uint16_t tmp_cnt=0;
	switch(gray_state.state)//停止线检测
	{
		case 0x0030:tmp_cnt++;break;//000000110000b
		case 0x0020:tmp_cnt++;break;//000000100000b
		case 0x0060:tmp_cnt++;break;//000001100000b
		case 0x0040:tmp_cnt++;break;//000001000000b
		case 0x00C0:tmp_cnt++;break;//000011000000b
		case 0x00F0://000011110000b
		{
			if(tmp_cnt>=10)
			{
				tmp_cnt=0;	
			}
		}
		break;
	}		
}

