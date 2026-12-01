#include "deque.h"

void initializeDeque(Deque *deque) {
    deque->front = 0;
    deque->size = 0;
}

int pushFront(Deque *deque, int value) {
    if (deque->size == DEQUE_CAPACITY) {
        return 0;
    }

    deque->front = (deque->front - 1 + DEQUE_CAPACITY) % DEQUE_CAPACITY;
    deque->data[deque->front] = value;
    deque->size = deque->size + 1;
    return 1;
}

int pushBack(Deque *deque, int value) {
    int index;

    if (deque->size == DEQUE_CAPACITY) {
        return 0;
    }

    index = (deque->front + deque->size) % DEQUE_CAPACITY;
    deque->data[index] = value;
    deque->size = deque->size + 1;
    return 1;
}

int popFront(Deque *deque, int *value) {
    if (deque->size == 0) {
        return 0;
    }

    *value = deque->data[deque->front];
    deque->front = (deque->front + 1) % DEQUE_CAPACITY;
    deque->size = deque->size - 1;
    return 1;
}

int popBack(Deque *deque, int *value) {
    int index;
    if (deque->size == 0) {
        return 0;
    }

    index = (deque->front + deque->size -1) % DEQUE_CAPACITY;
    *value = deque->data[index];
    deque->size = deque->size - 1;
    return 1;
}
