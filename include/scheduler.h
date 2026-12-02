#pragma once

typedef enum task_state TaskState;
typedef enum job_state JobState;

typedef struct task EDFTask_t;
typedef struct job  EDFJob_t;

bool EDFSchedulerInit(void);
void EDFSchedulerDestroy(void);