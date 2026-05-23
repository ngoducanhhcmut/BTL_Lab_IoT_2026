#include "task_coreiot.h"
#include "shared_data.h"
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi STA co dinh (khong can nhap tu web)
#define WIFI_SSID       "1007-H1"
#define WIFI_PASS       "123123123"

#define COREIOT_SERVER  "app.coreiot.io"
#define COREIOT_PORT    1883
#define COREIOT_TOKEN   "6XJNXZ47LuyvkkIOJZae"
#define COREIOT_TOPIC   "v1/devices/me/telemetry"

static void connectWiFi() {
    if (WiFi.status() == WL_CONNECTED) return;
    Serial.println("CoreIOT: Ket noi WiFi STA...");
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    int tries = 0;
    while (WiFi.status() != WL_CONNECTED && tries < 40) {
        vTaskDelay(pdMS_TO_TICKS(500));
        Serial.print(".");
        tries++;
    }
    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("\nCoreIOT: WiFi OK - IP: ");
        Serial.println(WiFi.localIP());
        sd_set_wifi(true, WiFi.localIP().toString().c_str());
    } else {
        Serial.println("\nCoreIOT: WiFi that bai");
        sd_set_wifi(false, "");
    }
}

// ============================================================
// TASK 6: TaskCoreIOT
// Ket noi WiFi STA co dinh luc khoi dong
// Gui telemetry: nhiet do, do am, anomaly, trang thai 2 den
// Gui moi 10 giay; tu dong ket noi lai neu mat ket noi
// ============================================================
void TaskCoreIOT(void *pvParameters) {
    // Cho TaskSensorLCD co du lieu truoc
    vTaskDelay(pdMS_TO_TICKS(3000));

    connectWiFi();

    WiFiClient wifiClient;
    PubSubClient mqtt(wifiClient);
    mqtt.setServer(COREIOT_SERVER, COREIOT_PORT);

    while (1) {
        // Kiem tra WiFi
        if (WiFi.status() != WL_CONNECTED) {
            sd_set_wifi(false, "");
            connectWiFi();
            vTaskDelay(pdMS_TO_TICKS(5000));
            continue;
        }

        // Ket noi MQTT
        if (!mqtt.connected()) {
            Serial.print("CoreIOT: Ket noi MQTT... ");
            if (mqtt.connect("YoloUNO_BTL", COREIOT_TOKEN, "")) {
                Serial.println("OK");
                sd_set_wifi(true, WiFi.localIP().toString().c_str());
            } else {
                Serial.printf("That bai rc=%d\n", mqtt.state());
                vTaskDelay(pdMS_TO_TICKS(5000));
                continue;
            }
        }

        // Gui telemetry
        float t = 25.0f, h = 60.0f;
        sd_get_sensor(&t, &h);

        String payload = "{";
        payload += "\"temperature\":"  + String(t, 1)                  + ",";
        payload += "\"humidity\":"     + String(h, 1)                  + ",";
        payload += "\"anomaly\":"      + String(sd_get_anomaly(), 4)   + ",";
        payload += "\"led_board\":"    + String(sd_get_led48()       ? "true" : "false") + ",";
        payload += "\"led_module\":"   + String(sd_get_led_module()  ? "true" : "false");
        payload += "}";

        if (mqtt.publish(COREIOT_TOPIC, payload.c_str())) {
            Serial.print("CoreIOT sent: ");
            Serial.println(payload);
        } else {
            Serial.println("CoreIOT: Gui that bai!");
        }

        mqtt.loop();
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}
