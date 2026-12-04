#include "scheduler.h"
#include "releaseManager.h"
#include "dispatcher.h"
#include "config.h"
#include "priorityQueue.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>

/* --- GLOBAL VARIABLES ---*/
static const char *TAG = "SCHEDULER";

static Task_t        taskRegistry[TASK_MAX];                 // Store all of the task registered
static size_t        taskCount = 0;                          // Task registered count

static Job_t         jobRegistry[JOB_MAX];                   // Store all of the job registered
static size_t        jobCount = 0;                           // Job registered count
static uint32_t      nextJobId = 0;                          // ID for the next job

static priorityQueue readyQueue;                             // Sort the jobs by earliest deadline
static TaskHandle_t  schedulerTaskHandle    = NULL;          // Scheduler task's handle
static QueueHandle_t schedulerQueueHandle;                   // Store the events that are sent to the scheduler

/* --- STATIC FUNCTIONS --- */

// Comparing function for priority queue
static bool compareAbsoluteDeadline(void* job1, void* job2){
    return ((Job_t*)job1)->absoluteDeadline < ((Job_t*)job2)->absoluteDeadline;
}

// Helper functions
static bool arrayDeleteItem(void* arr, size_t itemSize, size_t index, size_t* arrCount){
    if (arr == NULL || arrCount == NULL || itemSize == 0 || index >= *arrCount) return false;

    // Swap the position of the item being deleted with the last item
    size_t lastIndex = *arrCount - 1;
    if (index != lastIndex){
        unsigned char* bytes = (unsigned char*) arr;
        void* dst = bytes + (index * itemSize);
        void* src = bytes + (lastIndex * itemSize);
        memcpy(dst, src, itemSize);
    }

    --(*arrCount);
    return true;
}
static const char* getEventName(EventType type) {
    switch (type) {
        case EVENT_JOB_RELEASED:    return "JOB_RELEASED";
        case EVENT_JOB_COMPLETED:   return "JOB_COMPLETED";
        case EVENT_JOB_BLOCKED:     return "JOB_BLOCKED";
        case EVENT_JOB_UNBLOCKED:   return "JOB_UNBLOCKED";
        case EVENT_TASK_REGISTERED: return "TASK_REGISTERED";
        case EVENT_TASK_REMOVED:    return "TASK_REMOVED";
        default:                    return "UNKNOWN";
    }
}

// Event handler
static void handleJobReleased(Event_t* event){
    // Add job to release queue
    if (PqAddItem(&readyQueue, (Job_t*)event->arg)) return;
}
static void handleJobCompleted(Event_t* event){
    Job_t* job = (Job_t*)event->arg;
    if (job == NULL) return;

    job->handle = NULL;

    for (size_t i = 0; i < jobCount; ++i){
        if (jobRegistry[i].id != job->id) continue;

        arrayDeleteItem(jobRegistry, sizeof(Job_t), i, &jobCount);
        break;
    }

    dispatcherClearRunningJob();
}
static void handleJobBlocked(Event_t* event){
    // TODO
}
static void handleJobUnblocked(Event_t* event){
    // TODO
}
static void handleTaskRegistryRegistered(Event_t* event){
    // Add task to release queue
    if (dispatcherRegisterTask((Task_t*)event->arg)) return;
}
static void handleTaskRemoved(Event_t* event){
    // TODO
}

// RTOS tasks
static void schedulerTask(void* arg){
    Event_t event;
    for (;;){
        // Wait for events
        if (xQueueReceive(schedulerQueueHandle, &event, portMAX_DELAY) != pdTRUE) continue;

        ESP_LOGI(TAG, "Received evet: %s", getEventName(event.event));

        // Deal with events
        switch (event.event){
            case EVENT_JOB_RELEASED:
                handleJobReleased(&event);
                break;

            case EVENT_JOB_COMPLETED:
                handleJobCompleted(&event);
                break;

            case EVENT_JOB_BLOCKED:
                handleJobBlocked(&event);
                break;

            case EVENT_JOB_UNBLOCKED:
                handleJobUnblocked(&event);
                break;

            case EVENT_TASK_REGISTERED:
                handleTaskRegistryRegistered(&event);
                break;

            case EVENT_TASK_REMOVED:
                handleTaskRemoved(&event);
                break;

            default:
                break;
        }

        // Reevaluate scheduling decision after each event happens
        Job_t* nextJob = PqPeek(&readyQueue);
        dispatcherDispatch(nextJob);
    }
}

