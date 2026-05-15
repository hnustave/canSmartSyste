#include "stm32f1xx.h"
#include "./SYSTEM/delay/delay.h"

typedef uint32_t u32;
typedef uint8_t u8;




void InfraredCodingInit(void);
void InfraredSend38KHZ(u32 time_us,u8 flag);
void InfraredNECSend(u8 user,u8 key);
