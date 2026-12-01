#include <locale.h>
#include <stdio.h>

#include "deque.h"

int main(void) {
    setlocale (LC_ALL, "Russian");

    Deque deque;
    int removedValue;
    initializeDeque(&deque);

    // Просто тест программы
    pushBack(&deque, 10);
    pushBack(&deque, 20);
    pushBack(&deque, 30);
    pushFront(&deque, 5);
    popBack(&deque, &removedValue);
    printf("Удаленный с конца %d\n", removedValue);
    popFront(&deque, &removedValue);
    printf("Удаленный с начала %d\n", removedValue);

    return 0;
}
