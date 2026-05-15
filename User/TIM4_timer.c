#include "stm32f1xx_hal.h"

extern void Error_Handler(void);

TIM_HandleTypeDef htim4;

void MX_TIM4_Init(void)
{
    __HAL_RCC_TIM4_CLK_ENABLE();

    htim4.Instance = TIM4;
    htim4.Init.Prescaler = 72 - 1; // 1ms
    htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim4.Init.Period = 1000 - 1;
    htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
    {
        Error_Handler();
    }

    HAL_NVIC_SetPriority(TIM4_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(TIM4_IRQn);

    // HAL_TIM_Base_Start_IT(&htim4); // 关键：启动更新中断
}

// TIM4中断入口
void TIM4_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim4);
}

// volatile uint16_t tim4_ovf = 0; // 溢出计数(高16位)
// TIM_ClockConfigTypeDef sClockSourceConfig;
// TIM_SlaveConfigTypeDef sSlaveConfig;

// void MX_TIM4_Init(void)
// {
//     __HAL_RCC_TIM4_CLK_ENABLE();

//     htim4.Instance = TIM4;
//     htim4.Init.Prescaler = 0; 
//     htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
//     htim4.Init.Period = 0xFFFF; // TIM4在该芯片上是16位
//     htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
//     htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
//     if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
//     {
//         Error_Handler();
//     }

//     sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL; 
//     if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
//     {
//         Error_Handler();
//     }

//     sSlaveConfig.SlaveMode = TIM_SLAVEMODE_EXTERNAL1; 
//     sSlaveConfig.InputTrigger = TIM_TS_ITR1;                   
//     sSlaveConfig.TriggerPolarity = TIM_TRIGGERPOLARITY_RISING; // 设置触发模式为上升沿
//     sSlaveConfig.TriggerPrescaler = TIM_TRIGGERPRESCALER_DIV1; // 设置无预分频
//     sSlaveConfig.TriggerFilter = 0x0;                          // 设置无滤波

//     if (HAL_TIM_SlaveConfigSynchronization(&htim4, &sSlaveConfig) != HAL_OK)
//     {
//         Error_Handler();
//     }

//     HAL_NVIC_SetPriority(TIM4_IRQn, 1, 0);
//     HAL_NVIC_EnableIRQ(TIM4_IRQn);

//     HAL_TIM_Base_Start_IT(&htim4); // 关键：启动更新中断
// }



// // TIM4中断入口
// void TIM4_IRQHandler(void)
// {
//     HAL_TIM_IRQHandler(&htim4);
// }

// // 返回32位毫秒时间戳（约49天回绕）
// uint32_t TIM4_GetMs32(void)
// {
//     return (tim4_ovf * 65536 + TIM4->CNT) / 10;
// }
