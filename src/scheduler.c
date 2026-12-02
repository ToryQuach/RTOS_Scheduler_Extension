#include "scheduler.h"
#include "priorityQueue.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <stdint.h>

/* --- CONSTANT --- */
#define TASK_MAX  10U                   // The maximum amount of tasks
#define JOB_MAX   10U                   // The maximum amount of jobs

#define SCHEDULER_MEM_SIZE  2048UL      // The size of the memory allocated for the scheduler task
#define DISPATCHER_MEM_SIZE 2048UL      // The size of the memory allocated for the dispathcer task

#define SCHEDULER_PRIORITY  5           // Priority of the scheduler task
#define DISPATCHER_PRIORITY 5           // Priority of the dispatcher task

/* --- ENUMS ---*/

// Events that scheduler handles
typedef enum{
    EDF_EVENT_JOB_RELEASED,
    EDF_EVENT_JOB_COMPLETED,
    EDF_EVENT_JOB_BLOCKED,
    EDF_EVENT_JOB_UNBLOCKED,
    EDF_EVENT_TASK_REGISTERED,
    EDF_EVENT_TASK_REMOVED
} EDFEventType;

// States of a task
typedef enum{
    TASK_ACTIVE,
    TASK_INACTIVE,
    TASK_SUSPENDED
} TaskState;

// States of a job
typedef enum{
    JOB_WAITING,
    JOB_READY,
    JOB_RUNNING,
    JOB_BLOCKED,
    JOB_COMPLETED,
    JOB_DEADLINE_MISSED
} JobState;

/* --- STRUCTS --- */

// Task struct
typedef struct{
    uint32_t id;                        // Task's ID
    
    // Relative time
    TickType_t period;                  // Task's period
    TickType_t relativeDeadline;        // Task's relative deadline
    TickType_t executionTime;           // Task's estimated execution time
    
    // Absolute time
    TickType_t nextReleaseTime;         // Next time that a job will be release
    
    // For worker task
    jobFunc func;                       // The function that will be use by worker task
    TaskHandle_t handle;                // Worker task's handle

    TaskState state;                    // Task's current state
}EDFTask_t;

// Job struct
typedef struct{
    EDFTask_t* parent;                  // Job's parent task

    TickType_t absoluteDeadline;        // Job's absolute deadline
    TickType_t remainingExecutionTime;  // Job's remaining execution time

    JobState state;                     // Job's current state
}EDFJob_t;

// Event struct
typedef struct{
    EDFEventType event;                 // Event type
    void* arg;                          // Additional information
}EDFEvent_t;

/* --- GLOBAL VARIABLES ---*/
static EDFTask_t taskRegistry[TASK_MAX];                     // Store all of the task registered
static size_t taskCount = 0;                                 // Task registered count

static EDFJob_t jobRegistry[JOB_MAX];                        // Store all of the job registered
static size_t jobCount = 0;                                  // Job registered count

static priorityQueue releaseQueue;                           // Sort the tasks by earliest release time
static priorityQueue readyQueue;                             // Sort the jobs by earliest deadline

static TaskHandle_t  schedulerTaskHandle    = NULL;          // Scheduler task's handle
static TaskHandle_t  dispatcherTaskHandle   = NULL;          // Dispatcher task's handle

static QueueHandle_t schedulerQueueHandle;                   // Store the events that are sent to the scheduler
static QueueHandle_t dispatcherQueueHandle;                  // Store the events that are sent to the dispatcher

static EDFJob_t      runningJob;                             // The currently running job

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
static void handleTaskRegistryRegistered(EDFEvent_t* event){
    // Add task to release queue
    if (!PqAddItem(&releaseQueue, (EDFTask_t*)event->arg)) return ;
}

// RTOS task
static void schedulerTask(void* arg){
    EDFEvent_t event;
    for (;;){
        // Wait for events
        if (xQueueReceive(&schedulerQueueHandle, &event, portMAX_DELAY) != pdTRUE) continue;

        // Deal with events
        switch (event.event){
            case EDF_EVENT_JOB_RELEASED:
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
static void dispatcherTask(void* arg){
    for (;;){

    }
}
static void workerTask(void* arg){
    EDFTask_t* task = (EDFTask_t*)arg;
    for (;;){
        // TODO 
    }
}

/* --- PUBLIC FUNCTIONS ---*/
bool EDFSchedulerInit(void){
    if (schedulerTaskHandle != NULL || dispatcherTaskHandle != NULL) return false; 

    if (!PqInit(&releaseQueue, TASK_MAX, compareReleaseTime))
        return false;
    
    if (PqInit(&readyQueue, JOB_MAX, compareAbsoluteDeadline)){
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
    
    // Intialize the new task
    EDFTask_t* task = &taskRegistry[taskCount];
    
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
    
    ++taskCount;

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