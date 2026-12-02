#pragma once

#include "edfTypes.h"

// Constructor and Destructor
bool EDFReleaseManagerInit(void);
void EDFReleaseManagerDestroy(void);

// APIs
bool EDFRegisterTask(EDFTask_t* task);