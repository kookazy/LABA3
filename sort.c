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
