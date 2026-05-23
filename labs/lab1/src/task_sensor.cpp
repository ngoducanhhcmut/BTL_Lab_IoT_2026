#include "task_sensor.h"
#include "global.h"
#include <Wire.h>
#include "DHT20.h"

// ============================================================
// TASK 2: TaskSensor - Doc cam bien DHT20
// SDA = GPIO 11, SCL = GPIO 12 (khe mau do tren Yolo Uno)
// Chu ky: 5 giay/lan
// ============================================================
void TaskSensor(void *pvParameters) {
    // Khoi tao doi tuong LOCAL ben trong Task (khong dung bien toan cuc)
    DHT20 dht(&Wire);
    dht.begin();

    while (1) {
        // Buoc 1: goi read() de thiet bi vat ly lay mau
        int status = dht.read();

        if (status == 0) {
            // Buoc 2: goi get() de trich xuat so lieu, ghi vao bien toan cuc
            g_temperature = dht.getTemperature();
            g_humidity    = dht.getHumidity();

            Serial.print("Nhiet do: ");
            Serial.print(g_temperature, 1);
            Serial.print(" C  |  Do am: ");
            Serial.print(g_humidity, 1);
            Serial.println(" %");
        } else {
            Serial.println("Loi: Khong doc duoc DHT20!");
        }

        // 5 giay doc 1 lan
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
