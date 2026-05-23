/*
 * Lab 3 -- Tich hop ESP32 voi CoreIOT su dung RTOS
 * ===================================================
 * Thu vien local (dat trong lib/):
 *   - ArduinoHttpClient
 *   - ArduinoJson
 *   - PubSubClient
 *   - ThingsBoard 0.12.2
 *
 * RTOS Tasks:
 *   Task 1 (TaskConnection)  - Kiem tra WiFi + TB, reconnect, 10 giay
 *   Task 2 (TaskTelemetry)   - Gui nhiet do, do am len CoreIOT, 10 giay
 *   Task 3 (TaskAttributes)  - Gui MAC, IP, SSID, Channel len CoreIOT
 *   Task 4 (TaskLEDControl)  - Doc bien toan cuc, dieu khien LED GPIO 48
 *
 * RPC: setSwitchValue <- ten method phai khop 100% voi Dashboard
 * loop() DE TRONG HOAN TOAN
 * ===================================================
 */

#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <ThingsBoard.h>
#include <Arduino_MQTT_Client.h>
#include "DHT20.h"
#include "config.h"

// ── ThingsBoard client (API moi 0.12.2: can Arduino_MQTT_Client wrapper) ──
WiFiClient            wifiClient;
Arduino_MQTT_Client   mqttClient(wifiClient);
ThingsBoard           tb(mqttClient, 512);

// ── Bien toan cuc giao tiep giua Task ───────────────────────
// RPC callback chi doi bien nay, KHONG goi digitalWrite truc tiep
volatile bool g_ledState = false;

// ── RPC Callback -- ten method PHAI khop 100% voi Dashboard ─
RPC_Response processSwitchChange(const RPC_Data &data) {
    // Ten "setSwitchValue" phai gio y chang voi RPC method tren CoreIOT
    g_ledState = data;   // Cap nhat bien toan cuc
    Serial.printf("[RPC] setSwitchValue nhan: %s\n",
                  g_ledState ? "ON" : "OFF");
    return RPC_Response("value", g_ledState);
}

// Mang cac RPC callback dang ky voi ThingsBoard
const std::array<RPC_Callback, 1U> rpcCallbacks = {{
    { "setSwitchValue", processSwitchChange }
}};

// ── WiFi connect helper ──────────────────────────────────────
void connectWifi() {
    if (WiFi.status() == WL_CONNECTED) return;
    Serial.printf("[WiFi] Dang ket noi %s (2.4GHz) ...\n", WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    int tries = 0;
    while (WiFi.status() != WL_CONNECTED && tries++ < 20) {
        vTaskDelay(pdMS_TO_TICKS(500));
        Serial.print(".");
    }
    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("\n[WiFi] Connected! IP: %s\n",
                      WiFi.localIP().toString().c_str());
    } else {
        Serial.println("\n[WiFi] Ket noi that bai!");
    }
}

// ── ThingsBoard connect helper ───────────────────────────────
void connectThingsBoard() {
    if (tb.connected()) return;
    Serial.printf("[TB] Dang ket noi %s:%d ...\n", TB_SERVER, TB_PORT);
    if (tb.connect(TB_SERVER, TB_TOKEN, TB_PORT)) {
        Serial.println("[TB] Ket noi thanh cong!");
        // Dang ky RPC sau khi ket noi thanh cong
        tb.RPC_Subscribe(rpcCallbacks.cbegin(), rpcCallbacks.cend());
        Serial.println("[TB] RPC da dang ky (setSwitchValue).");
    } else {
        Serial.println("[TB] Ket noi that bai!");
    }
}

