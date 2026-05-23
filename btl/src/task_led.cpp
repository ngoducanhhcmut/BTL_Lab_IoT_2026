#include "task_led.h"
#include "shared_data.h"

#define LED_PIN_48   48   // Den board tich hop tren YoloUNO
#define LED_MOD_D5    5   // Den module ngoai chan D5

// ============================================================
// TASK 1: TaskLED
// Den Board GPIO48: nhap nhay theo 3 muc nhiet do
//   < 26C  : cham (750ms)
//   26-31C : trung binh (250ms)
//   >= 31C : nhanh (75ms)
// Den module D5: bat/tat theo web toggle
// ============================================================
void TaskLED(void *pvParameters) {
    pinMode(LED_PIN_48, OUTPUT);
    pinMode(LED_MOD_D5, OUTPUT);
    bool led48_state = false;

    while (1) {
        // Den module luon cap nhat theo trang thai web
        digitalWrite(LED_MOD_D5, sd_get_led_module() ? HIGH : LOW);

        float t = 25.0f, h = 60.0f;
        sd_get_sensor(&t, &h);

        if (!sd_get_led48()) {
            // Den board bi tat tu web
            digitalWrite(LED_PIN_48, LOW);
            vTaskDelay(pdMS_TO_TICKS(200));
            continue;
        }

        // Chon toc do nhap nhay theo nhiet do
        uint32_t half_ms;
        if (t < 26.0f)      half_ms = 750;   // Lanh: cham
        else if (t < 31.0f) half_ms = 250;   // Binh thuong: trung binh
        else                half_ms = 75;    // Nong: nhanh

        led48_state = !led48_state;
        digitalWrite(LED_PIN_48, led48_state ? HIGH : LOW);
        vTaskDelay(pdMS_TO_TICKS(half_ms));
    }
}
