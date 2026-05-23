# YoloUNO IoT FreeRTOS Project

Hệ thống IoT giám sát môi trường với FreeRTOS trên nền tảng **YoloUNO (ESP32-S3)**.

## Cấu trúc thư mục

```
YoloUNO-IoT-FreeRTOS/
├── btl/          # Bài Tập Lớn -- 6 FreeRTOS Tasks, Mutex, Web Dashboard
├── labs/
│   ├── lab1/     # FreeRTOS Task cơ bản, DHT20, LED
│   ├── lab2/     # MQTT Python simulator
│   ├── lab3/     # OTA Update
│   └── lab4/     # Tích hợp TinyML + CoreIOT
└── report/       # Báo cáo LaTeX (Bài Tập Lớn)
```

## Bài Tập Lớn (`btl/`)

### Tính năng
- **6 FreeRTOS Tasks** chạy song song trên ESP32-S3
- **Mutex-protected Shared Data** -- không dùng biến toàn cục
- **Web Dashboard IoT** tại `192.168.4.1`: SVG gauge, biểu đồ lịch sử, điều khiển LED từ xa
- **TinyML** anomaly detection (TFLite Micro)
- **MQTT CoreIOT** telemetry mỗi 10 giây
- **3 trạng thái**: NORMAL / WARNING / CRITICAL

### Phần cứng
| Thành phần | Chân |
|---|---|
| DHT20 (I2C) | SDA=GPIO11, SCL=GPIO12 |
| LED Board | GPIO48 |
| LED Module | GPIO5 (D5) |
| NeoPixel RGB | GPIO45 |

### Cách chạy
1. Mở thư mục `btl/` bằng PlatformIO
2. Build & Upload: `pio run --target upload`
3. Kết nối điện thoại vào WiFi `YoloUNO_BTL` (pass: `12345678`)
4. Mở trình duyệt vào `http://192.168.4.1`

## Video Demo

[Xem video demo tại Google Drive](https://drive.google.com/drive/folders/1rj_mFMIHNBBpEbS9YsBBGjevupieDmo9)

## Môi trường phát triển

- **IDE**: Visual Studio Code + PlatformIO
- **Board**: YoloUNO (ESP32-S3)
- **Framework**: Arduino
- **Platform**: espressif32
