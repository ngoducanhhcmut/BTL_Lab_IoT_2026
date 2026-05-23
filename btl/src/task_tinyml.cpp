#include "task_tinyml.h"
#include "shared_data.h"
#include <TensorFlowLite_ESP32.h>
#include "tensorflow/lite/micro/all_ops_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"
#include "tensorflow/lite/schema/schema_generated.h"

// Model duoc include tu lab4/include/model_data.h (qua build_flags -I)
#if __has_include("model_data.h")
  #include "model_data.h"
  #define MODEL_AVAILABLE 1
#endif

// ============================================================
// TASK 5: TaskTinyML
// Doc T+H tu shared data, chay inference, ghi anomaly score
// Dataset: du lieu nhiet do/do am tu DHT20 trong phong binh thuong
//   - Nhiet do: 24-34 C, Do am: 55-85%
//   - Mau normal: T=26-30, H=60-75
//   - Anomaly score > 0.5: biet bat thuong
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

    tflite::MicroInterpreter interpreter(
        tflModel, resolver, tensor_arena, kTensorArenaSize, &micro_error_reporter);

    if (interpreter.AllocateTensors() != kTfLiteOk) {
        Serial.println("TinyML: AllocateTensors that bai!");
        vTaskDelete(NULL);
        return;
    }

    TfLiteTensor* input  = interpreter.input(0);
    TfLiteTensor* output = interpreter.output(0);
    Serial.println("TinyML: Khoi dong thanh cong");

    while (1) {
        float t = 25.0f, h = 60.0f;
        sd_get_sensor(&t, &h);

        // Dua vao gia tri thuc (khong chuan hoa) giong luc train
        input->data.f[0] = t;
        input->data.f[1] = h;

        if (interpreter.Invoke() == kTfLiteOk) {
            float score = output->data.f[0];
            sd_set_anomaly(score);
            Serial.printf("TinyML anomaly: %.4f\n", score);
        } else {
            Serial.println("TinyML: Invoke that bai!");
        }

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
#else
    Serial.println("TinyML: Khong co model_data.h - che do dummy");
    while (1) {
        sd_set_anomaly(0.0f);
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
#endif
}
