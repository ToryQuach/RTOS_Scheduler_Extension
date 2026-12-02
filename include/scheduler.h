#pragma once

typedef enum event_type EDFEventType;
typedef enum task_state TaskState;
typedef enum job_state JobState;

typedef struct task EDFTask_t;
typedef struct job  EDFJob_t;

typedef void (*jobFunc)(void*);

bool EDFSchedulerInit(void);
void EDFSchedulerDestroy(void);