#pragma once

#include "types.h"

/* --- Constructor and Destructor ---*/
bool EDFReleaseManagerInit(void);
void EDFReleaseManagerDestroy(void);

/* --- APIs --- */
bool dispatcherRegisterTask(Task_t* task);        // Add task to the release queue