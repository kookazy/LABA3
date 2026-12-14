#ifndef LABA3_DEQUE_H
#define LABA3_DEQUE_H

typedef struct Node {
    int value;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct Deque {
    Node *front;
    Node *back;
    int count;
} Deque;

int initializeDeque(Deque **deque);
int destroyDeque(Deque **deque);
int clearDeque(Deque *deque);

int pushFront(Deque *deque, int value);
int pushBack(Deque *deque, int value);

int popFront(Deque *deque, int *value);
int popBack(Deque *deque, int *value);

int isDequeEmpty(Deque *deque);
int getDequeCount(Deque *deque);
int copyDeque(Deque *source, Deque *destination);
int swapDequeContents(Deque *first, Deque *second);

char *dequeToString(Deque *deque);

#endif