#ifndef TASK_SENSOR_H
#define TASK_SENSOR_H

#include <Arduino.h>

// Task 3: Đọc cảm biến DHT20 qua I2C (SDA=11, SCL=12)
// Gán trực tiếp vào biến toàn cục g_temperature, g_humidity
// Chu kỳ: 5 giây/lần
void TaskSensor(void *pvParameters);

#endif
