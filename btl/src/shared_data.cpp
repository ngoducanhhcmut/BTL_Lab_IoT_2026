#include "shared_data.h"

// ============================================================
// Du lieu dung chung giua cac Task
// Thay the bien toan cuc = Mutex-protected struct
// ============================================================

struct AppData {
    float   temperature;
    float   humidity;
    float   anomaly_score;
    bool    led48;
    bool    led_module;
    bool    wifi_connected;
    uint8_t state;      // 0=NORMAL, 1=WARNING, 2=CRITICAL
};

static AppData       _data  = {25.0f, 60.0f, 0.0f, true, false, false, 0};
static SemaphoreHandle_t _mutex = NULL;

void sd_init() {
    _mutex = xSemaphoreCreateMutex();
}

// -------- Cam bien --------
void sd_set_sensor(float t, float h) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        _data.temperature = t;
        _data.humidity    = h;
        xSemaphoreGive(_mutex);
    }
}

void sd_get_sensor(float *t, float *h) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        *t = _data.temperature;
        *h = _data.humidity;
        xSemaphoreGive(_mutex);
    }
}

// -------- TinyML --------
void sd_set_anomaly(float score) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        _data.anomaly_score = score;
        xSemaphoreGive(_mutex);
    }
}

float sd_get_anomaly() {
    float val = 0.0f;
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        val = _data.anomaly_score;
        xSemaphoreGive(_mutex);
    }
    return val;
}

// -------- Thiet bi 1: Den Board GPIO48 --------
void sd_set_led48(bool state) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        _data.led48 = state;
        xSemaphoreGive(_mutex);
    }
}

bool sd_get_led48() {
    bool val = false;
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        val = _data.led48;
        xSemaphoreGive(_mutex);
    }
    return val;
}

// -------- Thiet bi 2: Den Module D5 --------
void sd_set_led_module(bool state) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        _data.led_module = state;
        xSemaphoreGive(_mutex);
    }
}

bool sd_get_led_module() {
    bool val = false;
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        val = _data.led_module;
        xSemaphoreGive(_mutex);
    }
    return val;
}

// -------- Trang thai --------
void sd_set_state(uint8_t state) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        _data.state = state;
        xSemaphoreGive(_mutex);
    }
}

uint8_t sd_get_state() {
    uint8_t val = 0;
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        val = _data.state;
        xSemaphoreGive(_mutex);
    }
    return val;
}

// -------- WiFi --------
void sd_set_wifi(bool connected, const char *ip) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        _data.wifi_connected = connected;
        xSemaphoreGive(_mutex);
    }
}

bool sd_get_wifi_connected() {
    bool val = false;
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        val = _data.wifi_connected;
        xSemaphoreGive(_mutex);
    }
    return val;
}

// -------- Lich su cam bien --------
static SensorPoint _history[HISTORY_SIZE];
static int _hist_count = 0;
static int _hist_head  = 0;

void sd_add_history(float t, float h) {
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        _history[_hist_head].t = t;
        _history[_hist_head].h = h;
        _hist_head = (_hist_head + 1) % HISTORY_SIZE;
        if (_hist_count < HISTORY_SIZE) _hist_count++;
        xSemaphoreGive(_mutex);
    }
}

int sd_get_history(SensorPoint *buf, int maxLen) {
    int cnt = 0;
    if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        cnt = (_hist_count < maxLen) ? _hist_count : maxLen;
        int start = (_hist_head - cnt + HISTORY_SIZE) % HISTORY_SIZE;
        for (int i = 0; i < cnt; i++)
            buf[i] = _history[(start + i) % HISTORY_SIZE];
        xSemaphoreGive(_mutex);
    }
    return cnt;
}
