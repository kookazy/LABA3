#include <locale.h>
#include <stdio.h>

#include "deque.h"
#include "sort.h"

int main(void) {
    setlocale(LC_ALL, "Russian");
    //проверка бабл сортировки в циклич массиве
    Deque deque;
    int i;
    int index;
    initializeDeque(&deque);
    pushFront(&deque, 2);
    pushBack(&deque, 9);
    pushBack(&deque, 3);
    pushBack(&deque, 7);
    bubbleSort(&deque);
    for (i = 0; i < deque.size; i++) {
        index = (deque.front + i) % DEQUE_CAPACITY;
        printf("%d", deque.data[index]);
    }
    return 0;
}
