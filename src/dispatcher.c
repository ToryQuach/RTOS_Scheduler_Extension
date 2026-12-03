#include "dispatcher.h"
#include "edfTypes.h"
#include "edfConfig.h"

/* --- GLOBAL VARIABLES --- */
static EDFJob_t* runningJob = NULL;             // The currently running job

/* --- STATIC FUNCTIONS*/

// RTOS tasks
static void workerTask(void* arg){
    EDFJob_t* job = (EDFJob_t*)arg;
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
bool dispatcherRegisterTask(EDFTask_t* task){
    if (task == NULL || task->handle != NULL) return false;

    // Create worker task name
    char taskName[configMAX_TASK_NAME_LEN];
    snprintf(taskName, sizeof(taskName), "EDF_%lu", (unsigned long)task->id);

    // Create worker task
    if (xTaskCreate(workerTask, taskName, WORKER_MEM_SIZE, task, WORKER_PRIORITY, &task->handle) != pdPASS){
        task->handle = NULL;
        return false;
    }

    return true;
}
bool dispatcherRemoveTask(EDFTask_t* task){

}
void dispatcherDispatch(EDFJob_t* nextJob){
    if (runningJob == nextJob) return false;

    
}