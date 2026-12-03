#pragma once
#include <stdint.h>
#include "edfTypes.h"

/* --- Constructor and Destructor --- */
bool EDFSchedulerInit(void);
void EDFSchedulerDestroy(void);

/* --- APIS ---*/

// Setters
bool EDFAddTask(uint32_t id, uint32_t period_ms, uint32_t relativeDeadline_ms, uint32_t executionTime_ms, uint32_t intialDelay_ms, jobFunc callback);
bool EDFAddJob(TickType_t absoluteDeadline, TickType_t executionTime);

bool EDFReleaseJob(EDFTask_t* parent, TickType_t absoluteDeadline, TickType_t remainingExecutionTime);
bool EDFSendEvent(EDFEventType event, void* arg);