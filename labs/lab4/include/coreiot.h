#ifndef COREIOT_H
#define COREIOT_H

#include <Arduino.h>

// Task 6: Gửi dữ liệu lên CoreIOT qua MQTT
// Chờ WiFi kết nối rồi gửi mỗi 10 giây
void TaskCoreIOT(void *pvParameters);

#endif
