#include "releaseManager.h"
#include "scheduler.h"
#include "config.h"
#include "priorityQueue.h"

/* --- GLOBAL VARIABLES --- */
static priorityQueue releaseQueue;                           // Sort the tasks by earliest release time
static TaskHandle_t  releaseManagerTaskHandle = NULL;        // Scheduler task's handle
static uint32_t      missedReleases           = 0;           // Count the amount of missed releases 

/* --- STATIC FUNCTIONS ---*/
// Helpers
static bool compareReleaseTime(void* task1, void* task2){
    return ((Task_t*)task1)->nextReleaseTime < ((Task_t*)task2)->nextReleaseTime;
}

// RTOS task
static void releaseManagerTask(void* arg){
    for (;;){
        // Peek the next task
        Task_t* task = PqPeek(&releaseQueue);
        
        // If there is no task registered
        if (task == NULL){
            // Wait until a new task is registered
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            continue;
        }

        // Wait until the next release time or if there a wakeup event
        TickType_t now = xTaskGetTickCount();
        if ((int32_t)(task->nextReleaseTime - now) > 0){
            TickType_t delay = task->nextReleaseTime - now;
            ulTaskNotifyTake(pdTRUE, delay);
            
            continue;
        }

        // Release job
        if (!schedulerAddJobFromTask(task, task->nextReleaseTime + task->relativeDeadline, task->executionTime))
            ++missedReleases;

        // Remove task from queue
        PqPop(&releaseQueue);
        
        // Update task's next release time
        task->nextReleaseTime += task->period;
        
        // Add back to queue the next release time
        if (!PqAddItem(&releaseQueue, task))
            configASSERT(0 && "EDF: Failed to reinsert task");
    }
}

/* --- PUBLIC FUNCTIONS ---*/
bool releaseManagerInit(void){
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
void releaseManagerDestroy(void){
    // Destroy the release queue
    PqDestroy(&releaseQueue);

    // Delete the task
    vTaskDelete(releaseManagerTaskHandle);
    releaseManagerTaskHandle = NULL;
}
bool dispatcherRegisterTask(Task_t* task){
    if (task == NULL) return false;

    // Notify release manager task
    xTaskNotifyGive(releaseManagerTaskHandle);

    return PqAddItem(&releaseQueue, task);
}