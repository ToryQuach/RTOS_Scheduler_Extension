#pragma once

#include "types.h"

/* --- Constructor and Destructor ---*/
bool releaseManagerInit(void);
void releaseManagerDestroy(void);

/* --- APIs --- */
bool dispatcherRegisterTask(Task_t* task);        // Add task to the release queue