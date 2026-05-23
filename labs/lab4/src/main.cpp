#include <Arduino.h>
#include <Wire.h>
#include "global.h"
#include "ledblinky.h"
#include "task_actuator.h"
#include "task_sensor.h"
#include "task_webserver.h"
#include "tinyml.h"
#include "coreiot.h"

// ============================================================
// Lab 4 - YoloUNO (ESP32-S3) + FreeRTOS
// Tất cả logic nằm trong 6 Task, loop() để trống
// Giao tiếp giữa các Task qua biến toàn cục trong global.h
// ============================================================

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("=== Lab 4 Start ===");

    // Khoi dong I2C cho DHT20 (SDA=11, SCL=12)
    Wire.begin(11, 12);

    // Task 1: LED đơn GPIO 48, chớp theo nhiệt độ
    xTaskCreate(LED_Blinky,     "LED_Blinky",   2048, NULL, 1, NULL);

    // Task 2: NeoPixel GPIO 45, màu theo độ ẩm + WiFi
    xTaskCreate(neo_blinky,     "NeoPixel",     2048, NULL, 1, NULL);

    // Task 3: Đọc DHT20 I2C (SDA=11, SCL=12), 5 giây/lần
    xTaskCreate(TaskSensor,     "DHT20",        4096, NULL, 2, NULL);

    // Task 4: Web server AP mode 192.168.4.1
    xTaskCreate(TaskWebServer,  "WebServer",    8192, NULL, 2, NULL);

    // Task 5: TinyML phát hiện bất thường, stack >= 4096
    xTaskCreate(TaskTinyML,     "TinyML",       8192, NULL, 1, NULL);

    // Task 6: Gửi CoreIOT qua MQTT, chờ WiFi rồi gửi 10s/lần
    xTaskCreate(TaskCoreIOT,    "CoreIOT",      4096, NULL, 1, NULL);

    // Task 7: Dieu khien LED module 4 den (D5-D8) + quat (D3-D4)
    xTaskCreate(TaskFanLED,     "FanLED",       2048, NULL, 1, NULL);
}

void loop() {
    // Để trống - tất cả logic trong RTOS Tasks
}
