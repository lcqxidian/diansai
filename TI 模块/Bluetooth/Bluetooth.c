

#include "Bluetooth.h"
#include "ti/driverlib/dl_uart_main.h"

#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

volatile char receiveData;


void Bluetooth_Init(void)
{   
    NVIC_ClearPendingIRQ(Bluetooth_INST_INT_IRQN);
    NVIC_EnableIRQ(Bluetooth_INST_INT_IRQN);
}

void Bluetooth_INST_IRQHandler(void)
{
    
    receiveData = DL_UART_Main_receiveData(Bluetooth_INST);

}


    