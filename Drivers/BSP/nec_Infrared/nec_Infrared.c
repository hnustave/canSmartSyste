#include "nec_Infrared.h"
#include "./SYSTEM/usart/usart.h"
#include "stm32f1xx_hal.h"

u8 InfraredRecvData[4];
u8 InfraredRecvState = 0;

#define NEC_IR HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11)


uint32_t Infrared_GetTime_L(void)
{
    TIM3->CNT = 0;
    while (!NEC_IR)
    {
    }
    return TIM3->CNT;
}

/* 测量高电平持续时间 */
uint32_t Infrared_GetTime_H(void)
{
    TIM3->CNT = 0;
    while (NEC_IR)
    {
    }
    return TIM3->CNT;
}

/* 红外接收初始化（PC11 外部中断） */
void Infrared_RecvInit(void)
{
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 1, 1);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

void NEC_Infrared_IRQHandler(void)
{
    uint32_t time;
    uint8_t i, j, data;
    // 引导码低电平
    time = Infrared_GetTime_L();
    if (time < 7000 || time > 10000)
        return;
    // 引导码高电平
    time = Infrared_GetTime_H();
    if (time < 3000 || time > 5500)
        return;

    // 解码 32 位数据
    for (i = 0; i < 4; i++)
    {
        data = 0;
        for (j = 0; j < 8; j++)
        {
            time = Infrared_GetTime_L();
            if (time < 400 || time > 700)
                return;

            time = Infrared_GetTime_H();
            if (time > 1400 && time < 1800) // 逻辑 1
            {
                data >>= 1;
                data |= 0x80;
            }
            else if (time > 400 && time < 700) // 逻辑 0
            {
                data >>= 1;
            }
            else
            {
                return;
            }
        }
        InfraredRecvData[i] = data;
    }
    InfraredRecvState = 1;
}



// /* 外部中断回调：直接解码 NEC 协议 */
// void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
// {
    // uint32_t time;
    // uint8_t i, j, data;
    // if (GPIO_Pin == GPIO_PIN_11)
    // {
    //     // 引导码低电平
    //     time = Infrared_GetTime_L();
    //     if (time < 7000 || time > 10000)
    //         return;
    //     // 引导码高电平
    //     time = Infrared_GetTime_H();
    //     if (time < 3000 || time > 5500)
    //         return;

    //     // 解码 32 位数据
    //     for (i = 0; i < 4; i++)
    //     {
    //         data = 0;
    //         for (j = 0; j < 8; j++)
    //         {
    //             time = Infrared_GetTime_L();
    //             if (time < 400 || time > 700)
    //                 return;

    //             time = Infrared_GetTime_H();
    //             if (time > 1400 && time < 1800) // 逻辑 1
    //             {
    //                 data >>= 1;
    //                 data |= 0x80;
    //             }
    //             else if (time > 400 && time < 700) // 逻辑 0
    //             {
    //                 data >>= 1;
    //             }
    //             else
    //             {
    //                 return;
    //             }
    //         }
    //         InfraredRecvData[i] = data;
    //     }
    //     InfraredRecvState = 1;
    // }
// }
