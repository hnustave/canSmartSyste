#include "myESP8266.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"
#include "FreeRTOS.h"
#include "TIM2_timer.h"
#include "stm32f1xx_hal.h"
#include "task.h"


volatile bool wifi_connected = false;
volatile bool mqtt_connected = false;

char ssid[32] = "hhhhhh";
char password[64] = "111222333";


void ESP8266_Init()
{
    ESP8266_SendCommand("ATE0\r\n", "OK", 50); // 关闭回显
}


bool ESP8266_SETMODE_WIFI()
{
    if (!ESP8266_SendCommand("AT+CWMODE=1\r\n", "OK", 5000))
    {
        printf("Failed to set WiFi mode\r\n");
        return false;
    }
    return true;
}


void ESP8266_CONN_WIFI()
{
    for (int i = 0; i < 5; i++) {
        if (ESP8266_SETMODE_WIFI()) {
            printf("Set WiFi mode Success!!!\r\n");
            break;
        }else {
            printf("Failed to set WiFi mode, retrying...\r\n");
        }
        vTaskDelay(pdMS_TO_TICKS(500));
        if (i == 4) {
            printf("Failed to set WiFi mode after multiple attempts\r\n");
            return;
        }
    }

    char command[128];
    snprintf(command, sizeof(command), "AT+CWJAP=\"%s\",\"%s\"\r\n", ssid, password);
    for (int i = 0; i < 50; i++) {
        if (!ESP8266_SendCommand(command, "OK", 500)) {
            printf("WIFI connection failed\r\n");
        }
        else {
            printf("WIFI CONNECT\r\n");
            wifi_connected = true;
            return ;
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    
}


bool ESP8266_GET_IP()
{
    char command[128];
    snprintf(command, sizeof(command), "AT+CIFSR\r\n");
    if (!ESP8266_SendCommand(command, "WIFI GOT IP", 50))
    {
        printf("Get IP failed\r\n");
        return false;
    }
    return true;
}


bool ESP8266_SET_MQTT(int LinkID, int scheme, char *client_id, char *username, char *password, int cert_key_ID, int CA_ID, char *path)
{
    char command[128];
    snprintf(command, sizeof(command), "AT+MQTTUSERCFG=%d,%d,\"%s\",\"%s\",\"%s\",%d,%d,\"%s\"\r\n", LinkID, scheme, client_id, username, password, cert_key_ID, CA_ID, path);
    for (int i = 0; i < 5; i++) {
        if (!ESP8266_SendCommand(command, "OK", 500)) {
            printf("MQTT setting failed\r\n");
        } else {
            printf("MQTT SET\r\n");
            return true;
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    ESP8266_CLEAN_MQTT();
    return true;
    
}

bool ESP8266_CONN_MQTT(int LinkID, char *ip, int port, int reconnect)
{
    char command[128];
    snprintf(command, sizeof(command), "AT+MQTTCONN=%d,\"%s\",%d,%d\r\n", LinkID, ip, port, reconnect);
    if (!ESP8266_SendCommand(command, "OK", 2000)) {
        printf("MQTT connection failed\r\n");
    }else {
        printf("MQTT CONNECT\r\n");
        mqtt_connected = true;
        return true;
    }
    return false;
}

bool ESP8266_PUBLISH_MQTT(int LinkID, char *topic, char *data, int qos, int retain)
{
    char command[128];
    snprintf(command, sizeof(command), "AT+MQTTPUBRAW=0,\"%s\",%d,1,0\r\n", topic, strlen(data));
    if (!ESP8266_SendCommand(command, ">", 500))
    {
        printf("MQTT publishing SET failed\r\n");
        return false;
    }
    if (!ESP8266_SendCommand(data, "+MQTTPUB:OK", 3000))
    {
        printf("MQTT publishing failed\r\n");
        return false;
    }
    return true;
}

bool ESP8266_SUB_MQTT(int LinkID, char *topic, int qos)
{
    char command[128];
    snprintf(command, sizeof(command), "AT+MQTTSUB=%d,\"%s\",%d\r\n", LinkID, topic, qos);
    if (!ESP8266_SendCommand(command, "OK", 500))
    {
        printf("MQTT subscription failed\r\n");
        return false;
    }else {
        printf("MQTT subscription success\r\n");
    }
    return true;
}

void ESP8266_DATA_MQTT()
{
    if (g_usart3_rx_sta == 0)
        return;

    g_usart3_rx_buf[g_usart3_rx_sta] = 0;

    char *p = strstr((char *)g_usart3_rx_buf, "+MQTTSUBRECV:");
    if (p != NULL)
    {
        printf("MQTT RX: %02X\r\n", p);
    }

    g_usart3_rx_sta = 0; // 清空接收缓冲区  
}

void ESP8266_CLEAN_MQTT()
{
    if(ESP8266_SendCommand("AT+MQTTCLEAN=0\r\n", "OK", 100))
    {
        printf("MQTT clean success\r\n");
    }
}

bool ESP8266_ISCONN_MQTT()
{
    const char *expected_responses[] = {"+MQTTCONN:0,4", "+MQTTCONN:0,5", "+MQTTCONN:0,6"};
    if(ESP8266_SendMultiCommand("AT+MQTTCONN?\r\n", expected_responses, 500)) {
        return true;
    }else {
        printf("MQTT disconnected\r\n");
        return false;
    }
}

void ESP8266_RECONN_MQTT()
{
    while (!mqtt_connected && !ESP8266_ISCONN_MQTT())
    {
        ESP8266_CLEAN_MQTT();
        while (!ESP8266_SET_MQTT(0, 1, "H", "MQTT1", "123456", 0, 0, ""))
        {
            vTaskDelay(pdMS_TO_TICKS(2000));
        }
        if (!ESP8266_CONN_MQTT(0, "47.122.120.18", 1883, 1))
        {
            vTaskDelay(pdMS_TO_TICKS(5000));
        }
        else
        {
            break;
        }
    }
}

bool ESP8266_SendCommand(const char *command, const char *expected_response, uint32_t timeout_ms)
{
    HAL_UART_Transmit(&g_uart3_handle, (uint8_t *)command, strlen(command), 100);
    if (ESP8266_WaitForResponse(expected_response, timeout_ms))
    {
        return true;
    }
    return false;
}

bool ESP8266_WaitForResponse(const char *expected_response, uint32_t timeout_ms)
{
    uint32_t start_time = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start_time) < timeout_ms)
    {
        delay_ms(1);
        g_usart3_rx_buf[g_usart3_rx_sta] = 0;
        if (strstr((char *)g_usart3_rx_buf, expected_response) != NULL)
        {
            g_usart3_rx_sta = 0;
            return true;
        }
        if (strstr((char *)g_usart3_rx_buf, "ERROR") != NULL || strstr((char *)g_usart3_rx_buf, "FAIL") != NULL)
        {
            g_usart3_rx_sta = 0;
            printf("Received error response: %s\r\n", g_usart3_rx_buf);
            return false;
        }
    }
    printf("Unexpected response: %s\r\n", g_usart3_rx_buf);
    g_usart3_rx_sta = 0;
    return false;
}

bool ESP8266_SendMultiCommand(const char *command, const char *expected_response[], uint32_t timeout_ms)
{
    HAL_UART_Transmit(&g_uart3_handle, (uint8_t *)command, strlen(command), 100);
    if (ESP8266_WaitForMultiResponse(expected_response, timeout_ms))
    {
        return true;
    }
    return false;
}

bool ESP8266_WaitForMultiResponse(const char *expected_response[], uint32_t timeout_ms)
{
    uint32_t start_time = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start_time) < timeout_ms)
    {
        delay_ms(100);
        g_usart3_rx_buf[g_usart3_rx_sta] = 0;
        for (int i = 0; expected_response[i] != NULL; i++)
        {
            if (strstr((char *)g_usart3_rx_buf, expected_response[i]) != NULL)
            {
                g_usart3_rx_sta = 0;
                return true;
            }
        }
        if (strstr((char *)g_usart3_rx_buf, "ERROR") != NULL || strstr((char *)g_usart3_rx_buf, "FAIL") != NULL)
        {
            g_usart3_rx_sta = 0;
            printf("Received error response: %s\r\n", g_usart3_rx_buf);
            return false;
        }
    }
    printf("Unexpected response: %s\r\n", g_usart3_rx_buf);
    g_usart3_rx_sta = 0;
    return false;
}

