#pragma once

#include "types.h"

/* --- Constructor and Destructor ---*/
bool dispatcherInit(void);
void dispatcherDestroy(void);

/* --- APIs ---*/
void dispatcherDispatch(Job_t* nextJob);                // dispatch job to ready queue
