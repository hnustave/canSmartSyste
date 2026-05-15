#ifndef __BEEP_H
#define __BEEP_H

#include <stdio.h>
#include <string.h>
#include "stm32f1xx_hal.h"
#include "./SYSTEM/delay/delay.h"
#include "TIM4_timer.h"
#include <stdbool.h>

struct Note {
    uint16_t freq;     /* 频率(Hz)，0表示休止 */
    uint16_t duration; /* 持续时间(ms) */
};
extern struct Note melody[]; /* 歌曲数据在BEEP.c中定义 */
extern uint8_t curr_note; /* 当前播放的音符索引 */
extern volatile bool is_playing;
extern uint8_t note_idx;
extern uint16_t tick;
extern uint16_t pause;
extern uint16_t target_ticks;

void BEEP_Init(void);
void Buzzer_Play(uint16_t freq, uint16_t duration_ms);
void handle_beep_cmd(uint8_t *data, uint8_t len);
void Beep_Start(void);
void Beep_Stop(void);

#endif
