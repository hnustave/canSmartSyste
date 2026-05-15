#include "BEEP.h"
#include "TIM2_timer.h"


/* 引脚定义 ----------------------------------------------------------------*/
#define BUZZER_PIN GPIO_PIN_5
#define BUZZER_PORT GPIOE
#define BUZZER_HIGH() HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET)
#define BUZZER_LOW() HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET)

/* 音符频率定义 (单位:Hz) ---------------------------------------------------*/
#define NOTE_C4 261
#define NOTE_D4 293
#define NOTE_E4 329
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523
#define NOTE_REST 0 /* 休止符 */

/* 节拍时长定义 (单位:毫秒) ------------------------------------------------*/
#define BEAT_500 500 /* 四分音符 @ 120bpm */
#define BEAT_250 250 /* 八分音符 */

/* 歌曲数据：{音符频率, 持续时间ms} ----------------------------------------*/

uint8_t curr_note = 0;
bool volatile is_playing = false;
uint16_t target_ticks = 0;

uint8_t note_idx = 0;
uint16_t tick = 0;
uint16_t pause = 0;

struct Note melody[] = {
    /* 第一句: 一闪一闪亮晶晶 */
    {NOTE_C4, BEAT_500},
    {NOTE_C4, BEAT_500},
    {NOTE_G4, BEAT_500},
    {NOTE_G4, BEAT_500},
    {NOTE_A4, BEAT_500},
    {NOTE_A4, BEAT_500},
    {NOTE_G4, BEAT_500},
    /* 第二句: 满天都是小星星 */
    {NOTE_F4, BEAT_500},
    {NOTE_F4, BEAT_500},
    {NOTE_E4, BEAT_500},
    {NOTE_E4, BEAT_500},
    {NOTE_D4, BEAT_500},
    {NOTE_D4, BEAT_500},
    {NOTE_C4, BEAT_500},
    /* 重复第一句 */
    {NOTE_C4, BEAT_500},
    {NOTE_C4, BEAT_500},
    {NOTE_G4, BEAT_500},
    {NOTE_G4, BEAT_500},
    {NOTE_A4, BEAT_500},
    {NOTE_A4, BEAT_500},
    {NOTE_G4, BEAT_500},
    /* 重复第二句 */
    {NOTE_F4, BEAT_500},
    {NOTE_F4, BEAT_500},
    {NOTE_E4, BEAT_500},
    {NOTE_E4, BEAT_500},
    {NOTE_D4, BEAT_500},
    {NOTE_D4, BEAT_500},
    {NOTE_C4, BEAT_500},
    /* 结束标记 */
    {0, 0}};

void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOE_CLK_ENABLE();

    GPIO_InitStruct.Pin = BUZZER_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BUZZER_PORT, &GPIO_InitStruct);
    BUZZER_LOW(); /* 初始静音 */
}


void handle_beep_cmd(uint8_t *data, uint8_t len)
{
    if (data[1] == 0x01) {
        is_playing = true;
        Beep_Start();
    }else if (data[1] == 0x02) {
        is_playing = false;
        Beep_Stop();
    }
}

void Beep_Start(void)
{
    note_idx = 0;
    tick = 0;
    pause = 0;
    is_playing = true;
    // 计算当前音符所需的半周期中断次数
    target_ticks = melody[0].duration * 2 * melody[0].freq / 1000;
    __HAL_TIM_SET_AUTORELOAD(&htim4, 1000000 / (2 * melody[0].freq) - 1);
    HAL_TIM_Base_Start_IT(&htim4);
}

void Beep_Stop(void)
{
    is_playing = false;
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);
    HAL_TIM_Base_Stop_IT(&htim4); // ← 停止定时器
}

// void BEEP_task(void *pvParameters)
// {
//     (void)pvParameters;
//     BEEP_Init();
//     while (1)
//     {
//         curr_note = 0;
//         while (is_playing && (melody[curr_note].freq != 0 || melody[curr_note].duration != 0))
//         {
//             // Buzzer_Play(melody[i].freq, melody[i].duration);
//             __HAL_TIM_SET_AUTORELOAD(&htim4, 500000 / melody[curr_note].freq);
//             vTaskDelay(pdMS_TO_TICKS(melody[curr_note].duration));
//             HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);
//             vTaskDelay(pdMS_TO_TICKS(20)); /* 音符间短暂停顿，改善听感 */
//             curr_note++;
//         }
//         vTaskDelay(pdMS_TO_TICKS(1000));
//     }
// }

void Buzzer_Play(uint16_t freq, uint16_t duration_ms)
{
    // uint32_t start_tick = TIM2_GetMs32();
    // uint32_t half_period_us;

    // if (freq == 0)
    // {
    //     /* 休止符：直接延时 */
    //     TIM2_DelayMs(duration_ms);
    //     return;
    // }

    // half_period_us = 500000 / freq;

    // /* 产生方波直到持续时间结束 */
    // while ((TIM2_GetMs32() - start_tick) < duration_ms)
    // {
    //     BUZZER_HIGH();
    //     delay_us(half_period_us);
    //     BUZZER_LOW();
    //     delay_us(half_period_us);
    // }

    // /* 播放结束，确保引脚为低电平，避免额外噪声 */
    // BUZZER_LOW();
}








// uint8_t i = 0;
// while (melody[i].freq != 0 || melody[i].duration != 0)
// {
//     Buzzer_Play(melody[i].freq, melody[i].duration);
//     TIM2_DelayMs(20); /* 音符间短暂停顿，改善听感 */
//     i++;
// }
// TIM2_DelayMs(2000); /* 整曲播放完后等待2秒再重复 */






