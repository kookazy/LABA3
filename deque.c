#include "deque.h"

#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

void initializeDeque(Deque *deque) {
    deque->front = NULL;
    deque->back = NULL;
    deque->size = 0;
}

int pushFront(Deque *deque, int value) {
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        return 0;
    }

    newNode->heapLeft = NULL;
    newNode->heapRight = NULL;
    newNode->heapParent = NULL;

    newNode->value = value;
    newNode->next = deque->front;
    newNode->prev = NULL;

    if (deque->size == 0) {
        deque->front = newNode;
        deque->back = newNode;
    } else {
        deque->front->prev = newNode;
        deque->front = newNode;
    }

    deque->size++;
    return 1;
}

int pushBack(Deque *deque, int value) {
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        return 0;
    }

    newNode->heapLeft = NULL;
    newNode->heapRight = NULL;
    newNode->heapParent = NULL;

    newNode->value = value;
    newNode->next = NULL;
    newNode->prev = deque->back;

    if (deque->size == 0) {
        deque->front = newNode;
        deque->back = newNode;
    } else {
        deque->back->next = newNode;
        deque->back = newNode;
    }

    deque->size++;
    return 1;
}

int popFront(Deque *deque, int *value) {
    Node *temp;

    if (deque->size == 0) {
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
    deque->size--;
    return 1;
}

int popBack(Deque *deque, int *value) {
    Node *temp;
    if (deque->size == 0) {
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
    deque->size--;
    return 1;
}

void printDeque(Deque *deque) {
    Node *current = deque->front;

    if (deque->size == 0) {
        printf("Дек пуст.\n");
        return;
    }

    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }

    printf("\n");
}

int editDeque(Deque *deque, int position, int newValue) {
    Node *current = deque->front;

    if (position < 1 || position > deque->size) {
        return 0;
    }

    for (int i = 1; i < position; i++) {
        current = current->next;
    }

    current->value = newValue;

    return 1;
}

int insertAtPosition(Deque *deque, int position, int newValue) {
    Node *newNode, *current;

    if (position < 1 || position > deque->size + 1) {
        return 0;
    }

    if (position == 1) {
        return pushFront(deque, newValue);
    }

    if (position == deque->size + 1) {
        return pushBack(deque, newValue);
    }

    newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        return 0;
    }

    newNode->heapLeft = NULL;
    newNode->heapRight = NULL;
    newNode->heapParent = NULL;

    current = deque->front;

    for (int i = 1; i < position - 1; i++) {
        current = current->next;
    }

    newNode->value = newValue;
    newNode->prev = current;
    newNode->next = current->next;

    current->next->prev = newNode;
    current->next = newNode;

    deque->size++;
    return 1;
}

int deleteAtPosition(Deque *deque, int position, int *value) {
    Node *current, *temp;

    if (position < 1 || position > deque->size) {
        return 0;
    }

    current = deque->front;

    if (position == 1) {
        return popFront(deque, value);
    }

    if (position == deque->size) {
        return popBack(deque, value);
    }

    for (int i = 1; i < position; i++) {
        current = current->next;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;
    *value = current->value;

    temp = current;
    free(temp);
    deque->size--;
    return 1;
}

void clearDeque(Deque *deque) {
    Node *current = deque->front;
    Node *temp;

    while (current != NULL) {
        temp = current->next;
        free(current);
        current = temp;
    }

    deque->front = NULL;
    deque->back = NULL;
    deque->size = 0;
}
