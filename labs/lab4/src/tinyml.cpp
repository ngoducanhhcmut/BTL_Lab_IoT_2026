#include "tinyml.h"
#include "global.h"
#include <TensorFlowLite_ESP32.h>
#include "tensorflow/lite/micro/all_ops_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"
#include "tensorflow/lite/schema/schema_generated.h"

// Model C array sinh từ TFL_For_MCU.py (source thầy)
// File output: TinyML.h, bien: const unsigned char model[]
#if __has_include("model_data.h")
  #include "model_data.h"
  #define MODEL_AVAILABLE 1
#endif

// ============================================================
// TASK 5: TaskTinyML - Phát hiện bất thường
// F0 = g_temperature (thô), F1 = g_humidity (thô)
// KHÔNG chia 60 hay 100 - dùng giá trị thực như lúc train
// Stack >= 4096 bytes
// ============================================================
void TaskTinyML(void *pvParameters) {
#ifdef MODEL_AVAILABLE
    const tflite::Model* tflModel = tflite::GetModel(model);
    if (tflModel->version() != TFLITE_SCHEMA_VERSION) {
        Serial.println("TinyML: Model schema khong khop!");
        vTaskDelete(NULL);
        return;
    }

    static tflite::MicroErrorReporter micro_error_reporter;
    static tflite::AllOpsResolver resolver;

    const int kTensorArenaSize = 8 * 1024;
    static uint8_t tensor_arena[kTensorArenaSize];

    tflite::MicroInterpreter interpreter(tflModel, resolver, tensor_arena, kTensorArenaSize, &micro_error_reporter);
    if (interpreter.AllocateTensors() != kTfLiteOk) {
        Serial.println("TinyML: AllocateTensors that bai!");
        vTaskDelete(NULL);
        return;
    }

    TfLiteTensor* input  = interpreter.input(0);
    TfLiteTensor* output = interpreter.output(0);

    while (1) {
        // F0 = nhiet do thô, F1 = do am thô (khong chuan hoa)
        input->data.f[0] = g_temperature;
        input->data.f[1] = g_humidity;

        if (interpreter.Invoke() == kTfLiteOk) {
            g_anomaly_score = output->data.f[0];
            Serial.print("TinyML anomaly score: ");
            Serial.println(g_anomaly_score, 4);
        } else {
            Serial.println("TinyML: Invoke that bai!");
        }

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
#else
    // Chưa có model - vẫn in cảnh báo và chạy tiếp
    Serial.println("TinyML: Chua co model_data.h - chay che do dummy");
    while (1) {
        g_anomaly_score = 0.0f;
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
#endif
}
