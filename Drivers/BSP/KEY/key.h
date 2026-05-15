/**
 ****************************************************************************************************
 * @file        key.h
 * @author      HNUST
 * @version     V1.0
 * @date        2024-07-21
 * @brief        EBD-A23 HAL库版按键驱动程序头文件
 * @license     Copyright (c) 2024, 湖南科技大学计算机学院
 ****************************************************************************************************
 */

#ifndef __KEY_H
#define __KEY_H

#include "./SYSTEM/sys/sys.h"
#include "./BSP/LED/led.h"
#include "./BSP/BEEP/BEEP.h"
#include <stdbool.h>

/******************************************************************************************/
/* 引脚 定义 */

#define KEY_GPIO_PORT GPIOC
#define KEY_GPIO_CLK_ENABLE()         \
    do {                              \
        __HAL_RCC_GPIOC_CLK_ENABLE(); \
    } while (0) /* PC口时钟使能 */
#define KEY1_GPIO_PIN GPIO_PIN_0
#define KEY2_GPIO_PIN GPIO_PIN_1
#define KEY3_GPIO_PIN GPIO_PIN_2
#define KEY4_GPIO_PIN GPIO_PIN_3

/******************************************************************************************/

#define KEY1      HAL_GPIO_ReadPin(KEY_GPIO_PORT, KEY1_GPIO_PIN) /* 读取KEY1引脚 */
#define KEY2      HAL_GPIO_ReadPin(KEY_GPIO_PORT, KEY2_GPIO_PIN) /* 读取KEY2引脚 */
#define KEY3      HAL_GPIO_ReadPin(KEY_GPIO_PORT, KEY3_GPIO_PIN) /* 读取KEY3引脚 */
#define KEY4      HAL_GPIO_ReadPin(KEY_GPIO_PORT, KEY4_GPIO_PIN) /* 读取KEY4引脚 */

#define KEY1_PRES 1 /* KEY1按下 */
#define KEY2_PRES 2 /* KEY2按下 */
#define KEY3_PRES 3 /* KEY3按下 */
#define KEY4_PRES 4 /* KEY4按下 */



typedef enum {      /* 按键模式 */
    KEY_MODE_OFF = 0,   // 关闭
    KEY_MODE_SHORT = 1, // 短按
    KEY_MODE_LONG = 2,  // 长按
    KEY_MODE_DOUBLE = 3 // 双击
} key_mode_t;

typedef struct {
    key_mode_t mode; /* 按键模式 */
    uint32_t preTick;  // 上次状态改变的时间戳
    uint8_t Pull;  //上升沿
    bool ctrl;  //双键
} key_t;

extern key_t keys[4];

extern bool key1_state;
extern bool key2_state;
extern bool key3_state;
extern bool key4_state;

void KEY_Init(void);            /* 按键初始化函数 */
void key_scan();
void key_callback(uint16_t GPIO_Pin, key_mode_t mode);
void ctrl_callback(uint16_t GPIO1, uint16_t GPIO2);

#endif
