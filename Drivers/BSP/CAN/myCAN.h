#ifndef __MYCAN_H
#define __MYCAN_H

#include <stdbool.h>

typedef void (*cmd_handler_t)(uint8_t *data, uint8_t len);
typedef struct {
    uint8_t cmd_code;      // 命令码
    cmd_handler_t handler; // 处理函数
} cmd_map_t;

void MyCAN_Init(void);
void MyCAN_Transmit(uint32_t ID, uint8_t Length, uint8_t *Data);
uint8_t MyCAN_ReceiveFlag(void);
bool MyCAN_Receive(uint32_t *ID, uint8_t *Length, uint8_t *Data);
uint16_t crc16_ccitt(uint8_t *data, uint16_t size);

#endif
