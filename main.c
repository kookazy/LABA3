#include <locale.h>
#include <stdio.h>
#include "deque.h"
#include "io.h"
#include "sort.h"
#include "benchmark.h"

int main(int argc, char *argv[]) {
    Deque inputDeque = {NULL, NULL};
    Deque temporaryDeque = {NULL, NULL};
    Deque bubbleDeque = {NULL, NULL};
    Deque heapDeque = {NULL, NULL};

    char outputFileName[] = "results.txt";
    char *mode;

    int i;
    int choice = 1;
    int value;
    int character;
    int error;
    int outputStarted = 0;

    setlocale(LC_ALL, "Russian");
    for (i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            continue;
        }
    }

    while (choice != 0) {
        if (choice == 1) {
            error = 0;

            printf("\nВведите исходную последовательность:\n");

            if (!readDequeFromConsole(&inputDeque)) {
                printf("Ошибка чтения последовательности.\n");
                error = 1;
            }

            while (!error && popFront(&inputDeque, &value)) {
                if (!pushBack(&temporaryDeque, value)) {
                    error = 1;
                    break;
                }

                if (!pushBack(&bubbleDeque, value)) {
                    error = 1;
                    break;
                }

                if (!pushBack(&heapDeque, value)) {
                    error = 1;
                    break;
                }
            }

            while (!error && popFront(&temporaryDeque, &value)) {
                if (!pushBack(&inputDeque, value)) {
                    error = 1;
                    break;
                }
            }

            if (!error && !bubbleSort(&bubbleDeque)) {
                error = 1;
            }

            if (!error && !heapSort(&heapDeque)) {
                error = 1;
            }

            if (!error) {
                printf("\nИсходная последовательность:\n");
                printDeque(&inputDeque);

                printf("\nРезультат Bubble Sort:\n");
                printDeque(&bubbleDeque);

                printf("\nРезультат Heap Sort:\n");
                printDeque(&heapDeque);

                mode = outputStarted ? "a" : "w";

                if (!writeDequeToFile(outputFileName,
                                      "Исходная последовательность:",
                                      &inputDeque, mode)) {
                    error = 1;
                } else {
                    outputStarted = 1;
                }

                if (!error &&
                    !writeDequeToFile(outputFileName,
                                      "Результат Bubble Sort:",
                                      &bubbleDeque, "a")) {
                    error = 1;
                }

                if (!error &&
                    !writeDequeToFile(outputFileName,
                                      "Результат Heap Sort:",
                                      &heapDeque, "a")) {
                    error = 1;
                }
            }

            if (error) {
                printf("Ошибка обработки последовательности.\n");
            }

            while (popFront(&inputDeque, &value)) {
            }

            while (popFront(&temporaryDeque, &value)) {
            }

            while (popFront(&bubbleDeque, &value)) {
            }

            while (popFront(&heapDeque, &value)) {
            }
        }

        printf("\n1 - Ввести новую последовательность\n");
        printf("2 - Запустить бенчмарк\n");
        printf("0 - Выход\n");
        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1) {
            break;
        }

        while ((character = getchar()) != '\n' && character != EOF) {
        }

        if (choice == 2) {
            if (!runBenchmark()) {
                printf("Ошибка выполнения бенчмарка.\n");
            }
        } else if (choice != 0 && choice != 1) {
            printf("Неверный пункт меню.\n");
        }
    }

    while (popFront(&inputDeque, &value)) {
    }

    while (popFront(&temporaryDeque, &value)) {
    }

    while (popFront(&bubbleDeque, &value)) {
    }

    while (popFront(&heapDeque, &value)) {
    }

    return 0;
}
