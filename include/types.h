#pragma once
#include "freertos/FreeRTOS.h"

/* --- FUNCTIONS --- */
typedef void (*jobFunc)(void);

/* --- ENUMS ---*/

// Events that scheduler handles
typedef enum{
    EVENT_JOB_RELEASED,
    EVENT_JOB_COMPLETED,
    EVENT_JOB_BLOCKED,
    EVENT_JOB_UNBLOCKED,
    EVENT_TASK_REGISTERED,
    EVENT_TASK_REMOVED
} EventType;

// States of a task
typedef enum{
    TASK_ACTIVE,
    TASK_INACTIVE,
    TASK_SUSPENDED
} TaskState;

// States of a job
typedef enum {
    JOB_WAITING,                        // Job created, waiting for its first dispatch
    JOB_READY,                          // Ready to execute, but not currently running
    JOB_RUNNING,                        // Currently executing
    JOB_BLOCKED,                        // Waiting for an external event/resource
    JOB_COMPLETED,                      // Execution finished
    JOB_DEADLINE_MISSED                 // Deadline was missed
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

    TaskState state;                    // Task's current state
}Task_t;

// Job struct
typedef struct{
    uint32_t id;                        // Job's ID

    Task_t* parent;                     // Job's parent task

    // Time related
    TickType_t absoluteDeadline;        // Job's absolute deadline
    TickType_t remainingExecutionTime;  // Job's remaining execution time

    // For worker task
    jobFunc func;                       // The function that will be use by worker task
    TaskHandle_t handle;                // Worker task's handle

    JobState state;                     // Job's current state
}Job_t;

// Event struct
typedef struct{
    EventType event;                    // Event type
    void* arg;                          // Additional information
}Event_t;