bool ESP8266_GetCurrentTime(int *year, int *mon, int *day, int *hour, int *min, int *sec)
{
    if (!ESP8266_SendCommand("AT+CIPSNTPCFG=1,8,\"ntp.aliyun.com\"\r\n", "OK", 3000))
        return false;
        
    delay_ms(500);

    HAL_UART_Transmit(&g_uart3_handle, (uint8_t *)"AT+CIPSNTPTIME?\r\n", strlen("AT+CIPSNTPTIME?\r\n"), 100);

    uint32_t start = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start) < 5000)
    {
        delay_ms(100);
        if (g_usart3_rx_sta == 0)
            continue;

        g_usart3_rx_buf[g_usart3_rx_sta] = '\0';
        char *p = strstr((char *)g_usart3_rx_buf, "+CIPSNTPTIME:");
        if (p)
        {
            char *t = p + strlen("+CIPSNTPTIME:");
            while (*t == ' ')
                t++; 
            char mon_str[4];
            if (sscanf(t, "%*s %3s %d %d:%d:%d %d", mon_str, day, hour, min, sec, year) == 6)
            {
                const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
                *mon = 0;
                for (int i = 0; i < 12; i++)
                {
                    if (strcmp(mon_str, months[i]) == 0)
                    {
                        *mon = i + 1;
                        break;
                    }
                }
                if (*mon == 0)
                {
                    g_usart3_rx_sta = 0;
                    return false;
                }
                g_usart3_rx_sta = 0;
                printf("DateTime: %04d-%02d-%02d %02d:%02d:%02d\r\n", *year, *mon, *day, *hour, *min, *sec);
                *year %= 100;
                return true;
            }
        }
        if (strstr((char *)g_usart3_rx_buf, "ERROR") || strstr((char *)g_usart3_rx_buf, "FAIL"))
            break;
    }

    g_usart3_rx_sta = 0;
    return false;
}




