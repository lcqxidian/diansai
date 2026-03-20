#include "gray_detection.h"
#include "stm32f4xx.h"

/* 私有宏定义 ----------------------------------------------------------------------------------*/
#define GPIO_PORT_I2C    GPIOA                   /* GPIO端口 */
#define RCC_I2C_PORT     RCC_AHB1Periph_GPIOA    /* GPIO端口时钟 */
#define I2C_SCL_PIN      GPIO_Pin_0              /* 连接到SCL时钟线的GPIO */
#define I2C_SDA_PIN      GPIO_Pin_1              /* 连接到SDA数据线的GPIO */

#define I2C_SCL_1()      GPIO_SetBits(GPIO_PORT_I2C, I2C_SCL_PIN)   /* SCL = 1 */
#define I2C_SCL_0()      GPIO_ResetBits(GPIO_PORT_I2C, I2C_SCL_PIN) /* SCL = 0 */

#define I2C_SDA_1()      GPIO_SetBits(GPIO_PORT_I2C, I2C_SDA_PIN)   /* SDA = 1 */
#define I2C_SDA_0()      GPIO_ResetBits(GPIO_PORT_I2C, I2C_SDA_PIN) /* SDA = 0 */

#define I2C_SDA_READ()   GPIO_ReadInputDataBit(GPIO_PORT_I2C, I2C_SDA_PIN)  /* 读取SDA数据状态 */

/* 私有变量定义 ------------------------------------------------------------------------------*/
 uint16_t i=19;
 uint8_t ack ;
static uint16_t tmp_cnt;
/* 私有函数声明 ------------------------------------------------------------------------------*/
static void I2C_GPIO_Configuration(void);
static void i2c_Delay(void);

/* 私有函数实现 ------------------------------------------------------------------------------*/





void nNVIC_Init(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;

    // 设置中断优先级分组为 2（支持最多 16 个抢占优先级）
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

//    // USART1 中断配置
//    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;                 // 设置串口1为中断源
//    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;         // 抢占优先级为1
//    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;                // 副优先级为0
//    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;                   // 使能串口1中断
//    NVIC_Init(&NVIC_InitStructure);                                   // 初始化中断寄存器

    // TIM2 中断配置
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;                   // 设置定时器2为中断源
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;         // 抢占优先级为3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;                // 副优先级为0
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;                   // 使能定时器2中断
    NVIC_Init(&NVIC_InitStructure);                                   // 初始化中断寄存器
}



void TIM2_Configuration(void)
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    TIM_DeInit(TIM2);
    
    TIM_TimeBaseStructure.TIM_Period = 20000;            // 20ms
    TIM_TimeBaseStructure.TIM_Prescaler = 84 - 1;         // 假设主频为 168MHz，则 168MHz / 84 = 2MHz => 1us
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM2, ENABLE);
}

u8 data_1;



void TIM2_IRQHandler(void) // 10ms
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
    {
        gray_state.state = pca9555_read_bit12(0x20 << 1); // 通过I2C方式读取12路灰度传感器数据
        gpio_input_check_channel_12_linewidth_10mm();      // 针对10mm引导线的偏差提取
//        gpio_input_check_channel_12_linewidth_20mm();      // 针对20mm引导线的偏差提取
        
        TIM_ClearITPendingBit(TIM2, TIM_FLAG_Update);
    }
}


/**********************************************************************************************
 * 函数名称：static void I2C_GPIO_Configuration(void)
 *
 * 功能描述：初始化I2C使用的GPIO引脚
 *
 * 返回值：无
 *
 * 特别说明：设置SCL和SDA为开漏输出模式，并启用内部上拉电阻
 *********************************************************************************************/
static void I2C_GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_I2C_PORT, ENABLE);  /* 启用GPIO时钟 */

    GPIO_InitStructure.GPIO_Pin = I2C_SCL_PIN | I2C_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;  /* 设置为输出模式 */
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD; /* 开漏输出 */
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; /* 引脚速度 */
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;   /* 上拉 */
    GPIO_Init(GPIO_PORT_I2C, &GPIO_InitStructure);

    /* 发送一个停止信号, 初始化I2C总线 */
    i2c_Stop();
}

/**********************************************************************************************
 * 函数名称：static void i2c_Delay(void)
 *
 * 功能描述：简单的软件延时函数
 *
 * 返回值：无
 *
 * 特别说明：循环次数可能需要根据实际系统时钟进行调整
 *********************************************************************************************/
static void i2c_Delay(void)
{
    uint8_t i;

    for (i = 0; i < 10; i++);
}

void i2c_Start(void)
{
	/* 当SCL高电平时，SDA出现一个下跳沿表示I2C总线启动信号 */
	I2C_SDA_1();
	I2C_SCL_1();
	i2c_Delay();
	I2C_SDA_0();
	i2c_Delay();
	I2C_SCL_0();
	i2c_Delay();
}

/**********************************************************************************************
 *名    称：void i2c_Stop(void)
 *
 *参    数：无
 *
 *返 回 值：无
 *
 *描    述：发送终止信号
 *********************************************************************************************/
