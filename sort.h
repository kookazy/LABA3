#ifndef LABA3_SORT_H
#define LABA3_SORT_H

#include "deque.h"

void bubbleSort(Deque *deque);

void buildHeapTree(Deque *deque);
void swapParentChild(Node **heapRoot, Node *parent, Node *child);
void heapifyDown(Node **heapRoot, Node *current);
void buildMaxHeap(Node **rootLink);
Node *getHeapNodeByIndex(Node *root, int index);
void heapSort(Deque *deque);

#endif
