#ifndef __ESP8266_H
#define __ESP8266_H
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

extern volatile bool wifi_connected;
extern volatile bool mqtt_connected;


void ESP8266_Init();
bool ESP8266_SETMODE_WIFI();
void ESP8266_CONN_WIFI();
bool ESP8266_GET_IP();
bool ESP8266_SET_MQTT(int LinkID, int scheme, char *client_id, char *username, char *password, int cert_key_ID, int CA_ID, char *path);
bool ESP8266_CONN_MQTT(int LinkID, char *ip, int port, int reconnect);
bool ESP8266_PUBLISH_MQTT(int LinkID, char *topic, char *data, int qos, int retain);
bool ESP8266_SUB_MQTT(int LinkID, char *topic, int qos);
void ESP8266_DATA_MQTT();
void ESP8266_CLEAN_MQTT(void);
void ESP8266_RECONN_MQTT(void);
bool ESP8266_ISCONN_MQTT(void);
bool ESP8266_SendCommand(const char *command, const char *expected_response, uint32_t timeout_ms);
bool ESP8266_WaitForResponse(const char *expected_response, uint32_t timeout_ms);
bool ESP8266_SendMultiCommand(const char *command, const char *expected_response[], uint32_t timeout_ms);
bool ESP8266_WaitForMultiResponse(const char *expected_response[], uint32_t timeout_ms);
bool ESP8266_GetCurrentTime(int *year, int *mon, int *day, int *hour, int *min, int *sec);
void edit_ssid(char *new_ssid);
void edit_password(char *new_password);
#endif

