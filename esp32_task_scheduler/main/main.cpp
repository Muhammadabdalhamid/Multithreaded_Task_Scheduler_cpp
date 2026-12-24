#include "esp_log.h"

namespace {
    constexpr const char* TAG = "TaskScheduler";
}

extern "C" void app_main()
{
    ESP_LOGI(TAG, "Hello from ESP32!");
}
