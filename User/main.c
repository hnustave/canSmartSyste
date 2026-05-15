#include <stdint.h>
#include <string.h>
#include "./BSP/ADC/adc.h"
#include "./BSP/CAN/myCAN.h"
#include "./BSP/ESP8266/myESP8266.h"
#include "./BSP/EXTI/exti.h"
#include "./BSP/KEY/key.h"
#include "./BSP/LED/led.h"
#include "./BSP/OLED/OLED.h"
#include "./BSP/infrared/infrared.h"
#include "./BSP/nec_Infrared/nec_Infrared.h"
#include "./BSP/BEEP/BEEP.h"
#include "./BSP/RS485/RS485.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "FreeRTOS.h"
#include "TIM1_timer.h"
#include "TIM2_timer.h"
#include "TIM3_timer.h"
#include "TIM4_timer.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
#include "timers.h"

extern UART_HandleTypeDef g_uart1_handle;
extern UART_HandleTypeDef g_uart3_handle;

#define CMD_TABLE_SIZE (sizeof(cmd_table) / sizeof(cmd_map_t))

typedef struct {
    uint16_t light;
    float temperature;
    float cpu_temperature;
} SensorData_t;


QueueHandle_t sensorDataQueue; /* ADC数据队列 */
SemaphoreHandle_t mqtt_semaphoreMutex; /* 打印信号量 */
TimerHandle_t digitalTimer;
TimerHandle_t clockTimer;


void digital_timer_callback(TimerHandle_t xTimer);


void nec_infrared_task(void *pvParameters);
void RXCAN_task(void *pvParameters);
void key_task(void *pvParameters);
void ESP8266_task(void *pvParameters);
void OLED_task(void *pvParameters);
void ADC_task(void *pvParameters);
void RS485_task(void *pvParameters);
void Control_task(void *pvParameters);
void handle_sensor_query_cmd(uint8_t *data, uint8_t len);
void handle_sys_cmd(uint8_t *data, uint8_t len);
void handle_time_sync_cmd(uint8_t *data, uint8_t len);
void handle_esp_cmd(uint8_t *data, uint8_t len);


const cmd_map_t cmd_table[] = {
    {0x00, handle_led_cmd},
    {0x01, handle_beep_cmd},
    {0x02, handle_decision_tree_cmd},
    {0x03, handle_sensor_query_cmd},
    {0x04, handle_sys_cmd},
    {0x05, handle_oled_cmd},
    {0x06, handle_time_sync_cmd},
    {0x07, handle_esp_cmd},
};

int main()
{
    HAL_Init();                         /* 初始化HAL库 */
    sys_stm32_clock_init(RCC_PLL_MUL9); /* 设置时钟, 72Mhz */
    MX_TIM1_Init();
    MX_TIM2_Init();
    MX_TIM3_Init();
    MX_TIM4_Init();
    delay_init(72);     /* 延时初始化 */
    usart_init(115200); /* 初始化串口，波特率115200 */
    LED_Init();
    KEY_Init();
    extix_init();       /* 初始化外部中断 */
    MyCAN_Init();
    adc_init();
    BEEP_Init();
    RS485_Init();

    
    
    sensorDataQueue = xQueueCreate(1, sizeof(SensorData_t));
    SensorData_t initData = {0};
    xQueueOverwrite(sensorDataQueue, &initData);
    mqtt_semaphoreMutex = xSemaphoreCreateMutex(); /* 创建互斥信号量 */
    
    digitalTimer = xTimerCreate("digitalTimer", pdMS_TO_TICKS(1), pdTRUE, NULL, digital_timer_callback);
    xTimerStart(digitalTimer, 0);


    // xTaskCreate(nec_infrared_task, "nec_infrared_task", 128, NULL, 3, NULL);  //红外线接收
    // xTaskCreate(key_task, "key_task", 256, NULL, 4, NULL);       // 按键扫描
    // xTaskCreate(ESP8266_task, "ESP8266_task", 512, NULL, 5, NULL); // ESP8266
    // xTaskCreate(OLED_task, "OLED_task", 128, NULL, 3, NULL);
    // xTaskCreate(ADC_task, "ADC_task", 256, NULL, 5, NULL);
    // xTaskCreate(RXCAN_task, "RXCAN_task", 256, NULL, 3, NULL);
    // xTaskCreate(Control_task, "Control_task", 256, NULL, 3, NULL);
    xTaskCreate(RS485_task, "RS485_task", 256, NULL, 3, NULL);

    vTaskStartScheduler();

    while (1)
    {

    }
}

