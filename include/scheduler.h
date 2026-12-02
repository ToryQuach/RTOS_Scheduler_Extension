#pragma once
#include <stdint.h>

// Function type
typedef void (*jobFunc)(void*);

// Constructor and Destructor
bool EDFSchedulerInit(void);
void EDFSchedulerDestroy(void);

// APIs
bool EDFAddTask(uint32_t id, uint32_t period_ms, uint32_t relativeDeadline_ms, uint32_t executionTime_ms, uint32_t intialDelay_ms, jobFunc callback);
bool EDFAddJob(uint32_t id, uint32_t period_ms, uint32_t relativeDeadline_ms, uint32_t executionTime_ms, uint32_t intialDelay_ms, jobFunc callback);