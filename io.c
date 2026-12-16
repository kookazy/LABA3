#include "io.h"

#include <limits.h>

void clearDequeForIO(Deque *deque) {
    int value;

    if (deque == NULL) {
        return;
    }

    while (popFront(deque, &value)) {
    }
}

int readDequeFromStream(FILE *input, Deque *deque, int stopAtNewline) {
    char character;

    int sign;
    int hasNumber;
    int hasDigit;
    int digit;
    int value;
    int numberCount;

    long long number;
    long long limit;


    if (input == NULL || deque == NULL) {
        return 0;
    }

    sign = 1;
    hasNumber = 0;
    hasDigit = 0;
    digit = 0;
    value = 0;
    numberCount = 0;

    number = 0;
    limit = INT_MAX;

    while (fscanf(input, "%c", &character) == 1) {
        if (stopAtNewline == 1 && character == '\n') {
            break;
        }

        if (character == ' ' || character == '\t' ||
            character == '\r' || character == '\n' ||
            character == '\v' || character == '\f') {
            if (hasNumber == 1) {
                if (hasDigit == 0) {
                    clearDequeForIO(deque);
                    return 0;
                }

                if (sign < 0) {
                    value = (int) (-number);
                } else {
                    value = (int) number;
                }

                if (!pushBack(deque, value)) {
                    clearDequeForIO(deque);
                    return 0;
                }

                numberCount++;

                sign = 1;
                hasNumber = 0;
                hasDigit = 0;
                number = 0;
                limit = INT_MAX;
            }

            continue;
        }

        if ((character == '-' || character == '+') &&
            hasNumber == 0) {
            hasNumber = 1;

            if (character == '-') {
                sign = -1;
                limit = -(long long) INT_MIN;
            } else {
                sign = 1;
                limit = INT_MAX;
            }

            continue;
        }

        if (character >= '0' && character <= '9') {
            if (hasNumber == 0) {
                hasNumber = 1;
                sign = 1;
                limit = INT_MAX;
            }

            digit = character - '0';

            if (number > (limit - digit) / 10) {
                clearDequeForIO(deque);
                return 0;
            }

            number = number * 10 + digit;
            hasDigit = 1;

            continue;
        }

        clearDequeForIO(deque);
        return 0;
    }


    if (hasNumber == 1) {
        if (hasDigit == 0) {
            clearDequeForIO(deque);
            return 0;
        }

        if (sign < 0) {
            value = (int) (-number);
        } else {
            value = (int) number;
        }

        if (!pushBack(deque, value)) {
            clearDequeForIO(deque);
            return 0;
        }

        numberCount++;
    }


    if (numberCount == 0) {
        clearDequeForIO(deque);
        return 0;
    }

    return 1;
}

int readDequeFromConsole(Deque *deque) {
    printf("¬ведите целые числа через пробел и нажмите Enter:\n");

    return readDequeFromStream(stdin, deque, 1);
}

int loadDequeFromFile(char *fileName, Deque *deque) {
    FILE *file;
    int result;


    if (fileName == NULL || deque == NULL) {
        return 0;
    }


    file = fopen(fileName, "r");

    if (file == NULL) {
        return 0;
    }


    result = readDequeFromStream(file, deque, 0);


    if (fclose(file) != 0) {
        result = 0;
    }


    if (result == 0) {
        clearDequeForIO(deque);
    }

    return result;
}

int writeDequeContents(FILE *output, Deque *deque) {
    Deque temporaryDeque = {NULL, NULL};

    int value;
    int firstValue;
    int result;


    if (output == NULL || deque == NULL) {
        return 0;
    }


    firstValue = 1;
    result = 1;

    while (popFront(deque, &value)) {
        if (!pushBack(&temporaryDeque, value)) {
            if (!pushFront(deque, value)) {
                clearDequeForIO(&temporaryDeque);
                clearDequeForIO(deque);
                return 0;
            }

            result = 0;
            break;
        }

        if (firstValue == 0) {
            if (fprintf(output, " ") < 0) {
                result = 0;
                break;
            }
        }

        if (fprintf(output, "%d", value) < 0) {
            result = 0;
            break;
        }

        firstValue = 0;
    }

    while (popBack(&temporaryDeque, &value)) {
        if (!pushFront(deque, value)) {
            clearDequeForIO(&temporaryDeque);
            clearDequeForIO(deque);
            return 0;
        }
    }

    return result;
}

int printDeque(Deque *deque) {
    if (deque == NULL) {
        return 0;
    }

    if (!writeDequeContents(stdout, deque)) {
        return 0;
    }

    if (fprintf(stdout, "\n") < 0) {
        return 0;
    }

    return 1;
}

int writeDequeToFile(char *fileName, char *title, Deque *deque, char *mode) {
    FILE *file;
    int result;

    if (fileName == NULL || title == NULL ||
        deque == NULL || mode == NULL) {
        return 0;
    }

    file = fopen(fileName, mode);

    if (file == NULL) {
        return 0;
    }

    result = 1;

    if (fprintf(file, "%s\n", title) < 0) {
        result = 0;
    }

    if (result == 1) {
        if (!writeDequeContents(file, deque)) {
            result = 0;
        }
    }

    if (result == 1) {
        if (fprintf(file, "\n") < 0) {
            result = 0;
        }
    }

    if (fclose(file) != 0) {
        result = 0;
    }

    return result;
}
