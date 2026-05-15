#ifndef __OLED_H
#define __OLED_H

#include "./SYSTEM/sys/sys.h"
#include "OLED_Font.h"
#include "stdio.h"
#include <math.h>

typedef enum 
{
    Sensor_mode   = 0x00,
    Datetime_mode = 0x01,
    String_mode   = 0x02,
} OLED_Mode_t;

extern OLED_Mode_t oled_mode;

void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowFloat(uint8_t Line, uint8_t Column, float Number);
void Show_sensor(int light, float temperature, float cpu_temperature);
void Show_time(uint8_t year, uint8_t mon, uint8_t day, uint8_t hour, uint8_t min, uint8_t sec);
void Show_string(void);
void handle_oled_cmd(uint8_t *data, uint8_t len);

#endif
