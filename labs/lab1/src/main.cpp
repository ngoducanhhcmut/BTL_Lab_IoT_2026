#include <Arduino.h>
#include <Wire.h>
#include "global.h"
#include "ledblinky.h"
#include "task_sensor.h"

// ============================================================
// Lab 1 - Temperature & Humidity Sensors
// Board: Yolo Uno (ESP32-S3), Framework: Arduino + FreeRTOS
// loop() de trong - toan bo logic trong RTOS Tasks
// ============================================================

void setup() {
    Serial.begin(115200);
    delay(1000);

    // Khoi dong I2C cho DHT20 (SDA=GPIO11, SCL=GPIO12)
    Wire.begin(11, 12);

    Serial.println("=== Lab 1: Temperature & Humidity Sensors ===");

    // Task 1: Dieu khien LED GPIO 48 theo nhiet do
    xTaskCreate(LED_Blinky,  "LED_Blinky",  2048, NULL, 1, NULL);

    // Task 2: Doc DHT20 moi 5 giay, ghi vao bien toan cuc
    xTaskCreate(TaskSensor,  "DHT20_Sensor", 4096, NULL, 2, NULL);
}

void loop() {
    // De trong - FreeRTOS quan ly toan bo
}
