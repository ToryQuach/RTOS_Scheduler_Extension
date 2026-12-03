#pragma once

#include "types.h"
#include <stdint.h>

/* --- Constructor and Destructor --- */
bool schedulerInit(void);
void schedulerDestroy(void);

/* --- APIS ---*/

bool schedulerAddTask(uint32_t id, uint32_t period_ms,                                 // Add task (Periodic job) 
                    uint32_t relativeDeadline_ms, uint32_t executionTime_ms, 
                    uint32_t intialDelay_ms, jobFunc callback);

bool schedulerAddJob(TickType_t absoluteDeadline, TickType_t executionTime,            // Add job  (Aperiodic job)
                    jobFunc callback);           

bool schedulerAddJobFromTask(Task_t* parent, TickType_t absoluteDeadline,              // Add job from task
                    TickType_t remainingExecutionTime);

bool schedulerSendEvent(EventType event, void* arg);                                   // Send event to scheduler

