#pragma once

#include "types.h"

/* --- Constructor and Destructor ---*/
bool dispatcherInit(void);
void dispatcherDestroy(void);

/* --- APIs ---*/
bool dispatcherDispatch(Job_t* nextJob);                // dispatch job to ready queue

bool dispatcherCreateWorker(Job_t* job);                // create a worker task for the job

void dispatcherDestroyWorker(Job_t* job);               // destroy a worker task for the job

void dispatcherClearRunningJob(void);                   // Set running job to NULL