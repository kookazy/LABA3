#include "sort.h"

void bubbleSort(Deque *deque) {
    int i, j;
    int temp;
    int index1, index2;
    int n = deque->size;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            index1 = (deque->front + j) % DEQUE_CAPACITY;
            index2 = (deque->front + j + 1) % DEQUE_CAPACITY;

            if (deque->data[index1] > deque->data[index2]) {
                temp = deque->data[index1];
                deque->data[index1] = deque->data[index2];
                deque->data[index2] = temp;
            }
        }
    }
}

void heapify(Deque *deque, int heapSize, int rootIndex) {
    int largest, left, right;
    int leftIndex, rightIndex, largestIndex;
    int rootPhysIndex;
    int temp;

    largest = rootIndex;
    left = 2 * rootIndex + 1;
    right = 2 * rootIndex + 2;

    if (left < heapSize) {
        leftIndex = (deque->front + left) % DEQUE_CAPACITY;
        largestIndex = (deque->front + largest) % DEQUE_CAPACITY;

        if (deque->data[leftIndex] > deque->data[largestIndex]) {
            largest = left;
        }
    }

    if (right < heapSize) {
        rightIndex = (deque->front + right) % DEQUE_CAPACITY;
        largestIndex = (deque->front + largest) % DEQUE_CAPACITY;

        if (deque->data[rightIndex] > deque->data[largestIndex]) {
            largest = right;
        }
    }

    if (largest != rootIndex) {
        rootPhysIndex = (deque->front + rootIndex) % DEQUE_CAPACITY;
        largestIndex = (deque->front + largest) % DEQUE_CAPACITY;

        temp = deque->data[rootPhysIndex];
        deque->data[rootPhysIndex] = deque->data[largestIndex];
        deque->data[largestIndex] = temp;
        heapify(deque, heapSize, largest);
    }
}

void heapSort(Deque *deque) {
    int i;
    int heapSize = deque->size;
    int rootPhysIndex, lastPhysIndex, temp;

    for (i = heapSize / 2 - 1; i >= 0; i--) {
        heapify(deque, heapSize, i);
    }

    for (i = heapSize - 1; i > 0; i--) {
        rootPhysIndex = deque->front;
        lastPhysIndex = (deque->front + i) % DEQUE_CAPACITY;

        temp = deque->data[rootPhysIndex];
        deque->data[rootPhysIndex] = deque->data[lastPhysIndex];
        deque->data[lastPhysIndex] = temp;

        heapify(deque, i, 0);
    }
}