void digital_timer_callback(TimerHandle_t xTimer)
{
    (void) xTimer;
    static bool firstRun = true;
    if (firstRun) {
        PrintTime(mode?hour:year, mode?min:mon, mode?sec:day);
    }else {
        PrintLED(sec % 10);
    }
    firstRun = !firstRun;
}


void RS485_task(void *pvParameters)
{
    (void)pvParameters;
    while (1)
    {
        Require_data();
        vTaskDelay(pdMS_TO_TICKS(1000));
        // if (RS485_ReceiveFlag())
        // {
        //     uint16_t data = Receive_data();
        //     printf("Received data: %d\r\n", data);
        // }
        // vTaskDelay(pdMS_TO_TICKS(2000));
    }
}




void ADC_task(void *pvParameters)
{
    (void)pvParameters;
    SensorData_t Data = {0};
    while (1)
    {
        if (xSemaphoreTake(mqtt_semaphoreMutex, (TickType_t)1000) == pdTRUE)
        {
            if (xQueuePeek(sensorDataQueue, &Data, (TickType_t)1000) == pdTRUE)
            {
                Data.light = adc_get_result(ADC_VRO_CHY);
                Data.temperature = GetTemperature();
                Data.cpu_temperature = GetCPUTemperature();
                xQueueOverwrite(sensorDataQueue, &Data);
            }
            xSemaphoreGive(mqtt_semaphoreMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void Control_task(void *pvParameters)
{
    (void)pvParameters;
    SensorData_t Data = {0};
    while (1)
    {
        if (decision_tree_able) {
            if (xQueuePeek(sensorDataQueue, &Data, (TickType_t)1000) == pdTRUE)
            {
                adc_push(Data.light);
                float features[6];
                compute_features(adc_buf, features);
                int prediction = decision_tree_predict(features);
                if (prediction == 1)
                {
                    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0, GPIO_PIN_SET);
                }
                else
                {
                    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0, GPIO_PIN_RESET);
                }
            }
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}


void RXCAN_task(void *pvParameters)
{
    (void)pvParameters;
    uint32_t RxID;
    uint8_t RxLength;
    uint8_t RxData[8];
    while (1)
    {
        if (MyCAN_ReceiveFlag())
        {
            if(MyCAN_Receive(&RxID, &RxLength, RxData))
            {
                HAL_UART_Transmit(&g_uart1_handle, RxData, RxLength, 100);
                cmd_table[RxData[0]].handler(RxData, RxLength-2);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}





void ESP8266_task(void *pvParameters)
{
    (void)pvParameters;
    SensorData_t SendData = {0};
    char payload[128];
    if(xSemaphoreTake(mqtt_semaphoreMutex, (TickType_t)1000) == pdTRUE) {
        ESP8266_Init();
        ESP8266_CONN_WIFI();
        ESP8266_GetCurrentTime(&year, &mon, &day, &hour, &min, &sec);
        ESP8266_RECONN_MQTT();
        xSemaphoreGive(mqtt_semaphoreMutex);
    }
    while (1)
    {
        if (xQueuePeek(sensorDataQueue, &SendData, (TickType_t)1000) == pdTRUE)
        {
            snprintf(payload, sizeof(payload), "{\"light\": %d, \"temperature\": %.2f, \"cpu_temperature\": %.2f}\r\n", SendData.light, SendData.temperature, SendData.cpu_temperature);
        }
        if (xSemaphoreTake(mqtt_semaphoreMutex, (TickType_t)1000) == pdTRUE) {
            if (!wifi_connected) {
                while (!wifi_connected) {
                    ESP8266_CONN_WIFI();
                    delay_ms(500);
                }
            }
            if (!mqtt_connected) {
                if (!ESP8266_ISCONN_MQTT())
                {
                    ESP8266_RECONN_MQTT();
                }
                mqtt_connected = true;
            }
            if (!ESP8266_PUBLISH_MQTT(0, "SensorData", payload, 0, 0))
            {
                mqtt_connected = false;
            }
            xSemaphoreGive(mqtt_semaphoreMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


void OLED_task(void *pvParameters)
{
    (void)pvParameters;
    OLED_Init();
    SensorData_t SendData = {0};
    while (1)
    {
        if (oled_mode == Sensor_mode) {
            if (xQueuePeek(sensorDataQueue, &SendData, (TickType_t) 1000) == pdTRUE)
            {
                Show_sensor(SendData.light, SendData.temperature, SendData.cpu_temperature);
            }
        }else if(oled_mode == Datetime_mode) {
            Show_time(year, mon, day, hour, min, sec);
        }else if(oled_mode == String_mode) {
            Show_string();
        }        
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void key_task(void *pvParameters)
{
    (void)pvParameters;
    while (1)
    {
        key_scan();
        if (key1_state)
        {
            HAL_GPIO_TogglePin(GPIOE, GPIO_PIN_0);
            key1_state = false;
        }
        if (key2_state)
        {
            key2_state = false;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}





// void Infrared_task(void *pvParameters)
// {
//     (void)pvParameters;
//     InfraredCodingInit();
//     while (1)
//     {
//         InfraredNECSend(0x00, 0x01);
//         vTaskDelay(pdMS_TO_TICKS(2000));
//     }
// }



void nec_infrared_task(void *pvParameters)
{
    (void)pvParameters;
    Infrared_RecvInit();
    while (1)
    {
        if (InfraredRecvState == 1)
        {
            printf ("0x%02X 0x%02X 0x%02X 0x%02X\r\n", InfraredRecvData[0], InfraredRecvData[1], InfraredRecvData[2], InfraredRecvData[3]);
            // HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0 << InfraredRecvData[0], InfraredRecvData[2] ? GPIO_PIN_SET : GPIO_PIN_RESET);
            InfraredRecvState = 0;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}



void handle_sensor_query_cmd(uint8_t *data, uint8_t len)
{
    SensorData_t SendData = {0};
    uint8_t SensorData[8];
    if (data[1] == 0x01) {
        if (xQueuePeek(sensorDataQueue, &SendData, (TickType_t)1000) == pdTRUE)
        {
            SensorData[0] = (SendData.light >> 8) & 0xFF;
            SensorData[1] = SendData.light & 0xFF;
            uint16_t temp = (uint16_t)(SendData.temperature * 100);
            SensorData[2] = (temp >> 8) & 0xFF;
            SensorData[3] = temp & 0xFF;
            uint16_t cpu_temp = (uint16_t)(SendData.cpu_temperature * 100);
            SensorData[4] = (cpu_temp >> 8) & 0xFF;
            SensorData[5] = cpu_temp & 0xFF;
            MyCAN_Transmit(0x04, 6, SensorData);
        }
    }
}

void handle_sys_cmd(uint8_t *data, uint8_t len)
{
    if (data[1] == 0x01) {
        NVIC_SystemReset();
    }
}


void handle_time_sync_cmd(uint8_t *data, uint8_t len)
{
    if (data[1] == 0x01) {
        uint8_t SendData[8];
        SendData[0] = year;
        SendData[1] = mon;
        SendData[2] = day;
        SendData[3] = hour;
        SendData[4] = min;
        SendData[5] = sec;
        MyCAN_Transmit(0x06, 6, SendData);
    }else if(data[1] == 0x02) {
        year = data[2];
        mon = data[3];
        day = data[4];
    }else if(data[1] == 0x03) {
        hour = data[2];
        min = data[3];
        sec = data[4];
    }
}

void handle_esp_cmd(uint8_t *data, uint8_t len)
{
    if (data[1] == 0x01) {
        ESP8266_CONN_WIFI();
    }else if (data[1] == 0x02) {
        ESP8266_RECONN_MQTT();
    }else if(data[1] == 0x03) {
        if (!wifi_connected) {
            printf("WiFi not connected, cannot publish MQTT\r\n");
            return;
        } 
        SensorData_t SendData = {0};
        char payload[128];
        if (xQueuePeek(sensorDataQueue, &SendData, (TickType_t)1000) == pdTRUE)
        {
            snprintf(payload, sizeof(payload), "{\"light\": %d, \"temperature\": %.2f, \"cpu_temperature\": %.2f}\r\n", SendData.light, SendData.temperature, SendData.cpu_temperature);
            if (!ESP8266_PUBLISH_MQTT(0, "SensorData", payload, 0, 0))
            {
                mqtt_connected = false;
            }
        }
    }
}


HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{
    return HAL_OK;
}

/* 错误处理函数，当 HAL 库初始化失败时会调用 */
void Error_Handler(void)
{
    /* 用户可以在这里添加自己的错误处理代码，例如点亮一个 LED 或输出调试信息 */
    while (1)
    {
        /* 无限循环，也可以使用 HAL_Delay 或闪烁 LED 来指示错误 */
    }
}


