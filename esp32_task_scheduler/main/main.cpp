#include <cstdint>               // std::uint32_t
#include "esp_log.h"             // ESP_LOGI
#include "freertos/FreeRTOS.h"   // FreeRTOS types and macros
#include "freertos/task.h"       // xTaskCreate, vTaskDelay
#include "esp_cpu.h"             // esp_cpu_get_core_id()
#include "WorkerTask.hpp"       // Your workerTask declaration

// Implement workerTask() here
void workerTask([[maybe_unused]] void* parameter)
{
    std::uint32_t count = 0;
    while (true)
    {
        ESP_LOGI("WorkerTask", "Iteration %u on core %u", ++count, esp_cpu_get_core_id());
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 1 second
    }
}

extern "C" void app_main()
{
    ESP_LOGI("TaskScheduler", "Hello from ESP32!");
    const BaseType_t result = xTaskCreate(workerTask, "WorkerTask", 4096, nullptr, 2, nullptr);
    if (result != pdPASS)
    {
        ESP_LOGE("TaskScheduler", "Failed to create worker task");
    }
}
