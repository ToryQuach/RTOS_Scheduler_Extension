#include "edfScheduler.h"
#include "edfReleaseManger.h"
#include "edfConfig.h"
#include "priorityQueue.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <stdint.h>

/* --- GLOBAL VARIABLES ---*/
static EDFTask_t taskRegistry[TASK_MAX];                     // Store all of the task registered
static size_t taskCount = 0;                                 // Task registered count

static EDFJob_t jobRegistry[JOB_MAX];                        // Store all of the job registered
static size_t jobCount = 0;                                  // Job registered count

static priorityQueue readyQueue;                             // Sort the jobs by earliest deadline
static TaskHandle_t  schedulerTaskHandle    = NULL;          // Scheduler task's handle
static QueueHandle_t schedulerQueueHandle;                   // Store the events that are sent to the scheduler

/* --- STATIC FUNCTIONS --- */

// Comparing function for priority queue
static bool compareReleaseTime(EDFTask_t* task1, EDFTask_t* task2){
    return task1->nextReleaseTime < task2->nextReleaseTime;
}
static bool compareAbsoluteDeadline(EDFJob_t* job1, EDFJob_t* job2){
    return job1->absoluteDeadline < job2->absoluteDeadline;
}

// Helper functions


// Event handler
static void handleJobReleased(EDFEvent_t* event){
    // Add job to release queue
    if (PqAddItem(&readyQueue, (EDFJob_t*)event->arg)) return;
}
static void handleTaskRegistryRegistered(EDFEvent_t* event){
    // Add task to release queue
    if (EDFRegisterTask((EDFTask_t*)event->arg)) return;
}

// RTOS tasks
static void schedulerTask(void* arg){
    EDFEvent_t event;
    for (;;){
        // Wait for events
        if (xQueueReceive(&schedulerQueueHandle, &event, portMAX_DELAY) != pdTRUE) continue;

        // Deal with events
        switch (event.event){
            case EDF_EVENT_JOB_RELEASED:
                handleJobReleased(&event);
                break;

            case EDF_EVENT_JOB_COMPLETED:
                break;

            case EDF_EVENT_JOB_BLOCKED:
                break;

            case EDF_EVENT_JOB_UNBLOCKED:
                break;

            case EDF_EVENT_TASK_REGISTERED:
                handleTaskRegistryRegistered(&event);
                break;

            case EDF_EVENT_TASK_REMOVED:
                break;

            default:
                break;
        }
    }
}

/* --- PUBLIC FUNCTIONS ---*/
bool EDFSchedulerInit(void){
    if (schedulerTaskHandle != NULL) return false; 
    
    if (PqInit(&readyQueue, JOB_MAX, compareAbsoluteDeadline)) return false;

    schedulerQueueHandle = xQueueCreate(SCHEDULER_QUEUE_LENGTH, sizeof(EDFEvent_t));
    if (schedulerQueueHandle == NULL){
        PqDestroy(&readyQueue);
        return false;
    }

    if (xTaskCreate(schedulerTask, "Scheduler", SCHEDULER_MEM_SIZE, NULL, SCHEDULER_PRIORITY, &schedulerTaskHandle) != pdPASS){
        PqDestroy(&readyQueue);
        
        vQueueDelete(schedulerQueueHandle);
        schedulerQueueHandle = NULL;

        return false;
    }

    return true;
}
void EDFSchedulerDestroy(void){
    // Destroy the ready queue
    PqDestroy(&readyQueue);

    // Destroy the event queue
    vQueueDelete(schedulerQueueHandle);
    schedulerQueueHandle = NULL;

    // Delete the task 
    vTaskDelete(&schedulerTaskHandle);
    schedulerTaskHandle = NULL;
}
bool EDFAddTask(uint32_t id, uint32_t period_ms, uint32_t relativeDeadline_ms, uint32_t executionTime_ms, uint32_t intialDelay_ms, jobFunc callback){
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
    EDFTask_t* task = &taskRegistry[taskCount++];
    
    TickType_t now = xTaskGetTickCount();
    *task = (EDFTask_t){
        .id               = id,

        .period           = period,
        .relativeDeadline = relativeDeadline,
        .executionTime    = executionTime,
        
        .nextReleaseTime  = now + pdMS_TO_TICKS(intialDelay_ms),

        .func             = callback,
        .handle           = NULL,

        .state            = TASK_ACTIVE
    };

    // Send task registered event to the scheduler
    EDFEvent_t event = (EDFEvent_t){
        .event = EDF_EVENT_TASK_REGISTERED,
        .arg   = &task
    };
    if (xQueueSend(schedulerQueueHandle, &event, portMAX_DELAY) != pdTRUE){
        configASSERT(0 && "EDF: Failed to send scheduler event");
        return false;
    }

    return true;
}
bool EDFReleaseJob(EDFTask_t* parent, TickType_t absoluteDeadline, TickType_t remainingExecutionTime){
    // Check if exceed task max
    if (taskCount >= TASK_MAX) return false;

    // Register new job
    EDFJob_t* job = &jobRegistry[jobCount++];

    *job = (EDFJob_t){
        .parent = parent,

        .absoluteDeadline = absoluteDeadline,
        .remainingExecutionTime = remainingExecutionTime,
        
        .state = TASK_ACTIVE
    };

    // Send job release event to the scheduler
    EDFEvent_t event = (EDFEvent_t){
        .event = EDF_EVENT_JOB_RELEASED,
        .arg = job
    };
    if (xQueueSend(schedulerQueueHandle, &event, portMAX_DELAY) != pdTRUE){
        configASSERT(0 && "EDF: Failed to send scheduler event");
        return false;
    }

    return true;
}
bool EDFAddJob(TickType_t absoluteDeadline, TickType_t executionTime){
    // Check if exceed task max
    if (taskCount >= TASK_MAX) return false;

    // Register new job
    EDFJob_t* job = &jobRegistry[jobCount++];

    *job = (EDFJob_t){
        .parent = NULL,

        .absoluteDeadline = absoluteDeadline,
        .remainingExecutionTime = executionTime,
        
        .state = TASK_ACTIVE
    };

    // Send job release event to the scheduler
    EDFEvent_t event = (EDFEvent_t){
        .event = EDF_EVENT_JOB_RELEASED,
        .arg = job
    };
    if (xQueueSend(schedulerQueueHandle, &event, portMAX_DELAY) != pdTRUE){
        configASSERT(0 && "EDF: Failed to send scheduler event");
        return false;
    }

    return true;
}