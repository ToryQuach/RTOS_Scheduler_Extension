// test/native_stubs/freertos/FreeRTOS.h
#ifndef FREERTOS_STUB_H
#define FREERTOS_STUB_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef int BaseType_t;
typedef unsigned int UBaseType_t;
typedef uint32_t TickType_t;
typedef void* TaskHandle_t;

#define pdTRUE 1
#define pdFALSE 0
#define pdPASS pdTRUE
#define pdFAIL pdFALSE
#define portMAX_DELAY ((TickType_t)0xffffffffUL)
#define pdMS_TO_TICKS(ms) ((TickType_t)(ms))
#define configMAX_TASK_NAME_LEN 16

#ifndef configASSERT
#define configASSERT(x) ((void)(x))
#endif

static inline void* pvPortMalloc(size_t size) {
    return malloc(size);
}

static inline void vPortFree(void* ptr) {
    free(ptr);
}

#include "task.h"

#endif