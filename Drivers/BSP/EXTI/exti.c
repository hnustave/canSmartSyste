/**
 ****************************************************************************************************
 * @file        exti.c
 * @author      HNUST
 * @version     V1.0
 * @date        2024-07-21
 * @brief       EBD-A23 HAL库版外部中断驱动例程
 * @license     Copyright (c) 2024, 湖南科技大学计算机学院
 ****************************************************************************************************
 */

#include "./BSP/EXTI/exti.h"
#include "./BSP/KEY/key.h"
#include "./BSP/LED/led.h"
#include "./BSP/NEC_Infrared/nec_Infrared.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/sys/sys.h"
#include "TIM2_timer.h"
#include "FreeRTOS.h"
#include "task.h"


extern key_t keys[4];

/**
 * @brief       KEY0 外部中断服务程序
 * @param       无
 * @retval      无
 */
void KEY1_INT_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(KEY1_INT_GPIO_PIN); /* 调用中断处理公用函数 清除KEY0所在中断线 的中断标志位 */
    __HAL_GPIO_EXTI_CLEAR_IT(KEY1_INT_GPIO_PIN); /* HAL库默认先清中断再处理回调，退出时再清一次中断，避免按键抖动误触发 */
}

/**
 * @brief       KEY1 外部中断服务程序
 * @param       无
 * @retval      无
 */
void KEY2_INT_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(KEY2_INT_GPIO_PIN); /* 调用中断处理公用函数 清除KEY1所在中断线 的中断标志位，中断下半部在HAL_GPIO_EXTI_Callback执行 */
    __HAL_GPIO_EXTI_CLEAR_IT(KEY2_INT_GPIO_PIN); /* HAL库默认先清中断再处理回调，退出时再清一次中断，避免按键抖动误触发 */
}

/**
 * @brief       KEY2 外部中断服务程序
 * @param       无
 * @retval      无
 */
void KEY3_INT_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(KEY3_INT_GPIO_PIN); /* 调用中断处理公用函数 清除KEY1所在中断线 的中断标志位，中断下半部在HAL_GPIO_EXTI_Callback执行 */
    __HAL_GPIO_EXTI_CLEAR_IT(KEY3_INT_GPIO_PIN); /* HAL库默认先清中断再处理回调，退出时再清一次中断，避免按键抖动误触发 */
}

/**
 * @brief       KEY3 外部中断服务程序
 * @param       无
 * @retval      无
 */
void KEY4_INT_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(KEY4_INT_GPIO_PIN); /* 调用中断处理公用函数 清除KEY1所在中断线 的中断标志位，中断下半部在HAL_GPIO_EXTI_Callback执行 */
    __HAL_GPIO_EXTI_CLEAR_IT(KEY4_INT_GPIO_PIN); /* HAL库默认先清中断再处理回调，退出时再清一次中断，避免按键抖动误触发 */
}



