// test/native_stubs/freertos/task.h
#ifndef TASK_STUB_H
#define TASK_STUB_H

#include <stdint.h>
#include "FreeRTOS.h"

typedef BaseType_t (*TaskFunction_t)(void*);

static inline void vTaskDelay(TickType_t ticks) {
    (void)ticks;
}

static inline uint32_t ulTaskNotifyTake(BaseType_t xClearCountOnExit, TickType_t xTicksToWait) {
    (void)xClearCountOnExit;
    (void)xTicksToWait;
    return 1;
}

static inline BaseType_t xTaskNotifyGive(TaskHandle_t xTaskToNotify) {
    (void)xTaskToNotify;
    return pdPASS;
}

static inline void vTaskDelete(TaskHandle_t xTaskToDelete) {
    (void)xTaskToDelete;
}

static inline void vTaskSuspend(TaskHandle_t xTaskToSuspend) {
    (void)xTaskToSuspend;
}

static inline void vTaskResume(TaskHandle_t xTaskToResume) {
    (void)xTaskToResume;
}

static inline TickType_t xTaskGetTickCount(void) {
    return 0;
}

static inline BaseType_t xTaskCreate(
    void (*pvTaskCode)(void*),
    const char* const pcName,
    const uint32_t usStackDepth,
    void* const pvParameters,
    UBaseType_t uxPriority,
    TaskHandle_t* const pxCreatedTask
) {
    (void)pvTaskCode;
    (void)pcName;
    (void)usStackDepth;
    (void)pvParameters;
    (void)uxPriority;
    if (pxCreatedTask != NULL) {
        *pxCreatedTask = NULL;
    }
    return pdPASS;
}

#endif