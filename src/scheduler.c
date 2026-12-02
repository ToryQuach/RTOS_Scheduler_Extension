#include "scheduler.h"
#include "priorityQueue.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <stdint.h>

#define RELEASE_MAX 10U
#define READY_MAX   10U

#define SCHEDULER_MEM_SIZE  2048UL
#define DISPATCHER_MEM_SIZE 2048UL

#define SCHEDULER_PRIORITY  5
#define DISPATCHER_PRIORITY 5

// typedefs

// Structs
struct task{
    uint32_t id;
    
    // Relative time
    TickType_t period;
    TickType_t relativeDeadline;
    TickType_t executionTime;
    
    // Absolute time
    TickType_t nextReleaseTime;
    
    TaskState state;
    TaskHandle_t handle;
};
struct job{
    // Parent task
    EDFTask_t* parent;

    TickType_t absoluteDeadline;
    TickType_t remainingExecutionTime;

    JobState state;
};

// Enums
enum event_type{
    EDF_EVENT_JOB_RELEASED,
    EDF_EVENT_JOB_COMPLETED,
    EDF_EVENT_JOB_BLOCKED,
    EDF_EVENT_JOB_UNBLOCKED,
    EDF_EVENT_TASK_REGISTERED,
    EDF_EVENT_TASK_REMOVED
};
enum task_state{
    TASK_ACTIVE,
    TASK_INACTIVE,
    TASK_SUSPENDED
};
enum job_state{
    JOB_WAITING,
    JOB_READY,
    JOB_RUNNING,
    JOB_BLOCKED,
    JOB_COMPLETED,
    JOB_DEADLINE_MISSED
};

// Global Variables
static priorityQueue releaseQueue;
static priorityQueue readyQueue;
static TaskHandle_t  schedulerTaskHandle    = NULL;
static TaskHandle_t  dispatcherTaskHandle   = NULL;
static QueueHandle_t schedulerQueueHandle;
static QueueHandle_t dispatcherQueueHandle;
static EDFJob_t      runningJob;

// Static functions
static bool compareReleaseTime(EDFTask_t* task1, EDFTask_t* task2){
    return task1->nextReleaseTime < task2->nextReleaseTime;
}
static bool compareAbsoluteDeadline(EDFJob_t* job1, EDFJob_t* job2){
    return job1->absoluteDeadline < job2->absoluteDeadline;
}

static void schedulerTask(void* arg){
    EDFEventType event;
    for (;;){
        if (xQueueReceive(&schedulerQueueHandle, &event, portMAX_DELAY) != pdTRUE) continue;

        switch (event){
            case EDF_EVENT_JOB_RELEASED:
                break;
            case EDF_EVENT_JOB_COMPLETED:
                break;
            case EDF_EVENT_JOB_BLOCKED:
                break;
            case EDF_EVENT_JOB_UNBLOCKED:
                break;
            case EDF_EVENT_TASK_REGISTERED:
                break;
            case EDF_EVENT_TASK_REMOVED:
                break;
            default:
                break;
        }
    }
}
static void dispatcherTask(void* arg){
    for (;;){

    }
}
static void workerTask(void* arg){
    jobFunc func = (jobFunc)arg;
    for (;;){
        
    }
}

// Public functions
bool EDFSchedulerInit(void){
    if (schedulerTaskHandle != NULL || dispatcherTaskHandle != NULL) return false; 

    if (!PqInit(&releaseQueue, RELEASE_MAX, compareReleaseTime))
        return false;
        
    if (PqInit(&readyQueue, READY_MAX, compareAbsoluteDeadline)){
        PqDestroy(&releaseQueue);
        return false;
    }

    if (xTaskCreate(schedulerTask, "Scheduler", SCHEDULER_MEM_SIZE, NULL, SCHEDULER_PRIORITY, &schedulerTaskHandle) != pdPASS){
        PqDestroy(&releaseQueue);
        PqDestroy(&readyQueue);
        return false;
    }
    if (xTaskCreate(dispatcherTask, "Dispatcher", DISPATCHER_MEM_SIZE, NULL, DISPATCHER_PRIORITY, &dispatcherTaskHandle) != pdPASS){
        PqDestroy(&releaseQueue);
        PqDestroy(&readyQueue);
        vTaskDelete(&schedulerTaskHandle);
        return false;
    }

    return true;
}
void EDFSchedulerDestroy(void){
    PqDestroy(&releaseQueue);
    PqDestroy(&readyQueue);

    vTaskDelete(&schedulerTaskHandle);
    vTaskDelete(&dispatcherTaskHandle);

    schedulerTaskHandle = NULL;
    dispatcherTaskHandle = NULL;
}