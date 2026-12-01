#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define EDF_DEFAULT_PRIORITY 5

typedef struct EDF_TaskHandle_t EDF_TaskHandle_t;

// Task creation functions
BaseType_t xTaskCreateEDF(TaskFunction_t pxTaskCode, const char* const pcName, 
                    const configSTACK_DEPTH_TYPE usStackDepth, void* const pvParameters, 
                    TickType_t xRelativeDeadline, EDF_TaskHandle_t* const pxCreatedTask);

BaseType_t xTaskCreatePinnedToCoreEDF(TaskFunction_t pxTaskCode, const char * const pcName,
                                        const uint32_t ulStackDepth, void * const pvParameters,
                                        TickType_t xRelativeDeadline, EDF_TaskHandle_t * const pxCreatedTask,
                                        const BaseType_t xCoreID);