/**
 * @brief       中断服务程序中需要做的事情
                在HAL库中所有的外部中断服务函数都会调用此函数
 * @param       GPIO_Pin:中断引脚号
 * @retval      无
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_11)
    {
        NEC_Infrared_IRQHandler();
        return ;
    }
    // uint32_t currentTick = xTaskGetTickCountFromISR();
    // while(xTaskGetTickCountFromISR() - currentTick < 20) ;
    switch (GPIO_Pin)
    {  
        case KEY1_INT_GPIO_PIN:
            if (KEY1 == 0) {
                if (keys[0].mode == KEY_MODE_OFF) {  // 第一次按下
                    keys[0].mode = KEY_MODE_SHORT;  // 进入短按模式
                    keys[0].preTick = xTaskGetTickCountFromISR();  // 记录按下时
                }else if (keys[0].mode==KEY_MODE_SHORT || keys[0].mode==KEY_MODE_LONG) {
                    keys[0].mode = KEY_MODE_DOUBLE;  // 进入双击模式
                    keys[0].preTick = xTaskGetTickCountFromISR();  // 记录第二次按下时
                }
                keys[0].Pull = 0;
                keys[0].ctrl = false; //单键
            }
            break;
        case KEY2_INT_GPIO_PIN:
            if (KEY2 == 0)
            {
                if (keys[1].mode == KEY_MODE_OFF) {  // 第一次按下
                    keys[1].mode = KEY_MODE_SHORT;  // 进入短按模式
                    keys[1].preTick = xTaskGetTickCountFromISR();  // 记录按下时
                }else if (keys[1].mode==KEY_MODE_SHORT || keys[1].mode==KEY_MODE_LONG) {
                    keys[1].mode = KEY_MODE_DOUBLE;  // 进入双击模式
                    keys[1].preTick = xTaskGetTickCountFromISR();  // 记录第二次按下时
                }
                keys[1].Pull = 0;
                keys[1].ctrl = false;
            }
            break;
        case KEY3_INT_GPIO_PIN:
            if (KEY3 == 0)
            {
                if (keys[2].mode == KEY_MODE_OFF) {  // 第第一次按下
                    keys[2].mode = KEY_MODE_SHORT;  // 进入短按模式
                    keys[2].preTick = xTaskGetTickCountFromISR();  // 记录按下时
                }else if (keys[2].mode==KEY_MODE_SHORT || keys[2].mode==KEY_MODE_LONG) {
                    keys[2].mode = KEY_MODE_DOUBLE;
                    keys[2].preTick = xTaskGetTickCountFromISR(); // 记录第二次按下时
                }
                keys[2].Pull = 0;
                keys[2].ctrl = false;
            }
            break;
        case KEY4_INT_GPIO_PIN:
            if (KEY4 == 0)
            {
                if (keys[3].mode == KEY_MODE_OFF) {  // 第一次按下
                    keys[3].mode = KEY_MODE_SHORT;  // 进入短按模式
                    keys[3].preTick = xTaskGetTickCountFromISR();  // 记录按下时
                }else if (keys[3].mode==KEY_MODE_SHORT || keys[3].mode==KEY_MODE_LONG) {
                    keys[3].mode = KEY_MODE_DOUBLE;  // 进入双击模式
                    keys[3].preTick = xTaskGetTickCountFromISR();  // 记录第二次按下时
                }
                keys[3].Pull = 0;
                keys[3].ctrl = false;
            }
            break;
    }
}

/**
 * @brief       外部中断初始化程序
 * @param       无
 * @retval      无
 */
void extix_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;

    KEY1_INT_GPIO_CLK_ENABLE(); /* KEY时钟使能 */

    gpio_init_struct.Pin = ((uint16_t)0x000F);    /* Key1-Key4*/
    gpio_init_struct.Mode = GPIO_MODE_IT_FALLING; /* 下升沿触发 */
    gpio_init_struct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(KEY1_INT_GPIO_PORT, &gpio_init_struct); /* KEY配置为下降沿触发中断 */

    HAL_NVIC_SetPriority(KEY1_INT_IRQn, 0, 2); /* 抢占0，子优先级2 */
    HAL_NVIC_EnableIRQ(KEY1_INT_IRQn);         /* 使能中断线0 */

    HAL_NVIC_SetPriority(KEY2_INT_IRQn, 1, 2); /* 抢占1，子优先级2 */
    HAL_NVIC_EnableIRQ(KEY2_INT_IRQn);         /* 使能中断线1 */

    HAL_NVIC_SetPriority(KEY3_INT_IRQn, 2, 2); /* 抢占2，子优先级2 */
    HAL_NVIC_EnableIRQ(KEY3_INT_IRQn);         /* 使能中断线2 */

    HAL_NVIC_SetPriority(KEY4_INT_IRQn, 3, 2); /* 抢占2，子优先级3 */
    HAL_NVIC_EnableIRQ(KEY4_INT_IRQn);         /* 使能中断线3 */
}
