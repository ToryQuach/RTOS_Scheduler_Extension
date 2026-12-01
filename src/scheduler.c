#include "scheduler.h"

// Structs
typedef struct EDF_TaskHandle_t
{
    TaskHandle_t taskHandle;

    TickType_t relativeDeadline;
    TickType_t absoluteDeadline;
};

// Task creation functions
BaseType_t xTaskCreateEDF(TaskFunction_t pxTaskCode, const char* const pcName, 
                    const configSTACK_DEPTH_TYPE usStackDepth, void* const pvParameters, 
                    TickType_t xRelativeDeadline, EDF_TaskHandle_t* const pxCreatedTask)
{
    EDF_TaskHandle_t xHandle;
    BaseType_t res = xTaskCreate(pxTaskCode, pcName, usStackDepth, pvParameters, EDF_DEFAULT_PRIORITY, &(xHandle.taskHandle));

    if (res == pdTRUE){
        xHandle.relativeDeadline = xRelativeDeadline;
        xHandle.absoluteDeadline = -1;
        *pxCreatedTask = xHandle;
    }

    return res;
}

BaseType_t xTaskCreatePinnedToCoreEDF(TaskFunction_t pxTaskCode, const char * const pcName,
                                        const uint32_t ulStackDepth, void * const pvParameters,
                                        TickType_t xRelativeDeadline, EDF_TaskHandle_t * const pxCreatedTask,
                                        const BaseType_t xCoreID)
{
    EDF_TaskHandle_t xHandle;
    BaseType_t res = xTaskCreatePinnedToCore(pxTaskCode, pcName, ulStackDepth, pvParameters, EDF_DEFAULT_PRIORITY, &(xHandle.taskHandle), xCoreID);

    if (res == pdTRUE){
        xHandle.relativeDeadline = xRelativeDeadline;
        xHandle.absoluteDeadline = -1;
        *pxCreatedTask = xHandle;
    }
}