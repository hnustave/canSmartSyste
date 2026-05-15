/**
 ****************************************************************************************************
 * @file        exti.h
 * @author      HNUST
 * @version     V1.0
 * @date        2024-07-21
 * @brief       外部中断驱动例程头文件
 * @license     Copyright (c) 2024, 湖南科技大学计算机学院
 ****************************************************************************************************
 */

#ifndef __EXTI_H
#define __EXTI_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 引脚 和 中断编号 & 中断服务函数 定义 */

#define KEY1_INT_GPIO_PORT GPIOC
#define KEY1_INT_GPIO_PIN  GPIO_PIN_0
#define KEY1_INT_GPIO_CLK_ENABLE()    \
    do {                              \
        __HAL_RCC_GPIOC_CLK_ENABLE(); \
    } while (0) /* PC口时钟使能 */
#define KEY1_INT_IRQn       EXTI0_IRQn
#define KEY1_INT_IRQHandler EXTI0_IRQHandler

#define KEY2_INT_GPIO_PORT  GPIOC
#define KEY2_INT_GPIO_PIN   GPIO_PIN_1
#define KEY2_INT_GPIO_CLK_ENABLE()    \
    do {                              \
        __HAL_RCC_GPIOC_CLK_ENABLE(); \
    } while (0) /* PC口时钟使能 */
#define KEY2_INT_IRQn       EXTI1_IRQn
#define KEY2_INT_IRQHandler EXTI1_IRQHandler

#define KEY3_INT_GPIO_PORT  GPIOC
#define KEY3_INT_GPIO_PIN   GPIO_PIN_2
#define KEY3_INT_GPIO_CLK_ENABLE()    \
    do {                              \
        __HAL_RCC_GPIOC_CLK_ENABLE(); \
    } while (0) /* PC口时钟使能 */
#define KEY3_INT_IRQn       EXTI2_IRQn
#define KEY3_INT_IRQHandler EXTI2_IRQHandler

#define KEY4_INT_GPIO_PORT  GPIOC
#define KEY4_INT_GPIO_PIN   GPIO_PIN_3
#define KEY4_INT_GPIO_CLK_ENABLE()    \
    do {                              \
        __HAL_RCC_GPIOC_CLK_ENABLE(); \
    } while (0) /* PC口时钟使能 */
#define KEY4_INT_IRQn       EXTI3_IRQn
#define KEY4_INT_IRQHandler EXTI3_IRQHandler
/******************************************************************************************/

void extix_init(void); /* 外部中断初始化 */

#endif
