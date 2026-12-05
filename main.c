#include <locale.h>
#include <stdio.h>

#include "deque.h"
#include "sort.h"

int main(void) {
    setlocale(LC_ALL, "Russian");

    Deque deque;

    initializeDeque(&deque);

    pushBack(&deque, 30);
    pushBack(&deque, 10);
    pushBack(&deque, 40);
    pushBack(&deque, 20);
    pushBack(&deque, 5);

    printf("До сортировки:\n");
    printDeque(&deque);

    heapSort(&deque);

    printf("После Heap Sort:\n");
    printDeque(&deque);

    clearDeque(&deque);


    return 0;
}
