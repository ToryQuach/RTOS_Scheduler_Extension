#pragma once

// Constructor and Destructor
bool dispatcherInit(void);
void dispatcherDestroy(void);

// APIs
bool dispatcherRegisterTask(EDFTask_t* task);
bool dispatcherRemoveTask(EDFTask_t* task);

void dispatcherDispatch(EDFJob_t* nextJob);
