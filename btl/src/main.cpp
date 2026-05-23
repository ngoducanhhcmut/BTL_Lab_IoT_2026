#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include "shared_data.h"
#include "task_led.h"
#include "task_neopixel.h"
#include "task_sensor_lcd.h"
#include "task_webserver.h"
#include "task_tinyml.h"
#include "task_coreiot.h"

// ============================================================
// BTL - YoloUNO (ESP32-S3) FreeRTOS 6 Task
//
// Kien truc: KHONG co bien toan cuc
//   Du lieu chia se giua cac Task qua Mutex (shared_data.h)
//
// Task 1 - TaskLED:       Den board GPIO48 nhap nhay theo T
//                         Den module D5 theo web
// Task 2 - TaskNeoPixel:  NeoPixel GPIO45 doi mau theo H
// Task 3 - TaskSensorLCD: Doc DHT20, hien LCD I2C 16x2
// Task 4 - TaskWebServer: Web AP 192.168.4.1, 2 nut dieu khien
// Task 5 - TaskTinyML:    Phat hien bat thuong T+H bang TinyML
// Task 6 - TaskCoreIOT:   WiFi STA co dinh + MQTT CoreIOT
//
// Phan cung:
//   GPIO48 = Den board tich hop
//   GPIO45 = NeoPixel
//   GPIO11 = SDA (DHT20 + LCD I2C)
//   GPIO12 = SCL (DHT20 + LCD I2C)
//   GPIO5  = Den module D5
// ============================================================

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("=== BTL YoloUNO FreeRTOS Start ===");

    // Khoi tao mutex TRUOC khi tao bat ky task nao
    sd_init();

    // DHT20 (0x38) va LCD (0x27) cung bus I2C GPIO11/12
    Wire.begin(11, 12);

    // WiFi mode AP+STA (AP cho web, STA cho CoreIOT)
    WiFi.mode(WIFI_AP_STA);

    // Tao 6 task FreeRTOS
    xTaskCreate(TaskLED,        "TaskLED",       2048, NULL, 1, NULL);
    xTaskCreate(TaskNeoPixel,   "TaskNeoPixel",  2048, NULL, 1, NULL);
    xTaskCreate(TaskSensorLCD,  "TaskSensorLCD", 4096, NULL, 2, NULL);
    xTaskCreate(TaskWebServer,  "TaskWebServer", 8192, NULL, 2, NULL);
    xTaskCreate(TaskTinyML,     "TaskTinyML",    8192, NULL, 1, NULL);
    xTaskCreate(TaskCoreIOT,    "TaskCoreIOT",   4096, NULL, 1, NULL);

    Serial.println("All tasks created.");
}

void loop() {
    // De trong - tat ca logic trong RTOS Tasks
}
