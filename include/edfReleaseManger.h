#pragma once

#include "edfTypes.h"

// Constructor and Destructor
bool EDFReleaseManagerInit(void);
void EDFReleaseManagerDestroy(void);

// APIs
bool dispatcherRegisterTask(EDFTask_t* task);