#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* --- Func --- */
typedef bool (*compareFunc) (void*, void*);                 // Function that use to order the items

/* --- Structs --- */
typedef struct{
    void** item;
    size_t size;
    size_t capacity;
    compareFunc compare;
} priorityQueue;

/* --- Constructor and Destructor ---*/
bool PqInit(priorityQueue* queue, size_t capacity, compareFunc compare);

void PqDestroy(priorityQueue* queue);

/* --- APIs ---*/
bool PqAddItem(priorityQueue* queue, void* item);           // Add item to queue

void* PqPeek(priorityQueue* queue);                         // Peek the top of queue

void* PqPop(priorityQueue* queue);                          // Pop the top of queue

bool PqIsEmpty(priorityQueue* queue);                       // Check if queue is empty

size_t PqGetSize(priorityQueue* queue);                     // Get queue size