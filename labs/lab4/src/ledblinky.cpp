#include "ledblinky.h"
#include "global.h"

#define LED_PIN 48

// ============================================================
// TASK 1: LED_Blinky
// GPIO 48 - Chớp tắt theo nhiệt độ đọc từ biến toàn cục
// ============================================================
void LED_Blinky(void *pvParameters) {
    pinMode(LED_PIN, OUTPUT);

    while (1) {
        // Dùng if/else kiểm tra biến toàn cục để chọn hiệu ứng

        if (g_led_toggle) {
            // Bật LED thủ công từ nút web - handler chỉ đổi biến toàn cục,
            // Task này tự đọc và thực thi
            digitalWrite(LED_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(200));

        } else if (g_temperature >= 35) {
            // Nhiệt độ NGUY HIỂM: chớp rất nhanh 50ms
            digitalWrite(LED_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(50));
            digitalWrite(LED_PIN, LOW);
            vTaskDelay(pdMS_TO_TICKS(50));

        } else if (g_temperature >= 25) {
            // Nhiệt độ CẢNH BÁO: chớp đều 500ms
            digitalWrite(LED_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(500));
            digitalWrite(LED_PIN, LOW);
            vTaskDelay(pdMS_TO_TICKS(500));

        } else {
            // Nhiệt độ BÌNH THƯỜNG: lóe sáng nhanh rồi nghỉ dài
            // Chớp 2 lần nhanh (hiệu ứng lóe sáng) rồi nghỉ
            for (int i = 0; i < 2; i++) {
                digitalWrite(LED_PIN, HIGH);
                vTaskDelay(pdMS_TO_TICKS(100));
                digitalWrite(LED_PIN, LOW);
                vTaskDelay(pdMS_TO_TICKS(100));
            }
            vTaskDelay(pdMS_TO_TICKS(1800));
        }
    }
}
