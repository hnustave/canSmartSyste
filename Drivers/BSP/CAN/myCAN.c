#include "stm32f1xx_hal.h"
#include "myCAN.h"
#include "./SYSTEM/usart/usart.h"


static CAN_HandleTypeDef hcan1;




void MyCAN_Init(void)
{
    // 使能 GPIOB 和 CAN1 时钟
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_CAN1_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE(); // 必须使能 AFIO 时钟
    __HAL_AFIO_REMAP_CAN1_2();  

    // 配置 GPIO: PB8(RX) 为上拉输入, PB9(TX) 为复用推挽输出
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    
    //拉低为正常模式，拉高为休眠模式
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); // PC13拉低, CAN-STB

    // 初始化 CAN 句柄
    hcan1.Instance = CAN1;
    hcan1.Init.Mode = CAN_MODE_NORMAL;
    hcan1.Init.Prescaler = 48;    // 波特率 = 36M / 48 / (1+2+3) = 125K
    hcan1.Init.SyncJumpWidth = CAN_SJW_2TQ;
    hcan1.Init.TimeSeg1 = CAN_BS1_2TQ;
    hcan1.Init.TimeSeg2 = CAN_BS2_3TQ;
    hcan1.Init.TimeTriggeredMode = DISABLE;
    hcan1.Init.AutoBusOff = DISABLE;
    hcan1.Init.AutoWakeUp = DISABLE;
    hcan1.Init.AutoRetransmission = DISABLE;
    hcan1.Init.ReceiveFifoLocked = DISABLE;
    hcan1.Init.TransmitFifoPriority = DISABLE;

    if (HAL_CAN_Init(&hcan1) != HAL_OK)
    {
        // 初始化错误处理（可根据需要添加死循环或错误标志）
        while(1);
    }
    
    uint16_t STDID = 0x00;
    uint16_t STDMASK = 0x0000;
    // uint32_t EXTID = 0x00000001;
    // uint32_t EXTID2 = 0x00000002;
    // uint32_t EXTMASK = 0xFFFFFFFC;

    // 配置过滤器：
    // CAN_FilterTypeDef sFilterConfig = {0};
    // sFilterConfig.FilterBank = 0;
    // sFilterConfig.FilterMode = CAN_FILTERMODE_IDLIST;
    // sFilterConfig.FilterScale = CAN_FILTERSCALE_16BIT;
    // sFilterConfig.FilterIdHigh = STDID << 5;
    // sFilterConfig.FilterIdLow = 0x02 << 5;
    // sFilterConfig.FilterMaskIdHigh = STDID << 5;
    // sFilterConfig.FilterMaskIdLow = STDID << 5;
    // sFilterConfig.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    // sFilterConfig.FilterActivation = ENABLE;
    // sFilterConfig.SlaveStartFilterBank = 14;

    CAN_FilterTypeDef sFilterConfig = {0};
    sFilterConfig.FilterBank = 0;
    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    sFilterConfig.FilterScale = CAN_FILTERSCALE_16BIT;
    sFilterConfig.FilterIdHigh = STDID << 5;
    sFilterConfig.FilterIdLow = STDID << 5;
    sFilterConfig.FilterMaskIdHigh = STDMASK << 5;
    sFilterConfig.FilterMaskIdLow = STDMASK << 5;
    sFilterConfig.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    sFilterConfig.FilterActivation = ENABLE;
    sFilterConfig.SlaveStartFilterBank = 14;

    // CAN_FilterTypeDef sFilterConfig = {0};
    // sFilterConfig.FilterBank = 0;
    // sFilterConfig.FilterMode = CAN_FILTERMODE_IDLIST;
    // sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    // sFilterConfig.FilterIdHigh = ((EXTID << 3) >> 16) & 0xFFFF;
    // sFilterConfig.FilterIdLow = ((EXTID << 3) & 0xFFFF) | CAN_ID_EXT;
    // sFilterConfig.FilterMaskIdHigh = ((EXTID2 << 3) >> 16) & 0xFFFF;
    // sFilterConfig.FilterMaskIdLow = ((EXTID2 << 3) & 0xFFFF) | CAN_ID_EXT;
    // sFilterConfig.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    // sFilterConfig.FilterActivation = ENABLE;
    // sFilterConfig.SlaveStartFilterBank = 14;

    // CAN_FilterTypeDef sFilterConfig = {0};
    // sFilterConfig.FilterBank = 0;
    // sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    // sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    // sFilterConfig.FilterIdHigh = ((EXTID << 3) >> 16) & 0xFFFF;
    // sFilterConfig.FilterIdLow = ((EXTID << 3) & 0xFFFF) | CAN_ID_EXT;
    // sFilterConfig.FilterMaskIdHigh = ((EXTMASK << 3) >> 16) & 0xFFFF;
    // sFilterConfig.FilterMaskIdLow = ((EXTMASK << 3) & 0xFFFF);
    // sFilterConfig.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    // sFilterConfig.FilterActivation = ENABLE;
    // sFilterConfig.SlaveStartFilterBank = 14;



    if (HAL_CAN_ConfigFilter(&hcan1, &sFilterConfig) != HAL_OK)
    {
        while(1);
    }

    // 启动 CAN 外设
    if (HAL_CAN_Start(&hcan1) != HAL_OK)
    {
        while(1);
    }
}

