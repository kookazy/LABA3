#ifndef LABA3_DEQUE_H
#define LABA3_DEQUE_H

typedef struct Node {
    int value;
    struct Node *next;
    struct Node *prev;

    struct Node *heapRight;
    struct Node *heapLeft;
    struct Node *heapParent;
} Node;

typedef struct {
    Node *front;
    Node *back;
    int size;
} Deque;

void initializeDeque(Deque *deque);

int pushFront(Deque *deque, int value);
int pushBack(Deque *deque, int value);

int popFront(Deque *deque, int *value);
int popBack(Deque *deque, int *value);

void printDeque(Deque *deque);

int editDeque(Deque *deque, int position, int newValue);
int insertAtPosition(Deque *deque, int position, int newValue);
int deleteAtPosition(Deque *deque, int position, int *value);

void clearDeque(Deque *deque);

#endif
