#include "priorityQueue.h"
#include "freertos/FreeRTOS.h"

// Static functions
static void heapifyUp(priorityQueue* queue){
    if (PqIsEmpty(queue)) return;

    size_t cur = queue->size - 1;
    while (cur > 0){
        size_t parent = (cur - 1) / 2;

        if (!queue->compare(queue->item[cur], queue->item[parent])) break;

        void* temp = queue->item[cur];
        queue->item[cur] = queue->item[parent];
        queue->item[parent] = temp;

        cur = parent;
    }
}
static void heapifyDown(priorityQueue* queue){
    if (PqIsEmpty(queue)) return;

    size_t cur = 0;

    while (true){
        size_t smallest = cur;
        size_t left  = 2*cur + 1;
        size_t right = 2*cur + 2;

        if (left < queue->size && queue->compare(queue->item[left], queue->item[smallest]))
            smallest = left;
            
        if (right < queue->size && queue->compare(queue->item[right], queue->item[smallest]))
            smallest = right;
        
        if (smallest == cur) break;

        void* temp = queue->item[cur];
        queue->item[cur] = queue->item[smallest];
        queue->item[smallest] = temp;

        cur = smallest;
    }
}

// Public functions
bool PqInit(priorityQueue* queue, size_t capacity, compareFunc compare){
    if (capacity == 0 || capacity == 0 || compare == NULL) return false;

    // Pre init the queue
    queue->item = NULL;
    queue->size = 0;
    queue->capacity = 0;
    queue->compare = NULL;

    // Allocate memory for queue
    queue->item = pvPortMalloc(capacity * sizeof(void*));
    if (queue->item == NULL) return false;

    // Post init the queue
    queue->size = 0;
    queue->capacity = capacity;
    queue->compare = compare;

    return true;
}
void PqDestroy(priorityQueue* queue){
    if (queue == NULL || queue->item == NULL) return;

    vPortFree(queue->item);
    queue->item = NULL;
    queue->size = 0;
    queue->capacity = 0;
    queue->compare = NULL;
}
bool PqAddItem(priorityQueue* queue, void* item){
    if (queue->size >= queue->capacity) return false;

    queue->item[queue->size++] = item;

    heapifyUp(queue);

    return true;
}
void* PqPeek(priorityQueue* queue){
    if (PqIsEmpty(queue)) return NULL;

    return queue->item[0];
}
void* PqPop(priorityQueue* queue){
    if (queue == NULL || PqIsEmpty(queue)) return NULL;

    void* temp = queue->item[0];
    queue->item[0] = queue->item[--queue->size];
    queue->item[queue->size] = NULL;

    heapifyDown(queue);

    return temp;
}
bool PqIsEmpty(priorityQueue* queue){
    if (queue->size <= 0) return true;
    return false;
}
size_t PqGetSize(priorityQueue* queue){
    return queue->size;
}