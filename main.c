#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "benchmark.h"
#include "deque.h"
#include "io.h"
#include "sort.h"

int main(int argc, char *argv[]) {
    char *fileName;
    int repeat;
    int answer;
    int character;
    char *originalText;
    char *bubbleText;
    char *heapText;
    Deque *originalDeque;
    Deque *bubbleDeque;
    Deque *heapDeque;

    setlocale(LC_ALL, "Russian");

    fileName = "results.txt";
    repeat = 0;

    if (argc == 1) {
        repeat = 1;
    } else if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        fileName = argv[2];
    } else {
        printf("Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }

    while (1) {
        originalDeque = NULL;
        bubbleDeque = NULL;
        heapDeque = NULL;
        originalText = NULL;
        bubbleText = NULL;
        heapText = NULL;

        if (!initializeDeque(&originalDeque) ||
            !initializeDeque(&bubbleDeque) ||
            !initializeDeque(&heapDeque)) {
            printf("Ошибка создания дека.\n");

            if (originalDeque != NULL) {
                destroyDeque(&originalDeque);
            }

            if (bubbleDeque != NULL) {
                destroyDeque(&bubbleDeque);
            }

            if (heapDeque != NULL) {
                destroyDeque(&heapDeque);
            }

            return 1;
        }

        if (!readDequeFromConsole(originalDeque)) {
            printf("Ошибка ввода последовательности.\n");
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        if (!copyDeque(originalDeque, bubbleDeque) ||
            !copyDeque(originalDeque, heapDeque)) {
            printf("Ошибка копирования последовательности.\n");
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        originalText = dequeToString(originalDeque);

        if (originalText == NULL) {
            printf("Ошибка преобразования исходной последовательности в строку.\n");
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        printf("Исходная последовательность:\n%s\n", originalText);

        if (!writeTextToFile(fileName, "Исходная последовательность:",
                             originalText, "w")) {
            printf("Ошибка записи исходной последовательности.\n");
            free(originalText);
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        if (!bubbleSort(bubbleDeque)) {
            printf("Ошибка Bubble Sort.\n");
            free(originalText);
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        bubbleText = dequeToString(bubbleDeque);

        if (bubbleText == NULL) {
            printf("Ошибка преобразования результата Bubble Sort в строку.\n");
            free(originalText);
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        printf("Результат Bubble Sort:\n%s\n", bubbleText);

        if (!writeTextToFile(fileName, "Результат Bubble Sort:",
                             bubbleText, "a")) {
            printf("Ошибка записи результата Bubble Sort.\n");
            free(originalText);
            free(bubbleText);
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        if (!heapSort(heapDeque)) {
            printf("Ошибка Heap Sort.\n");
            free(originalText);
            free(bubbleText);
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        heapText = dequeToString(heapDeque);

        if (heapText == NULL) {
            printf("Ошибка преобразования результата Heap Sort в строку.\n");
            free(originalText);
            free(bubbleText);
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        printf("Результат Heap Sort:\n%s\n", heapText);

        if (!writeTextToFile(fileName, "Результат Heap Sort:",
                             heapText, "a")) {
            printf("Ошибка записи результата Heap Sort.\n");
            free(originalText);
            free(bubbleText);
            free(heapText);
            destroyDeque(&originalDeque);
            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);
            return 1;
        }

        printf("Результаты сохранены в файл %s\n", fileName);

        free(originalText);
        free(bubbleText);
        free(heapText);

        destroyDeque(&originalDeque);
        destroyDeque(&bubbleDeque);
        destroyDeque(&heapDeque);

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