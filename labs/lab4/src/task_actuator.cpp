#include "task_actuator.h"
#include "global.h"
#include <Adafruit_NeoPixel.h>

// ============================================================
// TASK: TaskFanLED - Dieu khien module LED 4 den + quat
// LED module: GPIO 5,6,7,8 | Quat: GPIO 3 (IN1), GPIO 4 (IN2)
// Doc bien toan cuc g_fan_on, g_temperature, g_anomaly_score
// ============================================================
void TaskFanLED(void *pvParameters) {
    // Module LED 4 den (2 chan D5=GPIO5, D6=GPIO6)
    pinMode(LED_MOD_A, OUTPUT); digitalWrite(LED_MOD_A, LOW);
    pinMode(LED_MOD_B, OUTPUT); digitalWrite(LED_MOD_B, LOW);

    while (1) {
        // nhiet do < 30C : D5 sang (2 den)
        // nhiet do >= 30C: D5+D6 sang (4 den)
        if (g_temperature >= 30) {
            digitalWrite(LED_MOD_A, HIGH);
            digitalWrite(LED_MOD_B, HIGH);
        } else {
            digitalWrite(LED_MOD_A, HIGH);
            digitalWrite(LED_MOD_B, LOW);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

// ============================================================
// TASK 2: neo_blinky - NeoPixel LED RGB (GPIO 45)
// Dùng if/else kiểm tra biến toàn cục để chọn màu
// ============================================================
void neo_blinky(void *pvParameters) {
    Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
    strip.begin();
    strip.setBrightness(150);
    strip.show();

    while (1) {
        // Dùng if/else kiểm tra biến toàn cục g_humidity và g_wifi_connected

        if (!g_wifi_connected) {
            // WiFi chưa kết nối: đỏ (theo ví dụ thầy: wifi rớt thì đỏ)
            strip.setPixelColor(0, strip.Color(255, 0, 0));

        } else if (g_humidity < 40) {
            // Độ ẩm khô hanh: cam
            strip.setPixelColor(0, strip.Color(255, 120, 0));

        } else if (g_humidity <= 70) {
            // Độ ẩm bình thường + WiFi mạnh: xanh lá (theo ví dụ thầy: wifi mạnh thì xanh)
            strip.setPixelColor(0, strip.Color(0, 255, 0));

        } else {
            // Độ ẩm cao: xanh dương
            strip.setPixelColor(0, strip.Color(0, 0, 255));
        }

        strip.show();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
