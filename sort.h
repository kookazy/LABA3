#ifndef LABA3_SORT_H
#define LABA3_SORT_H

#include "deque.h"

typedef struct HeapNode {
    int value;
    struct HeapNode *left;
    struct HeapNode *right;
} HeapNode;

int bubbleSort(Deque *deque);
int heapSort(Deque *deque);

HeapNode *getHeapNodeByIndex(HeapNode *root, int index);
int insertHeapValue(HeapNode **root, int *count, int value);
void heapifyDown(HeapNode *current);
int extractMax(HeapNode **root, int *count, int *value);
void destroyHeap(HeapNode **root);

#endif