void edit_ssid(char *new_ssid)
{
    strncpy(ssid, new_ssid, sizeof(ssid) - 1);
    ssid[sizeof(ssid) - 1] = '\0';
}


void edit_password(char *new_password)
{
    strncpy(password, new_password, sizeof(password) - 1);
    password[sizeof(password) - 1] = '\0';
}
// bool ESP8266_GetCurrentTime(int *hour, int *min, int *sec)
// {
//     // 1. 配置 SNTP（每次调用都配置一次，确保时区正确）
//     if (!ESP8266_SendCommand("AT+CIPSNTPCFG=1,8,\"ntp.aliyun.com\"\r\n", "OK", 3000))
//         return false;

//     // 2. 发送查询命令
//     HAL_UART_Transmit(&g_uart3_handle, (uint8_t *)"AT+CIPSNTPTIME?\r\n", strlen("AT+CIPSNTPTIME?\r\n"), 100);

//     // 3. 等待并解析响应
//     uint32_t start = xTaskGetTickCount();
//     while ((xTaskGetTickCount() - start) < 5000)
//     {
//         delay_ms(100);
//         if (g_usart3_rx_sta == 0)
//             continue;

//         g_usart3_rx_buf[g_usart3_rx_sta] = '\0';

//         // 查找时间行
//         char *p = strstr((char *)g_usart3_rx_buf, "+CIPSNTPTIME:");
//         if (p)
//         {
//             char *t = p + strlen("+CIPSNTPTIME:");
//             while (*t == ' ')
//                 t++;
//             // 格式：Sun May 10 17:00:06 2026
//             if (strchr(t, ':') && sscanf(t, "%*s %*s %*d %d:%d:%d", hour, min, sec) == 3)
//             {
//                 g_usart3_rx_sta = 0;
//                 printf("Time: %02d:%02d:%02d\r\n", *hour, *min, *sec);
//                 return true;
//             }
//         }

//         // 遇到错误则退出
//         if (strstr((char *)g_usart3_rx_buf, "ERROR") || strstr((char *)g_usart3_rx_buf, "FAIL"))
//             break;
//     }

//     g_usart3_rx_sta = 0;
//     return false;
// }