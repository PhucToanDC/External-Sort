#include "heap.h"

void swapHeapNode(HeapNode* a, HeapNode* b) {
    HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapifyDown(HeapNode* minHeap, int heapSize, int idx) {
    int smallest = idx;
    int left = 2*idx + 1;
    int right = 2*idx + 2;

    if (left < heapSize && minHeap[left].value < minHeap[smallest].value) {
        smallest = left;
    }

    if (right < heapSize && minHeap[right].value < minHeap[smallest].value) {
        smallest = right;
    }

    if (smallest != idx) {
        swapHeapNode(&minHeap[smallest], &minHeap[idx]);
        minHeapifyDown(minHeap, heapSize, smallest);
    }
}
void buildMinHeap(HeapNode* minHeap, int heapSize) {
    int lastParentNode = heapSize/2 - 1;
    for (int i = lastParentNode; i >= 0; i--) {
        minHeapifyDown(minHeap, heapSize, i);
    }
}