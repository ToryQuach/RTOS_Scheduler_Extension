#include "edfReleaseManger.h"
#include "edfConfig.h"
#include "priorityQueue.h"

/* --- GLOBAL VARIABLES --- */
static priorityQueue releaseQueue;                           // Sort the tasks by earliest release time
static TaskHandle_t  releaseManagerTaskHandle = NULL;        // Scheduler task's handle

/* --- STATIC FUNCTIONS ---*/
static bool compareReleaseTime(EDFTask_t* task1, EDFTask_t* task2){
    return task1->nextReleaseTime < task2->nextReleaseTime;
}

// RTOS task
static void releaseManagerTask(void* arg){

}

/* --- PUBLIC FUNCTIONS ---*/
bool EDFReleaseManagerInit(void){
    if (releaseManagerTaskHandle != NULL) return false;
    
    // Initialize release queue;
    if (!PqInit(&releaseQueue, TASK_MAX, compareReleaseTime)) return false;

    // Create the release manager task
    if (xTaskCreate(releaseManagerTask, "Scheduler", RELEASE_MANAGER_MEM_SIZE, NULL, RELEASE_MANAGER_PRIORITY, &releaseManagerTaskHandle) != pdPASS){
        PqDestroy(&releaseQueue);
        return false;
    }

    return true;
}
void EDFReleaseManagerDestroy(void){
    // Destroy the release queue
    PqDestroy(&releaseQueue);

    // Delete the task
    vTaskDelete(&releaseManagerTask);
    releaseManagerTaskHandle = NULL;
}

bool EDFRegisterTask(EDFTask_t* task){
    if (task == NULL) return false;

    return (PqAddItem(&releaseQueue, task));
}