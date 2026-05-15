#include "stm32f1xx_hal.h"



extern void Error_Handler(void);
TIM_HandleTypeDef htim1;

void MX_TIM1_Init(void)
{
    __HAL_RCC_TIM1_CLK_ENABLE();

    htim1.Instance = TIM1;
    htim1.Init.Prescaler = 7200 - 1; 
    htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim1.Init.Period = 10000 - 1;
    htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
    {
        Error_Handler();
    }

    HAL_NVIC_SetPriority(TIM1_UP_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(TIM1_UP_IRQn);

    HAL_TIM_Base_Start_IT(&htim1); // 关键：启动更新中断
}

// TIM1中断入口
void TIM1_UP_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim1);
}

// #include "stm32f1xx_hal.h"

// extern void Error_Handler(void);

// TIM_HandleTypeDef htim1;
// TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig;
// TIM_OC_InitTypeDef sConfigOC;

// void MX_TIM1_Init(void)
// {
//     __HAL_RCC_TIM1_CLK_ENABLE();
//     __HAL_RCC_AFIO_CLK_ENABLE();
//     __HAL_AFIO_REMAP_TIM1_ENABLE();

//     htim1.Instance = TIM1;
//     htim1.Init.Prescaler = 7200 - 1; // 72MHz= 1kHz -> 1us/计数
//     htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
//     htim1.Init.Period = 10000 - 1; 
//     htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
//     htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
//     if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
//     {
//         Error_Handler();
//     }

//     sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_ENABLE;
//     sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_ENABLE;
//     sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_1;
//     sBreakDeadTimeConfig.DeadTime = 0x7F; // 可调的死区时间值
//     sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
//     sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_LOW;
//     sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_ENABLE;
//     if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
//     {
//         Error_Handler();
//     }

//     sConfigOC.OCMode = TIM_OCMODE_PWM1;
//     sConfigOC.Pulse = 500; // 初始占空比50%
//     sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
//     sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
//     sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
//     sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
//     sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
//     if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
//     {
//         Error_Handler();
//     }

//     HAL_NVIC_SetPriority(TIM2_IRQn, 1, 0);
//     HAL_NVIC_EnableIRQ(TIM2_IRQn);

//     HAL_TIM_PWM_Start_IT(&htim1, TIM_CHANNEL_1);
// }

// void TIM1_IRQHandler(void)
// {
//     HAL_TIM_IRQHandler(&htim1);
// }

// void PWM_task(void *pvParameters)
// {
//     (void)pvParameters;
//     GPIO_InitTypeDef gpio_init_struct;
//     gpio_init_struct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
//     gpio_init_struct.Mode = GPIO_MODE_AF_PP;       /* 推挽输出 */
//     gpio_init_struct.Pull = GPIO_PULLUP;           /* 上拉 */
//     gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
//     HAL_GPIO_Init(GPIOE, &gpio_init_struct);
//     LEDSEL(1);
//     while(1)
//     {
//         for (int i = 0; i < 1000; i++)
//         {
//             __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, i);
//             vTaskDelay(1);
//         }
//         for (int i = 1000; i > 0; i--)
//         {
//             __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, i);
//             vTaskDelay(1);
//         }
//     }
// }
