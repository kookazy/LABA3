#include "benchmark.h"

#include "deque.h"
#include "sort.h"

#include <stdio.h>
#include <time.h>

#define TEST_REPETITIONS 10

int loadDequeFromFile(const char *fileName, Deque *deque) {
    FILE *file;
    int value;
    int result;

    if (fileName == NULL || deque == NULL) {
        return 0;
    }

    initializeDeque(deque);

    file = fopen(fileName, "r");

    if (file == NULL) {
        return 0;
    }

    while ((result = fscanf(file, "%d", &value)) == 1) {
        if (pushBack(deque, value) == 0) {
            fclose(file);
            clearDeque(deque);
            return 0;
        }
    }

    if (result != EOF || ferror(file)) {
        fclose(file);
        clearDeque(deque);
        return 0;
    }

    if (fclose(file) != 0) {
        clearDeque(deque);
        return 0;
    }

    if (deque->front == NULL) {
        return 0;
    }

    return 1;
}

int copyDeque(Deque *source, Deque *destination) {
    Node *current;

    if (source == NULL || destination == NULL) {
        return 0;
    }

    initializeDeque(destination);

    current = source->front;

    while (current != NULL) {
        if (pushBack(destination, current->value) == 0) {
            clearDeque(destination);
            return 0;
        }

        current = current->next;
    }

    return 1;
}

int runBenchmark(void) {
    FILE *resultFile;
    char fileName[64];

    int count;
    int repetition;

    double bubbleTotal;
    double heapTotal;

    clock_t startTime;
    clock_t endTime;

    resultFile = fopen("benchmark.csv", "w");

    if (resultFile == NULL) {
        printf("Не удалось создать benchmark.csv.\n");
        return 0;
    }

    fprintf(resultFile, "Elements;BubbleSort;HeapSort\n");

    printf("\nТестирование по подготовленным файлам:\n");
    printf("Файл       | Элементы | Bubble Sort | Heap Sort\n");

    count = 1000;

    while (count <= 6000) {
        snprintf(fileName, sizeof(fileName),
                 "tests/data_%d.txt", count);

        bubbleTotal = 0.0;
        heapTotal = 0.0;

        repetition = 0;

        while (repetition < TEST_REPETITIONS) {
            Deque bubbleDeque;
            Deque heapDeque;

            initializeDeque(&bubbleDeque);
            initializeDeque(&heapDeque);

            if (loadDequeFromFile(fileName, &bubbleDeque) == 0) {
                printf("Не удалось прочитать файл %s.\n", fileName);

                clearDeque(&bubbleDeque);
                clearDeque(&heapDeque);
                fclose(resultFile);

                return 0;
            }

            if (copyDeque(&bubbleDeque, &heapDeque) == 0) {
                printf("Не удалось скопировать данные.\n");

                clearDeque(&bubbleDeque);
                clearDeque(&heapDeque);
                fclose(resultFile);

                return 0;
            }

            startTime = clock();

            if (startTime == (clock_t) -1) {
                clearDeque(&bubbleDeque);
                clearDeque(&heapDeque);
                fclose(resultFile);

                return 0;
            }

            bubbleSort(&bubbleDeque);

            endTime = clock();

            if (endTime == (clock_t) -1) {
                clearDeque(&bubbleDeque);
                clearDeque(&heapDeque);
                fclose(resultFile);

                return 0;
            }

            bubbleTotal +=
                    (double) (endTime - startTime) / CLOCKS_PER_SEC;

            startTime = clock();

            if (startTime == (clock_t) -1) {
                clearDeque(&bubbleDeque);
                clearDeque(&heapDeque);
                fclose(resultFile);

                return 0;
            }

            heapSort(&heapDeque);

            endTime = clock();

            if (endTime == (clock_t) -1) {
                clearDeque(&bubbleDeque);
                clearDeque(&heapDeque);
                fclose(resultFile);

                return 0;
            }

            heapTotal +=
                    (double) (endTime - startTime) / CLOCKS_PER_SEC;

            clearDeque(&bubbleDeque);
            clearDeque(&heapDeque);

            repetition++;
        }

        bubbleTotal = bubbleTotal / TEST_REPETITIONS;
        heapTotal = heapTotal / TEST_REPETITIONS;

        fprintf(resultFile, "%d;%.6f;%.6f\n",
                count, bubbleTotal, heapTotal);

        printf("%-10s | %8d | %11.6f | %9.6f\n",
               fileName, count, bubbleTotal, heapTotal);

        count += 1000;
    }

    if (fclose(resultFile) != 0) {
        return 0;
    }

    printf("\nРезультаты сохранены в benchmark.csv\n");

    return 1;
}
