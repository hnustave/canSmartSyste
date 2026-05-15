/**
 ****************************************************************************************************
 * @file        led.h
 * @author      HNUST
 * @version     V1.0
 * @date        2024-07-21
 * @brief       EBD-A23 HAL库版8段数码管驱动程序头文件
 * @license     Copyright (c) 2024, 湖南科技大学计算机学院
 ****************************************************************************************************
 */

#ifndef _LED_H
#define _LED_H
#include "./SYSTEM/sys/sys.h"
#include "TIM2_timer.h"
#include <stdbool.h>
#include <math.h>
#include <string.h>

/******************************************************************************************/
/* 引脚 定义 */

#define LED_GPIO_PORT GPIOE
#define LED_GPIO_PIN  GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15
#define LED_GPIO_CLK_ENABLE()         \
    do {                              \
        __HAL_RCC_GPIOE_CLK_ENABLE(); \
    } while (0) /* PE口时钟使能 */

#define LEDSEL_GPIO_PORT GPIOB
#define LEDSEL_GPIO_PIN  GPIO_PIN_4
#define LEDSEL_GPIO_CLK_ENABLE()      \
    do {                              \
        __HAL_RCC_GPIOB_CLK_ENABLE(); \
    } while (0) /* PB口时钟使能 */

/******************************************************************************************/
/* LED端口定义 */
#define LEDSEL(x)                                                                                                                                      \
    do {                                                                                                                                               \
        x ? HAL_GPIO_WritePin(LEDSEL_GPIO_PORT, LEDSEL_GPIO_PIN, GPIO_PIN_SET) : HAL_GPIO_WritePin(LEDSEL_GPIO_PORT, LEDSEL_GPIO_PIN, GPIO_PIN_RESET); \
    } while (0) /* LEDSEL翻转 */
#define LEDSEL0(x)                                                                                                                           \
    do {                                                                                                                                     \
        x ? HAL_GPIO_WritePin(LEDSEL_GPIO_PORT, GPIO_PIN_0, GPIO_PIN_SET) : HAL_GPIO_WritePin(LEDSEL_GPIO_PORT, GPIO_PIN_0, GPIO_PIN_RESET); \
    } while (0) /* LEDSEL0翻转 */
#define LEDSEL1(x)                                                                                                                           \
    do {                                                                                                                                     \
        x ? HAL_GPIO_WritePin(LEDSEL_GPIO_PORT, GPIO_PIN_1, GPIO_PIN_SET) : HAL_GPIO_WritePin(LEDSEL_GPIO_PORT, GPIO_PIN_1, GPIO_PIN_RESET); \
    } while (0) /* LEDSEL1翻转 */
#define LEDSEL2(x)                                                                                                                           \
    do {                                                                                                                                     \
        x ? HAL_GPIO_WritePin(LEDSEL_GPIO_PORT, GPIO_PIN_2, GPIO_PIN_SET) : HAL_GPIO_WritePin(LEDSEL_GPIO_PORT, GPIO_PIN_2, GPIO_PIN_RESET); \
    } while (0) /* LEDSEL2翻转 */

#define LED1(x)                                                                                                                        \
    do {                                                                                                                               \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_8, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_8, GPIO_PIN_RESET); \
    } while (0) /* LED1翻转 */
#define LED2(x)                                                                                                                        \
    do {                                                                                                                               \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_9, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_9, GPIO_PIN_RESET); \
    } while (0) /* LED2翻转 */
#define LED3(x)                                                                                                                          \
    do {                                                                                                                                 \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_10, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_10, GPIO_PIN_RESET); \
    } while (0) /* LED3翻转 */
#define LED4(x)                                                                                                                          \
    do {                                                                                                                                 \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_11, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_11, GPIO_PIN_RESET); \
    } while (0) /* LED4翻转 */
#define LED5(x)                                                                                                                          \
    do {                                                                                                                                 \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_12, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_12, GPIO_PIN_RESET); \
    } while (0) /* LED5翻转 */
#define LED6(x)                                                                                                                          \
    do {                                                                                                                                 \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_13, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_13, GPIO_PIN_RESET); \
    } while (0) /* LED6翻转 */
