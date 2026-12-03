#pragma once

/* --- CONSTANT --- */
#define TASK_MAX                     10U      // The maximum amount of tasks
#define JOB_MAX                      10U      // The maximum amount of jobs

#define SCHEDULER_MEM_SIZE           2048UL   // The size of the memory allocated for the scheduler task
#define RELEASE_MANAGER_MEM_SIZE     2048UL   // The size of the memory allocated for the scheduler task
#define DISPATCHER_MEM_SIZE          2048UL   // The size of the memory allocated for the dispathcer task
#define WORKER_MEM_SIZE              2048UL   // The size of the momory allocated for the worker task

#define SCHEDULER_PRIORITY           5        // Priority of the scheduler task
#define RELEASE_MANAGER_PRIORITY     5        // Priority of the scheduler task
#define DISPATCHER_PRIORITY          5        // Priority of the dispatcher task
#define WORKER_PRIORITY              5        // Priority of the worker task

#define SCHEDULER_QUEUE_LENGTH       5        // Length of the scheduler's event queue
#define RELEASE_MANAGER_QUEUE_LENGTH 5        // Length of the release manager's event queue
#define DISPATCHER_QUEUE_LENGTH      5        // Length of the dispatcher's event queue