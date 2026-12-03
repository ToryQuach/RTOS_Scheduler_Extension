#include "dispatcher.h"
#include "config.h"

/* --- GLOBAL VARIABLES --- */
static Job_t* runningJob = NULL;             // The currently running job

/* --- STATIC FUNCTIONS*/

// RTOS tasks
static void workerTask(void* arg){
    Job_t* job = (Job_t*)arg;
    for (;;){
        // Wait for dispatcher notification
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        // Execute job
        job->parent->func();

        // 
    }
}

/* --- PUBLIC FUNCTIONS ---*/
// Constructor and Destructor
bool dispatcherInit(void);
void dispatcherDestroy(void);

// APIs
void dispatcherDispatch(Job_t* nextJob){
    if (runningJob == nextJob) return false;

    
}