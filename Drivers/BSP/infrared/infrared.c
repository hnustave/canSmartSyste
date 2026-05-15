#include "./BSP/infrared/infrared.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"

uint8_t INFRARED_OUTPUT = 1;

/*
函数功能: 红外线编码初始化
硬件连接: PC12
编码思路: 采用延时函数实现38KHZ
*/
void InfraredCodingInit(void)
{
    // 1. 使能 GPIOC 时钟
    __HAL_RCC_GPIOC_CLK_ENABLE();

    // 2. 配置 GPIO 结构体
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;   // 推挽输出
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH; // 高速
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 3. 默认输出高电平（关闭红外发射）
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12, GPIO_PIN_SET);
}

/*
函数功能: 发送38KHZ的载波
函数参数：
u32 time_us 持续的时间
u8 flag 1表示发送38KHZ载波，0表示不发送
*/
void InfraredSend38KHZ(u32 time_us, u8 flag)
{
    u32 i;
    if (flag)
    {
        // 发送38KHZ载波
        for (i = 0; i < time_us / 13; i++)
        {
            HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_12);
            delay_us(12);
        }
    }
    else
    {
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12, GPIO_PIN_SET); // 关闭红外线发射管
        delay_us(time_us);
    }
}

/*
函数功能: NEC协议编码发送
函数参数:
                u8 user 用户码
                u8 key  按键码
先发低位
按键反码+按键码+用户反码+用户码
*/
void InfraredNECSend(u8 user, u8 key)
{
    u32 i;
    /*1. 组合发送的数据*/
    u32 data = ((~key & 0xFF) << 24) | ((key & 0xFF) << 16) | ((~user & 0xFF) << 8) | ((user & 0xFF) << 0);

    uint32_t time = HAL_GetTick();
    /*2. 发送引导码*/
    InfraredSend38KHZ(9000, 1); // 发送38KHZ载波
    
    InfraredSend38KHZ(4500, 0); // 不发送

    /*3. 发送32位数据*/
    for (i = 0; i < 32; i++)
    {
        InfraredSend38KHZ(560, 1); // 间隔时间
        if (data & 0x01)
            InfraredSend38KHZ(1685, 0); // 发送1
        else
            InfraredSend38KHZ(560, 0); // 发送0
        data >>= 1;
    }
    InfraredSend38KHZ(560, 1); // 间隔时间
}
