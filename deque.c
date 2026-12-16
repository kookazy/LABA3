#include "deque.h"

#include <stdlib.h>

int pushFront(Deque *deque, int value) {
    Node *newNode;

    if (deque == NULL) {
        return 0;
    }

    newNode = (Node *)malloc(sizeof(Node));

    if (newNode == NULL) {
        return 0;
    }

    newNode->value = value;
    newNode->prev = NULL;
    newNode->next = deque->front;

    if (deque->front == NULL) {
        deque->back = newNode;
    } else {
        deque->front->prev = newNode;
    }

    deque->front = newNode;

    return 1;
}

int pushBack(Deque *deque, int value) {
    Node *newNode;

    if (deque == NULL) {
        return 0;
    }

    newNode = (Node *)malloc(sizeof(Node));

    if (newNode == NULL) {
        return 0;
    }

    newNode->value = value;
    newNode->next = NULL;
    newNode->prev = deque->back;

    if (deque->back == NULL) {
        deque->front = newNode;
    } else {
        deque->back->next = newNode;
    }

    deque->back = newNode;

    return 1;
}

int popFront(Deque *deque, int *value) {
    Node *oldNode;

    if (deque == NULL || value == NULL || deque->front == NULL) {
        return 0;
    }

    oldNode = deque->front;

    *value = oldNode->value;

    deque->front = oldNode->next;

    if (deque->front == NULL) {
        deque->back = NULL;
    } else {
        deque->front->prev = NULL;
    }

    free(oldNode);

    return 1;
}

int popBack(Deque *deque, int *value) {
    Node *oldNode;

    if (deque == NULL || value == NULL || deque->back == NULL) {
        return 0;
    }

    oldNode = deque->back;

    *value = oldNode->value;

    deque->back = oldNode->prev;

    if (deque->back == NULL) {
        deque->front = NULL;
    } else {
        deque->back->next = NULL;
    }

    free(oldNode);

    return 1;
}