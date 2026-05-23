#include "global.h"

// ============================================================
// KHAI BÁO BIẾN TOÀN CỤC
// Các Task giao tiếp với nhau qua các biến này
// ============================================================

// Dữ liệu cảm biến
float g_temperature   = 0.0;
float g_humidity      = 0.0;
float g_anomaly_score = 0.0;

// Trạng thái WiFi
bool   g_wifi_connected = false;
String g_wifi_ssid      = "";
String g_wifi_pass      = "";

// Điều khiển từ Web
bool g_led_toggle = false;

// Cấu hình CoreIOT
String g_coreiot_token  = "6XJNXZ47LuyvkkIOJZae";
String g_coreiot_server = "app.coreiot.io";
