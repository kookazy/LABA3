#ifndef LABA3_SORT_H
#define LABA3_SORT_H

#include "deque.h"

int bubbleSort(Deque *deque);
int heapSort(Deque *deque);

void clearDequeElements(Deque *deque);

int getElementCount(Deque *deque, int *elementCount);

int getDequeValue(Deque *deque, int elementCount, int position, int *value);

int setDequeValue(Deque *deque, int elementCount, int position, int newValue);

int heapifyDown(Deque *deque, int elementCount, int heapSize, int rootPosition);

#endif