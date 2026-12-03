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
bool dispatcherRegisterTask(Task_t* task){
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
bool dispatcherRemoveTask(Task_t* task){

}
void dispatcherDispatch(Job_t* nextJob){
    if (runningJob == nextJob) return false;

    
}