void MyCAN_Transmit(uint32_t ID, uint8_t Length, uint8_t *Data)
{
    CAN_TxHeaderTypeDef TxHeader;
    uint32_t TxMailbox;
    uint8_t TxData[8];

    TxHeader.StdId = ID;
    TxHeader.ExtId = ID;
    TxHeader.IDE = CAN_ID_STD;
    // TxHeader.IDE = CAN_ID_EXT;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 8;
    TxHeader.TransmitGlobalTime = DISABLE;

    for (uint8_t i = 0; i < Length; i++)
    {
        TxData[i] = Data[i];
    }
    
    uint16_t crc = crc16_ccitt(Data, 6);
    TxData[6] = (crc >> 8) & 0xFF;
    TxData[7] = crc & 0xFF;

    // 发送报文
    if (HAL_CAN_AddTxMessage(&hcan1, &TxHeader, TxData, &TxMailbox) != HAL_OK)
    {
        return;
    }

    // 等待发送完成（超时循环）
    uint32_t Timeout = 0;
    while (HAL_CAN_IsTxMessagePending(&hcan1, TxMailbox))
    {
        Timeout++;
        if (Timeout > 100000)
        {
            break;
        }
    }
}



uint8_t MyCAN_ReceiveFlag(void)
{
    // 检查 FIFO0 中是否有待处理报文
    if (HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO0) > 0)
    {
        return 1;
    }
    return 0;
}

bool MyCAN_Receive(uint32_t *ID, uint8_t *Length, uint8_t *Data)
{
    CAN_RxHeaderTypeDef RxHeader;
    uint8_t RxData[8];

    // 从 FIFO0 接收报文
    if (HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, RxData) != HAL_OK)
    {
        *Length = 0;
        return false;
    }

    // 提取 ID
    if (RxHeader.IDE == CAN_ID_STD)
    {
        *ID = RxHeader.StdId;
    }
    else
    {
        *ID = RxHeader.ExtId;
    }

    // 提取数据（仅当是数据帧时）
    if (RxHeader.RTR == CAN_RTR_DATA)
    {
        *Length = RxHeader.DLC;
        for (uint8_t i = 0; i < *Length; i++)
        {
            printf("%02X ", RxData[i]);
            Data[i] = RxData[i];
        }
        printf("\n");
        uint16_t crc = crc16_ccitt(RxData, 6);
        return (RxData[6]==((crc>>8)&0xFF) && RxData[7]==(crc&0xFF));
    }
    else
    {
        // 远程帧不做处理，长度置0
        *Length = 0;
    }
    return false;
}

uint16_t crc16_ccitt(uint8_t *data, uint16_t size)
{
    uint16_t crc = 0x0000;
    while (size--)
    {
        crc ^= *data++ << 8;
        for (int i = 0; i < 8; i++)
        {
            if (crc & 0x8000)
            {
                crc = (crc << 1) ^ 0x1021;
            }
            else
            {
                crc <<= 1;
            }
        }
    }
    return crc;
}



// void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
// {
//     (void)hcan;
//     uint32_t ID;
//     uint8_t Length;
//     uint8_t Data[8];
//     MyCAN_Receive(&ID, &Length, Data);
// }