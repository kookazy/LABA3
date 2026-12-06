#include <locale.h>
#include <stdio.h>
#include <string.h>

#include "deque.h"
#include "sort.h"
#include "io.h"

int main(int argc, char *argv[]) {
    setlocale(LC_ALL, "Russian");

    char *fileName = "results.txt";
    int repeat = 0;

    if (argc == 1) {
        repeat = 1;
    } else if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        fileName = argv[2];
    } else {
        printf("Использование: %s [--file fileName]\n", argv[0]);
        return 1;
    }

    Deque deque;

    initializeDeque(&deque);

    if (!readDequeFromConsole(&deque)) {
        printf("Ошибка ввода последовательности.\n");
        return 1;
    }

    printf("Исходная последовательность:\n");
    printDeque(&deque);

    printf("Имя файла: %s\n", fileName);

    if (!writeDequeToFile(fileName, "Исходная последовательность:", &deque, "w")) {
        printf("Ошибка записи исходной последовательности.\n");
        return 1;
    }

    bubbleSort(&deque);

    printf("Отсортированная последовательность:\n");
    printDeque(&deque);

    if (!writeDequeToFile(fileName,"Отсортированная последовательность:",&deque,"a")) {
        printf("Ошибка записи отсортированной последовательности!\n");
        clearDeque(&deque);
        return 1;
    }

    clearDeque(&deque);

    printf("Результаты сохраненны в файл %s\n", fileName);

    return 0;
}
