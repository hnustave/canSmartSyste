/**
 ****************************************************************************************************
 * @file        key.c
 * @author      HNUST
 * @version     V1.0
 * @date        2024-07-21
 * @brief       EBD-A23 HAL库版按键驱动程序
 * @license     Copyright (c) 2024, 湖南科技大学计算机学院
 ****************************************************************************************************
 */
#include "./BSP/KEY/key.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "TIM2_timer.h"

key_t keys[4] = {{KEY_MODE_OFF, 0, 1, false},
                 {KEY_MODE_OFF, 0, 1, false},
                 {KEY_MODE_OFF, 0, 1, false},
                 {KEY_MODE_OFF, 0, 1, false}};
bool key1_state = false;
bool key2_state = false;
bool key3_state = false;
bool key4_state = false;
                 
GPIO_PinState GET_KEY_STATE(uint16_t GPIO) 
{
    return HAL_GPIO_ReadPin(KEY_GPIO_PORT, GPIO_PIN_0 << GPIO);
}

/**
 * @brief       按键初始化函数
 * @param       无
 * @retval      无
 */
void KEY_Init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
    __HAL_RCC_GPIOC_CLK_ENABLE(); /* GPIOC时钟使能 */

    gpio_init_struct.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3; /* KEY0引脚 */
    gpio_init_struct.Mode = GPIO_MODE_INPUT;                                  /* 输入 */
    gpio_init_struct.Pull = GPIO_PULLUP;                                      /* 上拉 */
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;                            /* 高速 */
    HAL_GPIO_Init(GPIOC, &gpio_init_struct);                                  /* KEY引脚模式设置,上拉输入 */
}


void key_scan()
{
    for (int i = 0; i < 4; i++) {
        if (GET_KEY_STATE(i) == GPIO_PIN_RESET) {
            if (xTaskGetTickCount()-keys[i].preTick>2000 && keys[i].mode == KEY_MODE_SHORT) { // 超过2秒为长按
                keys[i].mode = KEY_MODE_LONG;
            }
            for (int j = 0; j < i && keys[i].ctrl == false; j++) {
                if (GET_KEY_STATE(j) == GPIO_PIN_RESET && keys[j].ctrl == false) { // 双键控制，如果是双键按下
                    ctrl_callback(j, i); 
                    break;
                }
            }
        }else {
            if (keys[i].Pull == 0) {   // 松开后，设置为高电平
                keys[i].preTick = xTaskGetTickCount();
                keys[i].Pull = 1;
            }
            //如果已经超时，并且不是双键控制，执行回调函数
            if (GET_KEY_STATE(i) == GPIO_PIN_SET && keys[i].mode != KEY_MODE_OFF && xTaskGetTickCount()-keys[i].preTick>800) {
                if (keys[i].ctrl) {
                    keys[i].ctrl = false; // 重置双键控制状态
                    keys[i].mode = KEY_MODE_OFF;
                    keys[i].preTick = xTaskGetTickCount();
                    continue;
                }
                key_callback(i, keys[i].mode);
                keys[i].mode = KEY_MODE_OFF;
                keys[i].preTick = xTaskGetTickCount();
            }
        }
    }
}

void set_key_state(uint16_t GPIO_Pin_i)
{
    switch (GPIO_PIN_0 << GPIO_Pin_i)
    {
        case GPIO_PIN_0:
            key1_state = true;
            mode = !mode; // 切换显示模式
            break;
        case GPIO_PIN_1:
            if (is_playing)
                Beep_Stop();
            else
                Beep_Start();
            key2_state = true;
            break;
        case GPIO_PIN_2:
            key3_state = true;
            break;
        case GPIO_PIN_3:
            key4_state = true;
            break;
    }
}

void key_callback(uint16_t GPIO_Pin_i, key_mode_t mode) 
{
    set_key_state(GPIO_Pin_i);
    switch(mode) {
        case KEY_MODE_SHORT:
            printf("KEY%d short press\r\n", GPIO_Pin_i + 1);
            break;
        case KEY_MODE_LONG:
            printf("KEY%d long press\r\n", GPIO_Pin_i + 1);
            break;
        case KEY_MODE_DOUBLE:
            printf("KEY%d double press\r\n", GPIO_Pin_i + 1);
            break;
        default:
            printf("KEY%d unknown press\r\n", GPIO_Pin_i + 1);
            break;
    }
}

void ctrl_callback(uint16_t GPIO1, uint16_t GPIO2) 
{
    keys[GPIO1].ctrl = true;  // 设置GPIO1为双键控制状态，防止再次触发单键事件
    keys[GPIO2].ctrl = true;
    printf("KEY%d and KEY%d ctrl press\r\n", GPIO1+1, GPIO2+1);
}