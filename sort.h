#ifndef LABA3_SORT_H
#define LABA3_SORT_H

#include "deque.h"

Node *takeFrontNode(Deque *deque);
void putBackNode(Deque *deque, Node *node);

void bubbleSort(Deque *deque);

void detachNode(Deque *deque, Node *node);
void putFrontNode(Deque *deque, Node *node);

void buildHeapTree(Deque *deque);

Node *swapParentChild(Node *heapRoot, Node *parent, Node *child);
Node *heapifyDown(Node *heapRoot, Node *current);

int countDequeNodes(Deque *deque);
Node *getHeapNodeByIndex(Node *root, int index);
Node *buildMaxHeap(Deque *deque);

void heapSort(Deque *deque);

#endif