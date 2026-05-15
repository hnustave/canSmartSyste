#include "stm32f1xx_hal.h"

extern void Error_Handler(void);

TIM_HandleTypeDef htim2;
volatile uint16_t tim2_ovf = 0; // 溢出计数（高16位)
TIM_MasterConfigTypeDef sMasterConfig;

void MX_TIM2_Init(void)
{
    __HAL_RCC_TIM2_CLK_ENABLE();

    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 72 - 1; // 72MHz/7200 = 10kHz -> 0.1ms/计数
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 1000 - 1; // TIM2在该芯片上是16位
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
    {
        Error_Handler();
    }
    

    sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;       
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_ENABLE; // 开启主从模式
    if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }

    HAL_NVIC_SetPriority(TIM2_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);

    HAL_TIM_Base_Start_IT(&htim2); // 关键：启动更新中断
}


// TIM2中断入口
void TIM2_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim2);
}

// 返回32位毫秒时间戳（约49天回绕）
uint32_t TIM2_GetMs32(void)
{
    return (tim2_ovf * 65536 + TIM2->CNT) / 10;
}

void TIM2_DelayMs(uint32_t ms)
{
    uint32_t start = TIM2_GetMs32();
    while (TIM2_GetMs32() - start < ms)
        ;
}