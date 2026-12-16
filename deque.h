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
} Deque;


int pushFront(Deque *deque, int value);
int pushBack(Deque *deque, int value);

int popFront(Deque *deque, int *value);
int popBack(Deque *deque, int *value);

#endif