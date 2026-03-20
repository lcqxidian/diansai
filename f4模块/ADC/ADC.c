#include "stm32f4xx.h"
#include "stm32f4xx_adc.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"

void  Adc_Init(void)
{  
      GPIO_InitTypeDef GPIO_InitStructure;
       ADC_CommonInitTypeDef ADC_CommonInitStructure;
        ADC_InitTypeDef ADC_InitStructure;

        RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); // 修改为GPIOA时钟
       RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1; // PA1保持Pin_1定义
      GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
      GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
      GPIO_Init(GPIOA, &GPIO_InitStructure);    // 修改为GPIOA初始化
                
                RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,ENABLE);       //ADC1??
                RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,DISABLE);    //????       
                
                ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;//????
                ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;//???????????5???
                ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled; //DMA??
                ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div6;//???4???ADCCLK=PCLK2/6=84/6=14Mhz,ADC??????  
                ADC_CommonInit(&ADC_CommonInitStructure);//???
                
                ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;//12???
                ADC_InitStructure.ADC_ScanConvMode = DISABLE;//?????       
                ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;//??????
                ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;//??????,??????
                ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;//???  
                ADC_InitStructure.ADC_NbrOfConversion = 1;//1????????? ??????????1 
                ADC_Init(ADC1, &ADC_InitStructure);//ADC???
                ADC_Cmd(ADC1, ENABLE);//??AD???     
}

u16 Get_Adc(u8 ch)   
{
        //Sets the specified ADC rule group channel, one sequence, and sampling time
        //????ADC??????,????,????
                                                                                                                                   
        //ADC1,ADC??,?????480??
        ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_480Cycles );
  //Enable the specified ADC1 software transformation startup function  
  //?????ADC1?????????    
        ADC_SoftwareStartConv(ADC1);
        //Wait for the conversion to finish
  //??????        
        while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));
        //Returns the result of the last ADC1 rule group conversion
        //??????ADC1????????
        return ADC_GetConversionValue(ADC1);    
}