#define LED7(x)                                                                                                                          \
    do {                                                                                                                                 \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_14, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_14, GPIO_PIN_RESET); \
    } while (0) /* LED7翻转 */
#define LED8(x)                                                                                                                          \
    do {                                                                                                                                 \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_15, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_15, GPIO_PIN_RESET); \
    } while (0) /* LED8翻转 */

#define MSGLED1(x)                                                                                                                     \
    do {                                                                                                                               \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_0, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_0, GPIO_PIN_RESET); \
    } while (0) /* 步进LED1翻转 */
#define MSGLED2(x)                                                                                                                     \
    do {                                                                                                                               \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_1, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_1, GPIO_PIN_RESET); \
    } while (0) /* 步进LED2翻转 */
#define MSGLED3(x)                                                                                                                     \
    do {                                                                                                                               \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_2, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_2, GPIO_PIN_RESET); \
    } while (0) /* 步进LED3翻转 */
#define MSGLED4(x)                                                                                                                     \
    do {                                                                                                                               \
        x ? HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_3, GPIO_PIN_SET) : HAL_GPIO_WritePin(LED_GPIO_PORT, GPIO_PIN_3, GPIO_PIN_RESET); \
    } while (0) /* 步进LED4翻转 */

/* 直接操作寄存器的方法控制IO */
#define digitalHi(p, i) \
    {                   \
        p->BSRR = i;    \
    } // 设置为高电平
#define digitalLo(p, i)              \
    {                                \
        p->BSRR = (uint32_t)i << 16; \
    } // 输出低电平
#define digitalToggle(p, i) \
    {                       \
        p->ODR ^= i;        \
    } // 输出反转状态

/* 定义控制IO的宏 */
#define L1_TOGGLE digitalToggle(LED_GPIO_PORT, GPIO_PIN_8)
#define L1_OFF    digitalHi(LED_GPIO_PORT, GPIO_PIN_8)
#define L1_ON     digitalLo(LED_GPIO_PORT, GPIO_PIN_8)

/* LED取反定义 */
#define LED1_TOGGLE()                                  \
    do {                                               \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_8); \
    } while (0) /* 翻转LED1 */
#define LED2_TOGGLE()                                  \
    do {                                               \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_9); \
    } while (0) /* 翻转LED2 */
#define LED3_TOGGLE()                                   \
    do {                                                \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_10); \
    } while (0) /* 翻转LED3 */
#define LED4_TOGGLE()                                   \
    do {                                                \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_11); \
    } while (0) /* 翻转LED4 */
#define LED5_TOGGLE()                                   \
    do {                                                \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_12); \
    } while (0) /* 翻转LED5 */
#define LED6_TOGGLE()                                   \
    do {                                                \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_13); \
    } while (0) /* 翻转LED6 */
#define LED7_TOGGLE()                                   \
    do {                                                \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_14); \
    } while (0) /* 翻转LED7 */
#define LED8_TOGGLE()                                   \
    do {                                                \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_15); \
    } while (0) /* 翻转LED8 */

#define MSGLED1_TOGGLE()                               \
    do {                                               \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_0); \
    } while (0) /* 翻转步进LED1 */
#define MSGLED2_TOGGLE()                               \
    do {                                               \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_1); \
    } while (0) /* 翻转步进LED2 */
#define MSGLED3_TOGGLE()                               \
    do {                                               \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_2); \
    } while (0) /* 翻转步进LED3 */
#define MSGLED4_TOGGLE()                               \
    do {                                               \
        HAL_GPIO_TogglePin(LED_GPIO_PORT, GPIO_PIN_3); \
    } while (0) /* 翻转步进LED4 */

/******************************************************************************************/
typedef struct {
    uint8_t length;
    uint8_t digital[64];
} DigitalData_t;

extern volatile DigitalData_t digitalData;
extern int hour, min, sec;
extern int year, mon, day;
extern bool mode;

/* 外部接口函数*/
void LED_Init(void); /* 初始化   */
void SetLed(unsigned char w, unsigned char value);
void ToggleLED0(void);
void Print(int pos, char *str);
void PrintKEY(int pos, int num);
void PrintNum(int num);
void PrintLED(int num);
void PrintTime(int num1, int num2, int num3);
void addTime();
void handle_led_cmd(uint8_t *data, uint8_t len);

#endif