/* --- PUBLIC FUNCTIONS ---*/
bool schedulerInit(void)
{
    if (schedulerTaskHandle != NULL) return false;

    // 1. Initialize ready queue
    if (!PqInit(&readyQueue, JOB_MAX, compareAbsoluteDeadline))
        return false;

    // 2. Initialize dispatcher
    if (!dispatcherInit()) {
        PqDestroy(&readyQueue);
        return false;
    }

    // 3. Initialize release manager
    if (!releaseManagerInit()) {
        dispatcherDestroy();
        PqDestroy(&readyQueue);
        return false;
    }

    // 4. Create scheduler event queue
    schedulerQueueHandle = xQueueCreate(
        SCHEDULER_QUEUE_LENGTH,
        sizeof(Event_t)
    );

    if (schedulerQueueHandle == NULL) {
        releaseManagerDestroy();
        dispatcherDestroy();
        PqDestroy(&readyQueue);
        return false;
    }

    // 5. Create scheduler task
    if (xTaskCreate(schedulerTask, "Scheduler", SCHEDULER_MEM_SIZE, NULL, SCHEDULER_PRIORITY, &schedulerTaskHandle) != pdPASS) {

        vQueueDelete(schedulerQueueHandle);
        schedulerQueueHandle = NULL;

        releaseManagerDestroy();
        dispatcherDestroy();
        PqDestroy(&readyQueue);

        return false;
    }

    return true;
}
void schedulerDestroy(void)
{
    // Stop the scheduler task
    if (schedulerTaskHandle != NULL) {
        vTaskDelete(schedulerTaskHandle);
        schedulerTaskHandle = NULL;
    }

    // Destroy the event queue
    if (schedulerQueueHandle != NULL) {
        vQueueDelete(schedulerQueueHandle);
        schedulerQueueHandle = NULL;
    }

    // Destroy the release manager
    releaseManagerDestroy();

    // Destroy all worker tasks
    for (size_t i = 0; i < jobCount; ++i) {
        dispatcherDestroyWorker(&jobRegistry[i]);
    }

    // Destroy the dispatcher
    dispatcherDestroy();

    // Destroy the ready queue
    PqDestroy(&readyQueue);

    // Reset registries
    taskCount = 0;
    jobCount = 0;
    nextJobId = 0;
}
bool schedulerAddTask(uint32_t id, uint32_t period_ms, uint32_t relativeDeadline_ms, uint32_t executionTime_ms, uint32_t intialDelay_ms, jobFunc callback){
    if (period_ms == 0 || relativeDeadline_ms == 0 || executionTime_ms == 0 || callback == NULL) return false;
    if (taskCount >= TASK_MAX) return false;

    // Deal with pdMS_TO_TICKS rounding error
    TickType_t period           = pdMS_TO_TICKS(period_ms);
    TickType_t relativeDeadline = pdMS_TO_TICKS(relativeDeadline_ms);
    TickType_t executionTime    = pdMS_TO_TICKS(executionTime_ms);
    if (period == 0 || relativeDeadline == 0 || executionTime == 0) return false;

    // Check for duplicated IDs
    for (size_t i = 0; i < taskCount; ++i)
        if (taskRegistry[i].id == id)
            return false;
    
    // register new task
    Task_t* task = &taskRegistry[taskCount++];
    
    TickType_t now = xTaskGetTickCount();
    *task = (Task_t){
        .id               = id,

        .period           = period,
        .relativeDeadline = relativeDeadline,
        .executionTime    = executionTime,
        
        .nextReleaseTime  = now + pdMS_TO_TICKS(intialDelay_ms),

        .func             = callback,

        .state            = TASK_INACTIVE
    };

    // Send task registered event to the scheduler
    return schedulerSendEvent(EVENT_TASK_REGISTERED, task);
}
bool schedulerAddJob(TickType_t absoluteDeadline, TickType_t executionTime, jobFunc callback) {
    if (callback == NULL) return false;
    if (jobCount >= JOB_MAX) return false;

    Job_t* job = &jobRegistry[jobCount];

    // Initialize the job
    *job = (Job_t){
        .id = nextJobId++,

        .parent = NULL,

        .absoluteDeadline = absoluteDeadline,
        .remainingExecutionTime = executionTime,

        .func = callback,
        .handle = NULL,

        .state = JOB_WAITING
    };

    // Create worker task
    if (!dispatcherCreateWorker(job))
        return false;

    // Register job
    ++jobCount;

    // Send job release event
    if (!schedulerSendEvent(EVENT_JOB_RELEASED, job)) {
        --jobCount;
        dispatcherDestroyWorker(job);
        return false;
    }

    return true;
}
bool schedulerAddJobFromTask(Task_t* parent, TickType_t absoluteDeadline, TickType_t remainingExecutionTime) {
    if (parent == NULL) return false;
    if (jobCount >= JOB_MAX) return false;

    Job_t* job = &jobRegistry[jobCount];

    // Initialize the job
    *job = (Job_t){
        .id = nextJobId,
        .parent = parent,

        .absoluteDeadline = absoluteDeadline,
        .remainingExecutionTime = remainingExecutionTime,

        .func = parent->func,
        .handle = NULL,

        .state = JOB_WAITING
    };

    // Create worker task
    if (!dispatcherCreateWorker(job))
        return false;

    // Register job
    ++nextJobId;

    // Send job release event
    if (!schedulerSendEvent(EVENT_JOB_RELEASED, job)) {
        dispatcherDestroyWorker(job);
        return false;
    }

    ++jobCount;
    return true;
}
bool schedulerSendEvent(EventType event, void* arg){
    Event_t msg = (Event_t){
        .event = event,
        .arg = arg
    };
    if (xQueueSend(schedulerQueueHandle, &msg, portMAX_DELAY) != pdTRUE){
        configASSERT(0 && "EDF: Failed to send scheduler event");
        return false;
    }

    return true;
}