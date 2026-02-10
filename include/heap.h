#ifndef HEAP_H
#define HEAP_H

#include <stdint.h>

typedef struct {
    uint32_t value;
    int fileIndex;
} HeapNode;

void swapHeapNode(HeapNode* a, HeapNode* b);
void minHeapifyDown(HeapNode* minHeap, int heapSize, int idx);
void buildMinHeap(HeapNode* minHeap, int heapSize);

#endif