#include "coreiot.h"
#include "global.h"
#include <WiFi.h>
#include <PubSubClient.h>

#define COREIOT_SERVER  "app.coreiot.io"
#define COREIOT_PORT    1883
#define COREIOT_TOPIC   "v1/devices/me/telemetry"

// ============================================================
// TASK 6: TaskCoreIOT - Gửi telemetry lên CoreIOT
// Chờ WiFi: while(!g_wifi_connected) vTaskDelay(1000)
// Sau đó kết nối MQTT và gửi mỗi 10 giây
// ============================================================
void TaskCoreIOT(void *pvParameters) {
    // Chờ WiFi kết nối
    Serial.println("CoreIOT: Cho WiFi ket noi...");
    while (!g_wifi_connected) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
    Serial.println("CoreIOT: WiFi da ket noi, bat dau ket noi MQTT...");

    WiFiClient wifiClient;
    PubSubClient mqtt(wifiClient);
    mqtt.setServer(COREIOT_SERVER, COREIOT_PORT);

    while (1) {
        // Kết nối lại nếu bị ngắt
        if (!mqtt.connected()) {
            Serial.print("CoreIOT: Ket noi MQTT... ");
            if (mqtt.connect("YoloUNO_Lab4", g_coreiot_token.c_str(), "")) {
                Serial.println("OK");
            } else {
                Serial.print("That bai, rc=");
                Serial.println(mqtt.state());
                vTaskDelay(pdMS_TO_TICKS(5000));
                continue;
            }
        }

        // Gửi dữ liệu theo định dạng ThingsBoard
        String payload = "{";
        payload += "\"temperature\":" + String(g_temperature, 1) + ",";
        payload += "\"humidity\":"    + String(g_humidity, 1)    + ",";
        payload += "\"anomaly\":"     + String(g_anomaly_score, 4);
        payload += "}";

        if (mqtt.publish(COREIOT_TOPIC, payload.c_str())) {
            Serial.print("CoreIOT sent: ");
            Serial.println(payload);
        } else {
            Serial.println("CoreIOT: Gui that bai!");
        }

        mqtt.loop();
        vTaskDelay(pdMS_TO_TICKS(10000));  // 10 giây gửi 1 lần
    }
}
