#ifndef __TIM2_TIMER_H
#define __TIM2_TIMER_H

#include "stm32f1xx_hal.h"


extern TIM_HandleTypeDef htim2;
extern uint16_t tim2_ovf;

void MX_TIM2_Init(void);
uint32_t TIM2_GetMs32(void);
void TIM2_DelayMs(uint32_t ms);

#endif

