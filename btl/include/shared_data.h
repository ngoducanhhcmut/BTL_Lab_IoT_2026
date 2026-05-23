#ifndef SHARED_DATA_H
#define SHARED_DATA_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

// Khoi tao mutex - goi truoc khi tao bat ky task nao
void sd_init();

// Du lieu cam bien (DHT20)
void sd_set_sensor(float temperature, float humidity);
void sd_get_sensor(float *temperature, float *humidity);

// Ket qua TinyML
void sd_set_anomaly(float score);
float sd_get_anomaly();

// Dieu khien thiet bi 1: Den Board GPIO48
void sd_set_led48(bool state);
bool sd_get_led48();

// Dieu khien thiet bi 2: Den Module D5 (GPIO5)
void sd_set_led_module(bool state);
bool sd_get_led_module();

// Trang thai cam bien: 0=NORMAL, 1=WARNING, 2=CRITICAL
void sd_set_state(uint8_t state);
uint8_t sd_get_state();

// Trang thai WiFi STA
void sd_set_wifi(bool connected, const char *ip);
bool sd_get_wifi_connected();

// Lich su cam bien (circular buffer 20 diem)
#define HISTORY_SIZE 20
struct SensorPoint { float t; float h; };
void sd_add_history(float t, float h);
int  sd_get_history(SensorPoint *buf, int maxLen);

#endif // SHARED_DATA_H
