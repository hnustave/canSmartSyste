/*
发送帧：
从机地址 功能码  寄存器起始地址   读取寄存器个数   CRC校验
   01     03      00  04           00 02        C2 3A   
接收帧： 
从机地址  功能码  返回字节个数    寄存器数据        CRC校验
   01    03         01               01           4E A4
*/
#include "RS485.h"

uint8_t buffer[256];
uint8_t buf_len = 0;

void RS485_Init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
    gpio_init_struct.Pin = GPIO_PIN_6;
    gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pull = GPIO_PULLUP;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOE, &gpio_init_struct);

    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_6, GPIO_PIN_SET); //接收模式
}

bool RS485_ReceiveFlag(void)
{
    return g_usart2_rx_sta > 0;
}


void Require_data(void)
{
    uint8_t data[] = {0x01, 0x03, 0x00, 0x04, 0x00, 0x02, 0xC2, 0x3A};
    uint16_t len = sizeof(data)/sizeof(data[0]);
    uint16_t crc = CRC16(data, len - 2);
    data[len - 2] = (crc >> 8) & 0xFF;
    data[len - 1] = crc & 0xFF;
    Send_data(data, len);
}


void Send_data(uint8_t *data, uint8_t len)
{
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_6, GPIO_PIN_SET);
    g_usart2_rx_sta = 0;
    HAL_UART_Transmit(&g_uart2_handle, (uint8_t *)data, len, 100);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_6, GPIO_PIN_RESET);
}


uint16_t Receive_data(void)
{
    for (int i = 0; i < g_usart2_rx_sta; i++)
    {
        buffer[i] = g_rx_buffer2[i];
    }
    buf_len = g_usart2_rx_sta;
    uint16_t crc = CRC16(buffer, buf_len-2);
    if (buffer[buf_len-2] == ((crc>>8)&0xFF) && buffer[buf_len-1] == (crc & 0xFF))
    {
        return buffer[3]<<8 | buffer[4];
    }
    return 0;
}



uint16_t CRC16(uint8_t *vptr, size_t len)
{
    uint16_t crc = 0xFFFF;
    for (int i = 0; i < len; i++)
    {
        uint16_t tmp = (uint16_t)vptr[i];
        for (int j = 0; j < 8; j++)
        {
            crc = ((crc ^ tmp) & 1) ? ((crc >> 1) ^ 0xA001) : (crc >> 1);
            tmp >>= 1;
        }
    }
    return (crc << 8) | (crc >> 8);
}


