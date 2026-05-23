#include "task_sensor.h"
#include "global.h"
#include <Wire.h>
#include "DHT20.h"

// ============================================================
// TASK 3: TaskSensor - Đọc cảm biến DHT20
// SDA = GPIO 11, SCL = GPIO 12 (khe màu đỏ trên mạch Yolo Uno)
// Chu kỳ: 5 giây/lần
// ============================================================
void TaskSensor(void *pvParameters) {
    DHT20 DHT(&Wire);
    DHT.begin();

    while (1) {
        // Dùng read() để cập nhật dữ liệu mới từ phần cứng
        int status = DHT.read();

        if (status == 0) {
            // Dùng get() để lấy giá trị ra, gán thẳng vào biến toàn cục
            g_temperature = DHT.getTemperature();
            g_humidity    = DHT.getHumidity();

            Serial.print("Nhiet do: ");
            Serial.print(g_temperature, 1);
            Serial.print(" C, Do am: ");
            Serial.print(g_humidity, 1);
            Serial.println(" %");
        } else {
            Serial.println("Loi: Khong doc duoc cam bien DHT20!");
        }

        // 5 giây đọc 1 lần theo yêu cầu
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