// ============================================================
// TASK 1: TaskConnection
// Kiem tra WiFi + ThingsBoard, tu dong reconnect neu roc mang
// Chu ky kiem tra ket noi: 10 giay
// tb.loop() chay moi 100ms de xu ly RPC kip thoi (tranh timeout)
// ============================================================
void TaskConnection(void *pvParameters) {
    TickType_t lastConnCheck = 0;
    while (1) {
        TickType_t now = xTaskGetTickCount();
        // Kiem tra ket noi moi 10 giay
        if ((now - lastConnCheck) >= pdMS_TO_TICKS(10000)) {
            lastConnCheck = now;
            if (WiFi.status() != WL_CONNECTED) {
                Serial.println("[Connection] WiFi roc, dang ket noi lai...");
                connectWifi();
            }
            if (WiFi.status() == WL_CONNECTED && !tb.connected()) {
                Serial.println("[Connection] TB roc, dang ket noi lai...");
                connectThingsBoard();
            }
        }
        // Xu ly MQTT/RPC moi 100ms de khong bi timeout tren Dashboard
        if (tb.connected()) {
            tb.loop();
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

// ============================================================
// TASK 2: TaskTelemetry
// Doc cam bien DHT20, gui temperature + humidity len CoreIOT
// Dung sendTelemetryData, chu ky 10 giay
// ============================================================
void TaskTelemetry(void *pvParameters) {
    DHT20 dht(&Wire);
    dht.begin();

    while (1) {
        if (tb.connected()) {
            if (dht.read() == 0) {
                float temperature = dht.getTemperature();
                float humidity    = dht.getHumidity();

                // Gui telemetry len tab "Latest telemetry" tren CoreIOT
                tb.sendTelemetryData("temperature", temperature);
                tb.sendTelemetryData("humidity",    humidity);

                Serial.printf("[Telemetry] T=%.1f C  H=%.1f %%\n",
                              temperature, humidity);
            } else {
                Serial.println("[Telemetry] Loi doc DHT20!");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10000));  // Gui moi 10 giay
    }
}

// ============================================================
// TASK 3: TaskAttributes
// Gui thong tin thiet bi len tab "Client attributes" tren CoreIOT
// Dung sendAttributeData
// ============================================================
void TaskAttributes(void *pvParameters) {
    // Gui 1 lan sau khi ket noi on dinh
    vTaskDelay(pdMS_TO_TICKS(5000));

    while (1) {
        if (tb.connected() && WiFi.status() == WL_CONNECTED) {
            // Gui cac Client Attributes len CoreIOT
            tb.sendAttributeData("mac_address",
                                 WiFi.macAddress().c_str());
            tb.sendAttributeData("local_ip",
                                 WiFi.localIP().toString().c_str());
            tb.sendAttributeData("wifi_ssid",
                                 WiFi.SSID().c_str());
            tb.sendAttributeData("wifi_channel",
                                 (int)WiFi.channel());

            Serial.printf("[Attributes] MAC=%s  IP=%s  SSID=%s  CH=%d\n",
                          WiFi.macAddress().c_str(),
                          WiFi.localIP().toString().c_str(),
                          WiFi.SSID().c_str(),
                          WiFi.channel());
        }
        // Attributes khong thay doi nhieu, gui moi 30 giay
        vTaskDelay(pdMS_TO_TICKS(30000));
    }
}

// ============================================================
// TASK 4: TaskLEDControl
// Doc bien toan cuc g_ledState, thuc thi GPIO
// KHONG co digitalWrite trong RPC callback de tranh race condition
// ============================================================
void TaskLEDControl(void *pvParameters) {
    pinMode(LED_PIN, OUTPUT);
    while (1) {
        digitalWrite(LED_PIN, g_ledState ? HIGH : LOW);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

// ============================================================
// SETUP & LOOP
// ============================================================
void setup() {
    Serial.begin(115200);
    delay(1000);

    // Khoi dong I2C cho DHT20
    Wire.begin(DHT20_SDA, DHT20_SCL);

    Serial.println("=== Lab 3: ESP32 + CoreIOT + RTOS ===");
    Serial.println("WiFi: Chi ho tro 2.4GHz!");

    // Ket noi WiFi truoc khi tao Task
    connectWifi();

    // Tao 4 RTOS Tasks chay song song
    xTaskCreate(TaskConnection, "Connection", 4096, NULL, 3, NULL);
    xTaskCreate(TaskTelemetry,  "Telemetry",  4096, NULL, 2, NULL);
    xTaskCreate(TaskAttributes, "Attributes", 4096, NULL, 1, NULL);
    xTaskCreate(TaskLEDControl, "LED",        2048, NULL, 1, NULL);
}

void loop() {
    // DE TRONG HOAN TOAN -- FreeRTOS quan ly toan bo
}
