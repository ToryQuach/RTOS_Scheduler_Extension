#include "scheduler.h"
#include "priorityQueue.h"
#include "freertos/FreeRTOS.h"
#include <stdint.h>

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
enum job_state{
    WAITING,
    READY,
    RUNNING,
    BLOCKED,
    COMPLETED,
    DEADLINE_MISSED
};

// Global Variables
static priorityQueue releaseQueue;
static priorityQueue readyQueue;

// Static functions

// Public functions