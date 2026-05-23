#include "task_sensor_lcd.h"
#include "shared_data.h"
#include <DHT20.h>
#include <Wire.h>

// ============================================================
// TASK 3: TaskSensorLCD (khong dung LCD vat ly)
// Doc DHT20 moi 5 giay, tinh trang thai, ghi vao shared data
// Trang thai hien thi tren Web Server (IoT-friendly hon LCD)
//   NORMAL   : T < 28 va H < 70
//   WARNING  : T 28-33 hoac H 70-80
//   CRITICAL : T > 33 hoac H > 80
// ============================================================
void TaskSensorLCD(void *pvParameters) {
    DHT20 dht20(&Wire);
    dht20.begin();
    vTaskDelay(pdMS_TO_TICKS(2000));

    while (1) {
        int status = dht20.read();
        if (status == DHT20_OK) {
            float t = dht20.getTemperature();
            float h = dht20.getHumidity();
            if (t > -10.0f && t < 80.0f) {
                sd_set_sensor(t, h);
                sd_add_history(t, h);

                // Tinh va ghi trang thai
                uint8_t state;
                if (t > 33.0f || h > 80.0f)      state = 2;  // CRITICAL
                else if (t > 28.0f || h > 70.0f)  state = 1;  // WARNING
                else                               state = 0;  // NORMAL
                sd_set_state(state);

                const char* labels[] = {"NORMAL", "WARNING", "CRITICAL"};
                Serial.printf("Sensor: T=%.1f H=%.1f -> %s\n", t, h, labels[state]);
            }
        } else {
            Serial.println("Sensor: Doc DHT20 that bai");
        }

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
