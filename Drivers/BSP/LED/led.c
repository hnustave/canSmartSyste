/**
 ****************************************************************************************************
 * @file        led.c
 * @author      HNUST
 * @version     V1.0
 * @date        2024-07-21
 * @brief       EBD-A23 HAL库版8段数码管驱动程序
 * @license     Copyright (c) 2024, 湖南科技大学计算机学院
 ****************************************************************************************************
 */

#include "./BSP/LED/led.h"
#include "./SYSTEM/usart/usart.h"
#include "stm32f1xx.h"


/***************************数码管段选***************************/
uint8_t segTable[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f,
                      0x77, 0x7c, 0x39, 0x5e, 0x79, 0x71, 0x3d, 0x76, 0x0f, 0x0e,
                      0x75, 0x38, 0x37, 0x54, 0x5c, 0x73, 0x67, 0x31, 0x49, 0x78,
                      0x3e, 0x1c, 0x7e, 0x64, 0x6e, 0x59, 0x40};

uint16_t pin[] = {GPIO_PIN_8, GPIO_PIN_9, GPIO_PIN_10, GPIO_PIN_11, GPIO_PIN_12, GPIO_PIN_13, GPIO_PIN_14, GPIO_PIN_15};
uint8_t month[][13] = {
    {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
    {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
};
int hour = 0, min = 0, sec = 0;
int year = 26, mon = 5, day = 20;
bool mode = 1;

volatile DigitalData_t digitalData = {6, {7, 2, 3, 4, 5, 6}};

/**
 * @brief       初始化LED相关IO口, 并使能时钟
 * @param       无
 * @retval      无
 */
void LED_Init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
    __HAL_RCC_GPIOE_CLK_ENABLE(); /* GPIOE时钟使能 */
    __HAL_RCC_GPIOB_CLK_ENABLE(); /* GPIOB时钟使能 */

    __HAL_RCC_AFIO_CLK_ENABLE();
    // 注意stm32f1xx_hal_msp.c中的对JTAG的配置！！！！！！！
    __HAL_AFIO_REMAP_SWJ_NOJTAG(); // 禁用JTAG，SWD可用，PB3,PB4可以作普通IO使用
    //__HAL_AFIO_REMAP_SWJ_NONJTRST();                      // 使用JTAG，禁用JTRST，SWD可用，PB4可以作普通IO使用

    gpio_init_struct.Pin = ((uint16_t)0x000F) | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 |
                           GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15; /*PE8-15引脚 外加PE0-3*/
    gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;                                  /* 推挽输出 */
    gpio_init_struct.Pull = GPIO_PULLUP;                                          /* 上拉 */

    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
    HAL_GPIO_Init(GPIOE, &gpio_init_struct);       /* 初始化EPIOE的8-15引脚 */

    gpio_init_struct.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_4; /* PB0-2,4引脚 */
    HAL_GPIO_Init(GPIOB, &gpio_init_struct);                                  /* 初始化PB0-2,4引脚 */

    /*Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, ((uint16_t)0x000F), GPIO_PIN_RESET); // PE0-3低电平

    /*Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
}

/***************************************
 * 流水灯选择，或数码管段选
 * value:显示的数值对应的段选二进制值
 ****************************************/
void LedValue(uint8_t value)
{
    // 方式一：
    //     LED1(((value & 0x01) ? 1 : 0));
    //     LED2(((value & 0x02) ? 1 : 0));
    //     LED3(((value & 0x04) ? 1 : 0));
    //     LED4(((value & 0x08) ? 1 : 0));
    //     LED5(((value & 0x10) ? 1 : 0));
    //     LED6(((value & 0x20) ? 1 : 0));
    //     LED7(((value & 0x40) ? 1 : 0));
    //     LED8(((value & 0x80) ? 1 : 0));
    // 方式二：
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, (value & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_9, (value & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, (value & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_11, (value & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, (value & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_13, (value & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, (value & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, (value & 0x80) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    // 方式三：
    //     GPIOE->ODR &= ~(0xff << 8);
    //     GPIOE->ODR |= value << 8;

    // 方式四：
    //     GPIOE->BRR = 0xff<<8;
    //     GPIOE->BSRR = value<<8;
}

/***************************************
 * 数码管显示不带小数点的数值
 * 参数 w:显示的位置，即位选，左-右：0-7
 *      value:要显示的数值
 ****************************************/
void SetLed(uint8_t w, uint8_t value)
{
    //    LEDSEL0(w % 2);
    //    LEDSEL1(w / 2 % 2);
    //    LEDSEL2(w / 4);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);
    GPIOB->ODR &= ~(0x07 << 0);
    GPIOB->ODR |= (w & 0x07);
    if (value >= 'A' && value <= 'Z')
        value = value - 'A' + 10;
    else if (value >= 'a' && value <= 'z')
        value = value - 'a' + 10;
    else if (value >= '0' && value <= '9')
        value = value - '0';
    else if(value > 9) value = 36; // 显示'-'
    LedValue(segTable[value]);
    // TIM2_DelayMs(1);
}

/***************************************
 * 数码管显示带小数点的数值
 * 参数 w:显示的位置，即位选，左-右：0-7
 *      value:要显示的数值
 ****************************************/
void PortationDisplay(uint8_t w, uint8_t value)
{
    LEDSEL0(w % 2);
    LEDSEL1(w / 2 % 2);
    LEDSEL2(w / 4);
    LedValue(segTable[value] + 0x80);
}

void Print(int pos, char *str)
{
    LEDSEL(0);
    for (int i = 0; i + pos < strlen(str) && i < 8; i++)
    {
        SetLed(i, str[i + pos]);
    }
}

void PrintKEY(int pos, int num)
{
    LEDSEL(0);
    SetLed(pos, num+1);
    LEDSEL(1);
    LedValue(num+1);
    TIM2_DelayMs(1);
}


void PrintNum(int num)
{
    int temp = num;
    LEDSEL(0);
    
    //显示数字

    LEDSEL(1);
    LedValue(temp);
    TIM2_DelayMs(1);
    LedValue(0);
}

void PrintLED(int num)
{
    LEDSEL(1);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
    LedValue(num);
}

void PrintTime(int num1, int num2, int num3)
{
    static int i = 0;
    LEDSEL(0);
    if (i == 0) {
        SetLed(i, num1 / 10);
    }else if (i == 1) {
        SetLed(i, num1 % 10);
    }else if (i == 2) {
        SetLed(i, '-');
    }else if (i == 3) {
        SetLed(i, num2 / 10);
    }else if (i == 4) {
        SetLed(i, num2 % 10);
    }else if (i == 5) {
        SetLed(i, '-');
    }else if (i == 6) {
        SetLed(i, num3 / 10);
    }else if (i == 7) {
        SetLed(i, num3 % 10);
    }
    i = (i + 1) % 8;
}

void addTime()
{
    sec++;
    if (sec >= 60) {
        sec = 0;
        min++;
        if (min >= 60) {
            min = 0;
            hour++;
            if (hour >= 24) {
                hour = 0;
                day++;
                if (day > month[(year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)][mon]) {
                    day = 1;
                    mon++;
                    if (mon > 12) {
                        mon = 1;
                        year++;
                    }
                }
            }
        }
    }
}


void handle_led_cmd(uint8_t *data, uint8_t len)
{
    if (data[1] == 0x00) {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0 << data[2], GPIO_PIN_RESET);
    }else if (data[1] == 0x01) {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0 << data[2], GPIO_PIN_SET);
    }else if (data[1] == 0x02) {
        HAL_GPIO_TogglePin(GPIOE, GPIO_PIN_0 << data[2]);
    }
}

