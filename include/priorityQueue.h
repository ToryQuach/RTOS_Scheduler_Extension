#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef bool (*compareFunc) (const void*, const void*);

typedef struct
{
    void** item;
    size_t size;
    size_t capacity;
    compareFunc compare;
} priorityQueue;

bool PqInit(priorityQueue* queue, size_t capacity, compareFunc compare);
void PqDestroy(priorityQueue* queue);

bool PqAddItem(priorityQueue* queue, const void* item);
void* PqPeek(priorityQueue* queue);
void* PqPop(priorityQueue* queue);
bool PqIsEmpty(priorityQueue* queue);
size_t PqGetSize(priorityQueue* queue);