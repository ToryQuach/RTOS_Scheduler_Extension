#include "edfDispatcher.h"
#include "edfTypes.h"
#include "edfConfig.h"

/* --- GLOBAL VARIABLES --- */
static TaskHandle_t  dispatcherTaskHandle   = NULL;          // Dispatcher task's handle
static QueueHandle_t dispatcherQueueHandle;                  // Store the events that are sent to the dispatcher
static EDFJob_t      runningJob;                             // The currently running job

/* --- STATIC FUNCTIONS*/

// RTOS tasks
static void dispatcherTask(void* arg){
    for (;;){

    }
}
static void workerTask(void* arg){
    EDFTask_t* task = (EDFTask_t*)arg;
    for (;;){
        // TODO 
    }
}

/* --- PUBLIC FUNCTIONS ---*/
bool EDFDispatcherInit(void){
    if (dispatcherTaskHandle != NULL) return false;

    if (xTaskCreate(dispatcherTask, "Dispatcher", DISPATCHER_MEM_SIZE, NULL, DISPATCHER_PRIORITY, &dispatcherTaskHandle) != pdPASS) return false;

    return true;
}
void EDFDispatcherDestroy(void){
    // Delete the task
    vTaskDelete(&dispatcherTaskHandle);
    dispatcherTaskHandle = NULL;
}