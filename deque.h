#ifndef LABA3_DEQUE_H
#define LABA3_DEQUE_H

typedef struct Node {
    int value;

    struct Node *next;
    struct Node *prev;

    struct Node *heapLeft;
    struct Node *heapRight;
    struct Node *heapParent;
} Node;

typedef struct {
    Node *front;
    Node *back;
} Deque;

void initializeDeque(Deque *deque);

int pushFront(Deque *deque, int value);
int pushBack(Deque *deque, int value);

int popFront(Deque *deque, int *value);
int popBack(Deque *deque, int *value);

void printDeque(Deque *deque);
void clearDeque(Deque *deque);

#endif
