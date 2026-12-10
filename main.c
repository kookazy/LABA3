#include <locale.h>
#include <stdio.h>
#include <string.h>

#include "deque.h"
#include "sort.h"
#include "io.h"
#include "benchmark.h"

int main(int argc, char *argv[]) {
    setlocale(LC_ALL, "Russian");

    char *fileName = "results.txt";
    int repeat = 0;
    int answer;
    int character;

    if (argc == 1) {
        repeat = 1;
    } else if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        fileName = argv[2];
    } else {
        printf("Использование: %s [--file fileName]\n", argv[0]);
        return 1;
    }

    while (1) {
        Deque bubbleDeque;
        Deque heapDeque;

        Node *current;

        initializeDeque(&bubbleDeque);
        initializeDeque(&heapDeque);

        if (!readDequeFromConsole(&bubbleDeque)) {
            printf("Ошибка ввода последовательности.\n");
            clearDeque(&bubbleDeque);
            clearDeque(&heapDeque);
            return 1;
        }

        current = bubbleDeque.front;

        while (current != NULL) {
            if (!pushBack(&heapDeque, current->value)) {
                printf("Ошибка копирования последовательности.\n");
                clearDeque(&bubbleDeque);
                clearDeque(&heapDeque);
                return 1;
            }

            current = current->next;
        }

        printf("Исходная последовательность:\n");
        printDeque(&bubbleDeque);

        printf("Имя файла: %s\n", fileName);

        if (!writeDequeToFile(fileName, "Исходная последовательность:",
                              &bubbleDeque, "w")) {
            printf("Ошибка записи исходной последовательности.\n");
            clearDeque(&bubbleDeque);
            clearDeque(&heapDeque);
            return 1;
        }

        bubbleSort(&bubbleDeque);

        printf("Результат Bubble Sort:\n");
        printDeque(&bubbleDeque);

        if (!writeDequeToFile(fileName, "Результат Bubble Sort:",
                              &bubbleDeque, "a")) {
            printf("Ошибка записи результата Bubble Sort.\n");
            clearDeque(&bubbleDeque);
            clearDeque(&heapDeque);
            return 1;
        }

        heapSort(&heapDeque);

        printf("Результат Heap Sort:\n");
        printDeque(&heapDeque);

        if (!writeDequeToFile(fileName, "Результат Heap Sort:",
                              &heapDeque, "a")) {
            printf("Ошибка записи результата Heap Sort.\n");
            clearDeque(&bubbleDeque);
            clearDeque(&heapDeque);
            return 1;
        }

        clearDeque(&bubbleDeque);
        clearDeque(&heapDeque);

        printf("Результаты сохранены в файл %s\n", fileName);

        if (repeat == 0) {
            break;
        }

        printf("\nПовторить программу? (1 - да, 0 - нет): ");

        if (scanf("%d", &answer) != 1 || answer != 1) {
            break;
        }

        while ((character = getchar()) != '\n' && character != EOF) {
        }

        printf("\n");
    }

    printf("\nЗапуск тестирования производительности...\n");

    if (!runBenchmark()) {
        printf("Ошибка тестирования производительности.\n");
        return 1;
    }
    
    return 0;
}
