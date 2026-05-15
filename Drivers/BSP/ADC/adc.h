/**
 ****************************************************************************************************
 * @file        adc.h
 * @author      HNUST
 * @version     V1.0
 * @date        2024-07-21
 * @brief       EBD-A23 HAL库版ADC温度与光照采集头文件
 * @license     Copyright (c) 2024, 湖南科技大学计算机学院
 ****************************************************************************************************
 */


#ifndef __ADC_H
#define __ADC_H

#include "./SYSTEM/sys/sys.h"
#include "decision_tree.h"
#include <stdbool.h>
#include <math.h>

#define WINDOW_SIZE 10

/******************************************************************************************/
/* ADC及引脚 定义 */
#define ADC_VRO_GPIO_PORT         GPIOC
#define ADC_VRO_GPIO_PIN          GPIO_PIN_4
#define ADC_VRO_GPIO_CLK_ENABLE() do{ __HAL_RCC_GPIOC_CLK_ENABLE(); }while(0)  /* PC口时钟使能 */

#define ADC_VRT_GPIO_PORT         GPIOC
#define ADC_VRT_GPIO_PIN          GPIO_PIN_5
#define ADC_VRT_GPIO_CLK_ENABLE() do{ __HAL_RCC_GPIOC_CLK_ENABLE(); }while(0)  /* PC口时钟使能 */

#define ADC_VR                    ADC1 
#define ADC_VRO_CHY               ADC_CHANNEL_14                               /* 光敏电阻通道 */ 
#define ADC_VRT_CHY               ADC_CHANNEL_15                               /* 热敏电阻通道 */ 
#define ADC_VR_CHY_CLK_ENABLE()   do{ __HAL_RCC_ADC1_CLK_ENABLE(); }while(0)   /* ADC1 时钟使能 */

/******************************************************************************************/

extern uint16_t adc_buf[WINDOW_SIZE];
extern bool decision_tree_able;

void adc_init(void);                                                /* ADC初始化 */
void adc_channel_set(ADC_HandleTypeDef *adc_handle, uint32_t ch,uint32_t rank, uint32_t stime); /* ADC通道设置 */
uint32_t adc_get_result(uint32_t ch);                               /* 获得某个通道值  */
uint32_t adc_get_result_average(uint32_t ch, uint8_t times);        /* 得到某个通道给定次数采样的平均值 */
float GetTemperature( void );
float GetCPUTemperature( void );
void adc_push(uint16_t val);
void compute_features(const uint16_t buf[WINDOW_SIZE], float features[6]);
int decision_tree_predict(const float features[]);

void handle_decision_tree_cmd(uint8_t *data, uint8_t len);
#endif 