void i2c_Stop(void)
{
	/* 当SCL高电平时，SDA出现一个上跳沿表示I2C总线停止信号 */
	I2C_SDA_0();
	I2C_SCL_1();
	i2c_Delay();
	I2C_SDA_1();
}

/**********************************************************************************************
 *名    称：void i2c_SendByte(uint8_t _ucByte)
 *
 *参    数： \param  uint8_t _ucByte   //被发送的数据
 *
 *返 回 值：无
 *
 *描    述：向I2C总线设备发送8bit数据
 *********************************************************************************************/
void i2c_SendByte(uint8_t _ucByte)
{
	uint8_t i;

	/* 先发送字节的高位bit7 */
	for (i = 0; i < 8; i++)
	{		
		if (_ucByte & 0x80)
		{
			I2C_SDA_1();
		}
		else
		{
			I2C_SDA_0();
		}
		i2c_Delay();
		I2C_SCL_1();
		i2c_Delay();	
		I2C_SCL_0();
		if (i == 7)
		{
			 I2C_SDA_1(); // 释放总线
		}
		_ucByte <<= 1;	/* 左移一个bit */
		i2c_Delay();
	}
}

/**********************************************************************************************
 *名    称：uint8_t i2c_ReadByte(uint8_t Ack)
 *
 *参    数：uint8_t Ack   1为ACK信号，0为NACK信号
 *
 *返 回 值：value  通过I2C总线读取的数据
 *
 *描    述：从I2C总线设备读取8bit数据
 *********************************************************************************************/
uint8_t i2c_ReadByte(uint8_t Ack)
{
	uint8_t i;
	uint8_t value;

	/* 读到第1个bit为数据的bit7 */
	value = 0;
	for (i = 0; i < 8; i++)
	{
		value <<= 1;
		I2C_SCL_1();
		i2c_Delay();
		if (I2C_SDA_READ())
		{
			value++;
		}
		I2C_SCL_0();
		i2c_Delay();
	}
	if(Ack)
	{
		i2c_Ack();
	}
	else
	{
		i2c_NAck();
	}
	return value;
}

/**********************************************************************************************
 *名    称：uint8_t i2c_WaitAck(void)
 *
 *参    数：无
 *
 *返 回 值：re  返回0表示正确应答，1表示无器件响应
 *
 *描    述：产生一个时钟，并读取器件的ACK应答信号
 *********************************************************************************************/
uint8_t i2c_WaitAck(void)
{
	uint8_t re;

	I2C_SDA_1();	/* CPU释放SDA总线 */
	i2c_Delay();
	I2C_SCL_1();	/* CPU驱动SCL = 1, 此时器件会返回ACK应答 */
	i2c_Delay();
	if (I2C_SDA_READ())	/* CPU读取SDA口线状态 */
	{
		re = 1;
	}
	else
	{
		re = 0;
	}
	I2C_SCL_0();
	i2c_Delay();
	return re;
}

/**********************************************************************************************
 *名    称：void i2c_Ack(void)
 *
 *参    数：无
 *
 *返 回 值：无
 *
 *描    述：产生一个ACK信号
 *********************************************************************************************/
void i2c_Ack(void)
{
	I2C_SDA_0();	/* CPU驱动SDA = 0 */
	i2c_Delay();
	I2C_SCL_1();	/* CPU产生1个时钟 */
	i2c_Delay();
	I2C_SCL_0();
	i2c_Delay();
	I2C_SDA_1();	/* CPU释放SDA总线 */
}

/**********************************************************************************************
 *名    称：void i2c_NAck(void)
 *
 *参    数：无
 *
 *返 回 值：无
 *
 *描    述：产生1个NACK信号
 *********************************************************************************************/
void i2c_NAck(void)
{
	I2C_SDA_1();	/* CPU驱动SDA = 1 */
	i2c_Delay();
	I2C_SCL_1();	/* CPU产生1个时钟 */
	i2c_Delay();
	I2C_SCL_0();
	i2c_Delay();	
}

/**********************************************************************************************
 *名    称：uint8_t i2c_CheckDevice(uint8_t _Address)
 *
 *参    数： \param  uint8_t _Address  器件地址
 * 
 *返 回 值：ucAck  返回值 0 表示正确， 返回1表示未探测到
 *
 *描    述：检测I2C总线设备，CPU向发送设备地址，然后读取设备应答来判断该设备是否存在
 *********************************************************************************************/
uint8_t i2c_CheckDevice(uint8_t _Address)
{
	uint8_t ucAck;

	I2C_GPIO_Configuration();		/* 配置GPIO */
	
	i2c_Start();		/* 发送启动信号 */

	/* 发送设备地址+读写控制bit（0 = w， 1 = r) bit7 先传 */
	i2c_SendByte(_Address | I2C_WR);
	ucAck = i2c_WaitAck();	/* 检测设备的ACK应答 */

	i2c_Stop();			/* 发送停止信号 */

	return ucAck;
}
/* 文件结束 ---------------------------------------------------------------------------------*/






