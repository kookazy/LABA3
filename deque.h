#ifndef LABA3_DEQUE_H
#define LABA3_DEQUE_H

#define DEQUE_CAPACITY 10000

typedef struct {
    int data[DEQUE_CAPACITY];
    int front;
    int size;
} Deque;

void initializeDeque(Deque *deque);
int pushFront(Deque *deque, int value);
int pushBack(Deque *deque, int value);
int popFront(Deque *deque, int *value);
int popBack(Deque *deque, int *value);

#endif
