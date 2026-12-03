#ifndef LABA3_SORT_H
#define LABA3_SORT_H

#include "deque.h"

void bubbleSort(Deque *deque);

void heapSort(Deque *deque);
void heapify(Deque *deque, int heapSize, int rootIndex);

#endif
