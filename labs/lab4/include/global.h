#ifndef GLOBAL_H
#define GLOBAL_H

#include <Arduino.h>

// ============================================================
// BIẾN DỮ LIỆU CẢM BIẾN
// Task Sensor ghi, các Task khác đọc để quyết định hành vi
// ============================================================
extern float g_temperature;   // Nhiệt độ (°C) - đọc từ DHT20
extern float g_humidity;      // Độ ẩm (%) - đọc từ DHT20
extern float g_anomaly_score; // Điểm bất thường TinyML (0.0 - 1.0)

// ============================================================
// BIẾN TRẠNG THÁI WIFI
// Task WebServer ghi khi kết nối thành công
// Task CoreIOT đọc để quyết định có gửi data không
// ============================================================
extern bool   g_wifi_connected; // true khi ESP32 đã kết nối WiFi thành công
extern String g_wifi_ssid;
extern String g_wifi_pass;

// ============================================================
// BIẾN ĐIỀU KHIỂN TỪ WEB (thay đổi bởi WebServer handler)
// Task LED_Blinky đọc và thực thi lệnh GPIO
// ============================================================
extern bool g_led_toggle; // true = bật LED thủ công từ web

// ============================================================
// CẤU HÌNH COREIOT
// ============================================================
extern String g_coreiot_token;
extern String g_coreiot_server;

#endif // GLOBAL_H
