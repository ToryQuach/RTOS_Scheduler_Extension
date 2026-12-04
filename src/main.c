#include <stdio.h>
#include "scheduler.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "MAIN";

void callback(void) {
    ESP_LOGI(TAG, "Hello");
}

void app_main(void) {
    ESP_LOGI(TAG, "Starting application");

    if (!schedulerInit()) {
        ESP_LOGE(TAG, "Scheduler initialization failed");
        return;
    }

    ESP_LOGI(TAG, "Scheduler initialized");

    if (!schedulerAddTask(1, 200, 50, 30, 0, callback)) {
        ESP_LOGE(TAG, "Failed to register task");
        return;
    }

    ESP_LOGI(TAG, "Task registered");

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}