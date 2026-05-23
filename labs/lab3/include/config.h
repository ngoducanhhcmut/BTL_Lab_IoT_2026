#ifndef CONFIG_H
#define CONFIG_H

// ── WiFi (CHI HO TRO 2.4GHz) ────────────────────────────────
// QUAN TRONG: ESP32 khong ho tro 5GHz. Bat buoc dung bang tan 2.4GHz!
#define WIFI_SSID     "1007-H1"
#define WIFI_PASSWORD "123123123"

// ── CoreIOT (ThingsBoard) ────────────────────────────────────
#define TB_SERVER     "app.coreiot.io"
#define TB_PORT       1883
#define TB_TOKEN      "6XJNXZ47LuyvkkIOJZae"

// ── GPIO ─────────────────────────────────────────────────────
#define LED_PIN       GPIO_NUM_48   // LED onboard Yolo Uno
#define DHT20_SDA     11
#define DHT20_SCL     12

#endif
