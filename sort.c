#include "sort.h"

#include <stddef.h>

void bubbleSort(Deque *deque) {
    Node *left, *right, *current, *before, *after;

    if (deque == NULL || deque->size < 2) {
        return;
    }

    for (int i = 0; i < deque->size - 1; i++) {
        current = deque->front;
        for (int j = 0; j < deque->size - i - 1; j++) {
            left = current;
            right = current->next;

            if (left->value > right->value) {
                before = left->prev;
                after = right->next;

                if (before == NULL) {
                    deque->front = right;
                } else {
                    before->next = right;
                }

                if (after == NULL) {
                    deque->back = left;
                } else {
                    after->prev = left;
                }

                right->prev = before;
                right->next = left;

                left->prev = right;
                left->next = after;
            } else {
                current = right;
            }
        }
    }
}

// void heapify(Deque *deque, int heapSize, int rootIndex) {
//     int largest, left, right;
//     int leftIndex, rightIndex, largestIndex;
//     int rootPhysIndex;
//     int temp;
//
//     largest = rootIndex;
//     left = 2 * rootIndex + 1;
//     right = 2 * rootIndex + 2;
//
//     if (left < heapSize) {
//         leftIndex = (deque->front + left) % DEQUE_CAPACITY;
//         largestIndex = (deque->front + largest) % DEQUE_CAPACITY;
//
//         if (deque->data[leftIndex] > deque->data[largestIndex]) {
//             largest = left;
//         }
//     }
//
//     if (right < heapSize) {
//         rightIndex = (deque->front + right) % DEQUE_CAPACITY;
//         largestIndex = (deque->front + largest) % DEQUE_CAPACITY;
//
//         if (deque->data[rightIndex] > deque->data[largestIndex]) {
//             largest = right;
//         }
//     }
//
//     if (largest != rootIndex) {
//         rootPhysIndex = (deque->front + rootIndex) % DEQUE_CAPACITY;
//         largestIndex = (deque->front + largest) % DEQUE_CAPACITY;
//
//         temp = deque->data[rootPhysIndex];
//         deque->data[rootPhysIndex] = deque->data[largestIndex];
//         deque->data[largestIndex] = temp;
//         heapify(deque, heapSize, largest);
//     }
// }
//
// void heapSort(Deque *deque) {
//     int i;
//     int heapSize = deque->size;
//     int rootPhysIndex, lastPhysIndex, temp;
//
//     for (i = heapSize / 2 - 1; i >= 0; i--) {
//         heapify(deque, heapSize, i);
//     }
//
//     for (i = heapSize - 1; i > 0; i--) {
//         rootPhysIndex = deque->front;
//         lastPhysIndex = (deque->front + i) % DEQUE_CAPACITY;
//
//         temp = deque->data[rootPhysIndex];
//         deque->data[rootPhysIndex] = deque->data[lastPhysIndex];
//         deque->data[lastPhysIndex] = temp;
//
//         heapify(deque, i, 0);
//     }
// }
