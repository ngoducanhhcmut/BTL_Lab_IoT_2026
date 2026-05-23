#ifndef LEDBLINKY_H
#define LEDBLINKY_H

#include <Arduino.h>

// Task 1: Điều khiển đèn LED đơn (GPIO 48)
// Dùng if/else kiểm tra biến toàn cục g_temperature và g_led_toggle
// để tạo các hiệu ứng chớp tắt khác nhau
void LED_Blinky(void *pvParameters);

#endif
