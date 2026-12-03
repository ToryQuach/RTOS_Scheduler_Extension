#pragma once

#include "types.h"

// Constructor and Destructor
bool dispatcherInit(void);
void dispatcherDestroy(void);

// APIs
bool dispatcherRegisterTask(Task_t* task);
bool dispatcherRemoveTask(Task_t* task);

void dispatcherDispatch(Job_t* nextJob);
