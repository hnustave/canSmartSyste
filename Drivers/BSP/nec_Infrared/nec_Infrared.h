#include "stm32f1xx.h"
#include "./SYSTEM/delay/delay.h"

typedef uint32_t u32;
typedef uint8_t u8;

extern u8 InfraredRecvData[4];   // 存放解码后的4字节数据
extern u8 InfraredRecvState; // 0：未收到数据，1：收到新数据
extern u8 ir_recv_ready;     // 接收就绪标志




u32 Infrared_GetTime_L(void);
u32 Infrared_GetTime_H(void);
void Infrared_RecvInit(void);
void EXTI15_10_IRQHandler(void);
void NEC_Infrared_IRQHandler(void);
