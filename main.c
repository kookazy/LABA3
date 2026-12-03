#include <locale.h>
#include <stdio.h>

#include "deque.h"
#include "sort.h"

int main(void) {
    setlocale(LC_ALL, "Russian");
    //проверка пирамидальной(хип) сортировки в циклич массиве
    Deque deque;
    int i;
    int index;
    initializeDeque(&deque);
    pushFront(&deque, -5);
    pushBack(&deque, 0);
    pushBack(&deque, -123);
    pushBack(&deque, -5);
    pushBack(&deque, 1);
    heapSort(&deque);
    for (i = 0; i < deque.size; i++) {
        index = (deque.front + i) % DEQUE_CAPACITY;
        printf("%d ", deque.data[index]);
    }
    return 0;
}
