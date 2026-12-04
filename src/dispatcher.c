#include "dispatcher.h"
#include "scheduler.h"
#include "config.h"
#include <stdio.h>

/* --- GLOBAL VARIABLES --- */
static Job_t* runningJob = NULL;             // The currently running job

/* --- STATIC FUNCTIONS*/

// RTOS tasks
static void workerTask(void* arg){
    Job_t* job = (Job_t*)arg;
    
    // Wait for signal from dispatcher
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    // Execute job
    job->func();

    // Update job remaining execution time
    job->remainingExecutionTime = 0;

    // Update job state to be completed
    job->state = JOB_COMPLETED;

    // Notify scheduler
    schedulerSendEvent(EVENT_JOB_COMPLETED, job);

    // Delete self
    vTaskDelete(NULL);
}

/* --- PUBLIC FUNCTIONS ---*/
// Constructor and Destructor
bool dispatcherInit(void) {
    runningJob = NULL;
    return true;
}
void dispatcherDestroy(void) {
    runningJob = NULL;
}

// APIs
bool dispatcherDispatch(Job_t* nextJob) {
    // Same job is already running
    if (runningJob == nextJob) return true;

    // Validate next job
    if (nextJob != NULL) {
        if (nextJob->handle == NULL) return false;

        if (nextJob->state != JOB_WAITING &&
            nextJob->state != JOB_READY)
            return false;
    }

    // Suspend currently running worker
    if (runningJob != NULL) {
        if (runningJob->state == JOB_RUNNING) {
            vTaskSuspend(runningJob->handle);
            runningJob->state = JOB_READY;
        }

        runningJob = NULL;
    }

    // No job to dispatch
    if (nextJob == NULL) return true;

    // Dispatch next worker
    if (nextJob->state == JOB_WAITING)
        xTaskNotifyGive(nextJob->handle);
    else
        vTaskResume(nextJob->handle);

    nextJob->state = JOB_RUNNING;
    runningJob = nextJob;

    return true;
}
bool dispatcherCreateWorker(Job_t* job){
    // Name for worker task
    char taskName[configMAX_TASK_NAME_LEN];
    snprintf(taskName, sizeof(taskName), "EDF_Job_%lu", (unsigned long)job->id);

    // Create worker task
    if (xTaskCreate(workerTask, taskName, WORKER_MEM_SIZE, job, WORKER_PRIORITY, &job->handle) != pdPASS) return false;

    return true;
}
void dispatcherDestroyWorker(Job_t* job) {
    if (job == NULL || job->handle == NULL) return;

    // Check if running job is the destroying job
    if (runningJob == job)
        runningJob = NULL;

    // Destroy job
    vTaskDelete(job->handle);
    job->handle = NULL;
}
void dispatcherClearRunningJob(void){
    runningJob = NULL;
}