#pragma once
#include "freertos/FreeRTOS.h"

/* --- FUNCTIONS --- */
typedef void (*jobFunc)(void*);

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