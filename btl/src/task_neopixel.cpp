#include "task_neopixel.h"
#include "shared_data.h"
#include <Adafruit_NeoPixel.h>

#define NEO_PIN   45
#define NEO_COUNT  1

static Adafruit_NeoPixel strip(NEO_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);

// ============================================================
// TASK 2: TaskNeoPixel
// Mau LED theo 3 muc do am:
//   < 60%  : xanh la (kho)
//   60-75% : vang (binh thuong)
//   >= 75% : do (am cao)
// ============================================================
void TaskNeoPixel(void *pvParameters) {
    strip.begin();
    strip.setBrightness(80);
    strip.show();

    while (1) {
        float t = 25.0f, h = 60.0f;
        sd_get_sensor(&t, &h);

        uint32_t color;
        if (h < 60.0f) {
            color = strip.Color(0, 180, 0);     // Xanh la: do am thap
        } else if (h < 75.0f) {
            color = strip.Color(180, 180, 0);   // Vang: do am binh thuong
        } else {
            color = strip.Color(180, 0, 0);     // Do: do am cao
        }

        strip.setPixelColor(0, color);
        strip.show();

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