uint8_t flag = 0;

uint16_t pcf8575_read_bit12(uint8_t slave_num)
{ 
    uint8_t hdata, ldata;
    uint16_t bit12;
    
    i2c_Start();
    i2c_SendByte(slave_num | HOST_READ_COMMAND);
    ack = i2c_WaitAck();
    flag = ack;
    ldata = i2c_ReadByte(1);
    hdata = i2c_ReadByte(0);
    i2c_Stop();
    
    bit12 = (uint16_t)(hdata << 8 | ldata) & 0x0fff;
    return bit12;
}

uint16_t pca9555_read_bit12(uint8_t slave_num)
{ 
    uint8_t hdata, ldata;
    uint16_t bit12;
    
    i2c_Start();
    i2c_SendByte(slave_num);            // 发送从机地址
    i2c_WaitAck();
    i2c_SendByte(INPUT_PORT_REGISTER0); // 发送输入寄存器地址
    i2c_WaitAck();
    
    i2c_Start(); /* 重新发送开始信号 */
    i2c_SendByte(slave_num | HOST_READ_COMMAND); // 发送读命令
    i2c_WaitAck();
    
    ldata = i2c_ReadByte(1);
    hdata = i2c_ReadByte(0);
    i2c_Stop();
    
    bit12 = (uint16_t)(hdata << 8 | ldata) & 0x0fff;
    return bit12;
}












_gray_state gray_state; 

float gray_status[2]={0},gray_status_backup[2][20]={0};//灰度传感器状态与历史值
uint32_t gray_status_worse=0;	//灰度管异常状态计数器






/***************************************************
函数名: void gpio_input_check_channel_12_linewidth_10mm(void)
说明:	12路灰度管gpio检测
入口:	无
出口:	无
备注:	无
作者:	无名创新
****************************************************/
void gpio_input_check_channel_12_linewidth_10mm(void)
{	
	for( i=19;i>0;i--)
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
	
	tmp_cnt=0;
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



void gpio_input_check_channel_12_linewidth_20mm(void)
{
	for(i=19;i>0;i--)
	{
		gray_status_backup[1][i]=gray_status_backup[1][i-1];
	}
	gray_status_backup[1][0]=gray_status[1];
	switch(gray_state.state)
	{
		case 0x0001:gray_status[1]=-11; break;									//000000000001b
		case 0x0003:gray_status[1]=-10; break;									//000000000011b
		case 0x0002:gray_status[1]=-9;  break;									//000000000010b
		case 0x0007:gray_status[1]=-9;  break;									//000000000111b
		case 0x0006:gray_status[1]=-8;  break;									//000000000110b
		case 0x0004:gray_status[1]=-7;  break;									//000000000100b
		case 0x000E:gray_status[1]=-7;  break;									//000000001110b
		case 0x000C:gray_status[1]=-6;  break;									//000000001100b
		case 0x0008:gray_status[1]=-5;  break;									//000000001000b
		case 0x001C:gray_status[1]=-5;  break;									//000000011100b
		case 0x0018:gray_status[1]=-4;  break;									//000000011000b
		case 0x0010:gray_status[1]=-3;  break;									//000000010000b
		case 0x0038:gray_status[1]=-3;  break;									//000000111000b
		case 0x0030:gray_status[1]=-2;  break;									//000000110000b
		case 0x0020:gray_status[1]=-1;  break;									//000000100000b
		case 0x0070:gray_status[1]=-1;  break;									//000001110000b
		case 0x0060:gray_status[1]= 0;  break;									//000001100000b
		case 0x0040:gray_status[1]= 1;  break;									//000001000000b
		case 0x00E0:gray_status[1]= 1;  break;									//000011100000b
		case 0x00C0:gray_status[1]= 2;  break;									//000011000000b
		case 0x0080:gray_status[1]= 3;  break;									//000010000000b
		case 0x01C0:gray_status[1]= 3;  break;									//000111000000b
		case 0x0180:gray_status[1]= 4;  break;									//000110000000b
		case 0x0100:gray_status[1]= 5;  break;									//000100000000b
		case 0x0380:gray_status[1]= 5;  break;									//001110000000b
		case 0x0300:gray_status[1]= 6;  break;									//001100000000b
		case 0x0200:gray_status[1]= 7;  break;									//001000000000b
		case 0x0700:gray_status[1]= 7;  break;									//011100000000b
		case 0x0600:gray_status[1]= 8;  break;									//011000000000b
		case 0x0400:gray_status[1]= 9;  break;									//010000000000b
		case 0x0E00:gray_status[1]= 9;  break;									//111000000000b
		case 0x0C00:gray_status[1]= 10; break;									//110000000000b
		case 0x0800:gray_status[1]= 11; break;									//100000000000b
		case 0x0000:
		default://其它特殊情况单独判断
		{
			gray_status[1]=0;
		}
	}	
	
}


