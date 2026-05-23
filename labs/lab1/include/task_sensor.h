#ifndef TASK_SENSOR_H
#define TASK_SENSOR_H

#include <Arduino.h>

// Task 2: Doc cam bien DHT20 qua I2C (SDA=GPIO11, SCL=GPIO12)
// Ghi ket qua vao bien toan cuc g_temperature, g_humidity
// Chu ky: 5 giay/lan
void TaskSensor(void *pvParameters);

#endif
