#ifndef __RS485_H__
#define __RS485_H__ 

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include <stdbool.h>

extern uint8_t buffer[256];
extern uint8_t buf_len;

void RS485_Init(void);
bool RS485_ReceiveFlag(void);
void Require_data(void);
void Send_data(uint8_t *data, uint8_t len);
uint16_t Receive_data(void);
uint16_t CRC16(uint8_t *vptr, size_t len);

#endif


