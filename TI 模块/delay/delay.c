/*
 * Delay.c
 *
 *  Created on: Feb 22, 2025
 *      Author: Soki
 */

#include "delay.h"

//CPUCLK_FREQ 32000000     32000000/1000 = 32000 ->1ms 
void Delay_ms(uint32_t ms)
{
    while(ms--)
    {
        delay_cycles(CPUCLK_FREQ/1000);
    }
}
 
void Delay_us(uint32_t us)
{
    while(us--)
    {
        delay_cycles(CPUCLK_FREQ/1000000);
    }
}
