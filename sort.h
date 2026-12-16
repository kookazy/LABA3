#ifndef LABA3_SORT_H
#define LABA3_SORT_H

#include "deque.h"

typedef struct HeapNode {
    int value;

    struct HeapNode *left;
    struct HeapNode *right;
    struct HeapNode *parent;

    struct HeapNode *queueNext;
    struct HeapNode *previousInserted;

} HeapNode;


typedef struct Heap {
    HeapNode *root;

    HeapNode *parentsFront;
    HeapNode *parentsBack;

    HeapNode *lastNode;

} Heap;


int bubbleSort(Deque *deque);

int heapSort(Deque *deque);

int insertHeapValue(Heap *heap, int value);

void clearHeapQueue(Heap *heap);

void heapifyDown(HeapNode *node);

void buildMaxHeap(HeapNode *node);

int extractMax(Heap *heap, int *value);

void destroyHeap(HeapNode **root);

#endif