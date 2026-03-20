/*
 * SG90.h
 *
 *  Created on: Feb 19, 2025
 *      Author: Soki
 */

#ifndef INC_SG90_H_
#define INC_SG90_H_

#include "ti_msp_dl_config.h"

#define SG90_TIM         TIMG0
#define SG90_CHANNEL1    DL_TIMER_CC_0_INDEX
#define SG90_CHANNEL2    DL_TIMER_CC_1_INDEX
void SG90_Init(void);
void SG90_SetAngle(float angle, DL_TIMER_CC_INDEX SG90_CHANNEL);
#endif /* INC_SG90_H_ */
