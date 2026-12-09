#include "deque.h"

#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

void initializeDeque(Deque *deque) {

    if (deque == NULL) {
        return;
    }

    deque->front = NULL;
    deque->back = NULL;
}

int pushFront(Deque *deque, int value) {
    Node *newNode;

    if (deque == NULL) {
        return 0;
    }

    newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        return 0;
    }

    newNode->value = value;
    newNode->heapLeft = NULL;
    newNode->heapRight = NULL;
    newNode->heapParent = NULL;
    newNode->next = deque->front;
    newNode->prev = NULL;

    if (deque->front == NULL) {
        deque->front = newNode;
        deque->back = newNode;
    } else {
        deque->front->prev = newNode;
        deque->front = newNode;
    }

    return 1;
}

int pushBack(Deque *deque, int value) {
    Node *newNode;

    if (deque == NULL) {
        return 0;
    }

    newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        return 0;
    }

    newNode->value = value;
    newNode->heapLeft = NULL;
    newNode->heapRight = NULL;
    newNode->heapParent = NULL;
    newNode->next = NULL;
    newNode->prev = deque->back;

    if (deque->front == NULL) {
        deque->front = newNode;
        deque->back = newNode;
    } else {
        deque->back->next = newNode;
        deque->back = newNode;
    }

    return 1;
}

int popFront(Deque *deque, int *value) {
    Node *temp;

    if (deque == NULL || value == NULL || deque->front == NULL) {
        return 0;
    }

    temp = deque->front;
    *value = temp->value;
    deque->front = deque->front->next;

    if (deque->front == NULL) {
        deque->back = NULL;
    } else {
        deque->front->prev = NULL;
    }

    free(temp);
    return 1;
}

int popBack(Deque *deque, int *value) {
    Node *temp;

    if (deque == NULL || value == NULL || deque->back == NULL) {
        return 0;
    }

    temp = deque->back;
    *value = temp->value;
    deque->back = deque->back->prev;

    if (deque->back == NULL) {
        deque->front = NULL;
    } else {
        deque->back->next = NULL;
    }

    free(temp);
    return 1;
}

void printDeque(Deque *deque) {
    Node *current;

    if (deque == NULL || deque->front == NULL) {
        printf("Дек пуст.\n");
        return;
    }

    current = deque->front;

    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }

    printf("\n");
}

void clearDeque(Deque *deque) {
    Node *current;
    Node *temp;

    if (deque == NULL) {
        return;
    }

    current = deque->front;

    while (current != NULL) {
        temp = current->next;
        free(current);
        current = temp;
    }

    deque->front = NULL;
    deque->back = NULL;
}
