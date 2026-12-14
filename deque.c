#include "deque.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int initializeDeque(Deque **deque) {
    if (deque == NULL || *deque != NULL) {
        return 0;
    }

    *deque = (Deque *)malloc(sizeof(Deque));

    if (*deque == NULL) {
        return 0;
    }

    (*deque)->front = NULL;
    (*deque)->back = NULL;
    (*deque)->count = 0;

    return 1;
}

int isDequeEmpty(Deque *deque) {
    if (deque == NULL) {
        return -1;
    }

    if (deque->count == 0) {
        return 1;
    }

    return 0;
}

int getDequeCount(Deque *deque) {
    if (deque == NULL) {
        return -1;
    }

    return deque->count;
}

int pushFront(Deque *deque, int value) {
    Node *newNode;

    if (deque == NULL || deque->count == INT_MAX) {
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
    deque->count++;

    return 1;
}

int pushBack(Deque *deque, int value) {
    Node *newNode;

    if (deque == NULL || deque->count == INT_MAX) {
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
    deque->count++;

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
    deque->count--;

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
    deque->count--;

    return 1;
}

int clearDeque(Deque *deque) {
    int value;

    if (deque == NULL) {
        return 0;
    }

    while (isDequeEmpty(deque) == 0) {
        if (!popFront(deque, &value)) {
            return 0;
        }
    }

    return 1;
}

int destroyDeque(Deque **deque) {
    if (deque == NULL || *deque == NULL) {
        return 0;
    }

    if (!clearDeque(*deque)) {
        return 0;
    }

    free(*deque);
    *deque = NULL;

    return 1;
}

int copyDeque(Deque *source, Deque *destination) {
    Node *current;

    if (source == NULL || destination == NULL || source == destination ||
        isDequeEmpty(destination) != 1) {
        return 0;
    }

    current = source->front;

    while (current != NULL) {
        if (!pushBack(destination, current->value)) {
            clearDeque(destination);
            return 0;
        }

        current = current->next;
    }

    return 1;
}

int swapDequeContents(Deque *first, Deque *second) {
    Node *temporaryFront;
    Node *temporaryBack;
    int temporaryCount;

    if (first == NULL || second == NULL || first == second) {
        return 0;
    }

    temporaryFront = first->front;
    temporaryBack = first->back;
    temporaryCount = first->count;

    first->front = second->front;
    first->back = second->back;
    first->count = second->count;

    second->front = temporaryFront;
    second->back = temporaryBack;
    second->count = temporaryCount;

    return 1;
}

char *dequeToString(Deque *deque) {
    Node *current;
    char *result;
    char *position;
    long long number;
    int totalLength;
    int numberLength;

    if (deque == NULL) {
        return NULL;
    }

    totalLength = 0;
    current = deque->front;

    while (current != NULL) {
        number = current->value;
        numberLength = 0;

        if (number < 0) {
            numberLength++;
            number = -number;
        }

        if (number == 0) {
            numberLength++;
        }

        while (number > 0) {
            numberLength++;
            number = number / 10;
        }

        if (totalLength > INT_MAX - numberLength - 1) {
            return NULL;
        }

        totalLength += numberLength;

        if (current->next != NULL) {
            if (totalLength == INT_MAX) {
                return NULL;
            }

            totalLength++;
        }

        current = current->next;
    }

    if (totalLength == INT_MAX) {
        return NULL;
    }

    result = (char *)malloc(totalLength + 1);

    if (result == NULL) {
        return NULL;
    }

    position = result;
    current = deque->front;

    while (current != NULL) {
        position += sprintf(position, "%d", current->value);

        if (current->next != NULL) {
            *position = ' ';
            position++;
        }

        current = current->next;
    }

    *position = '\0';

    return result;
}