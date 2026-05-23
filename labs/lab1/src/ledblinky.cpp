#include "ledblinky.h"
#include "global.h"

#define LED_PIN 48

// ============================================================
// TASK 1: LED_Blinky - Dieu khien LED don (GPIO 48)
// Doc bien toan cuc g_temperature, if/else chon kieu chop
// ============================================================
void LED_Blinky(void *pvParameters) {
    pinMode(LED_PIN, OUTPUT);

    while (1) {
        if (g_temperature >= 35) {
            // NGUY HIEM: chop rat nhanh 50ms
            digitalWrite(LED_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(50));
            digitalWrite(LED_PIN, LOW);
            vTaskDelay(pdMS_TO_TICKS(50));

        } else if (g_temperature >= 25) {
            // CANH BAO: chop deu 500ms
            digitalWrite(LED_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(500));
            digitalWrite(LED_PIN, LOW);
            vTaskDelay(pdMS_TO_TICKS(500));

        } else {
            // BINH THUONG: loe 2 lan nhanh roi nghi dai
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
