#include "sort.h"

#include <stddef.h>

void clearDequeElements(Deque *deque) {
    int value;

    while (popFront(deque, &value)) {
    }
}

int getElementCount(Deque *deque, int *elementCount) {
    Deque temporaryDeque = {NULL, NULL};

    int value;
    int count;

    if (deque == NULL || elementCount == NULL) {
        return 0;
    }

    count = 0;

    while (popFront(deque, &value)) {
        if (!pushBack(&temporaryDeque, value)) {
            if (!pushFront(deque, value)) {
                clearDequeElements(&temporaryDeque);
                clearDequeElements(deque);
                return 0;
            }

            while (popBack(&temporaryDeque, &value)) {
                if (!pushFront(deque, value)) {
                    clearDequeElements(&temporaryDeque);
                    clearDequeElements(deque);
                    return 0;
                }
            }

            return 0;
        }

        count++;
    }

    while (popFront(&temporaryDeque, &value)) {
        if (!pushBack(deque, value)) {
            clearDequeElements(&temporaryDeque);
            clearDequeElements(deque);
            return 0;
        }
    }

    *elementCount = count;

    return 1;
}

int getDequeValue(Deque *deque, int elementCount, int position, int *value) {
    int temporaryValue;
    int i;

    if (deque == NULL || value == NULL || position < 0 || position >= elementCount) {
        return 0;
    }

    for (i = 0; i < position; i++) {
        if (!popFront(deque, &temporaryValue)) {
            return 0;
        }

        if (!pushBack(deque, temporaryValue)) {
            return 0;
        }
    }

    if (!popFront(deque, value)) {
        return 0;
    }

    if (!pushBack(deque, *value)) {
        return 0;
    }

    for (i = 0; i < elementCount - position - 1; i++) {
        if (!popFront(deque, &temporaryValue)) {
            return 0;
        }

        if (!pushBack(deque, temporaryValue)) {
            return 0;
        }
    }

    return 1;
}

int setDequeValue(Deque *deque, int elementCount, int position, int newValue) {
    int temporaryValue;
    int i;

    if (deque == NULL || position < 0 || position >= elementCount) {
        return 0;
    }

    for (i = 0; i < position; i++) {
        if (!popFront(deque, &temporaryValue)) {
            return 0;
        }

        if (!pushBack(deque, temporaryValue)) {
            return 0;
        }
    }

    if (!popFront(deque, &temporaryValue)) {
        return 0;
    }

    if (!pushFront(deque, newValue)) {
        return 0;
    }

    for (i = 0; i < elementCount - position; i++) {
        if (!popFront(deque, &temporaryValue)) {
            return 0;
        }

        if (!pushBack(deque, temporaryValue)) {
            return 0;
        }
    }

    return 1;
}

int bubbleSort(Deque *deque) {
    int elementCount;
    int pass;
    int position;
    int i;
    int firstValue;
    int secondValue;
    int temporaryValue;
    int swapped;

    if (deque == NULL) return 0;

    if (!getElementCount(deque, &elementCount)) return 0;

    if (elementCount < 2) return 1;

    for (pass = 0; pass < elementCount - 1; pass++) {
        swapped = 0;

        for (position = 0; position < elementCount - pass - 1; position++) {

            for (i = 0; i < position; i++) {
                if (!popFront(deque, &temporaryValue)) return 0;
                if (!pushBack(deque, temporaryValue)) return 0;
            }

            if (!popFront(deque, &firstValue)) return 0;
            if (!popFront(deque, &secondValue)) return 0;

            if (firstValue > secondValue) {
                if (!pushFront(deque, firstValue)) return 0;
                if (!pushFront(deque, secondValue)) return 0;
                swapped = 1;
            } else {
                if (!pushFront(deque, secondValue)) return 0;
                if (!pushFront(deque, firstValue)) return 0;
            }

            for (i = 0; i < position; i++) {
                if (!popBack(deque, &temporaryValue)) return 0;
                if (!pushFront(deque, temporaryValue)) return 0;
            }
        }

        if (swapped == 0) break;
    }

    return 1;
}

int heapifyDown(Deque *deque, int elementCount, int heapSize, int rootPosition) {
    int leftPosition;
    int rightPosition;
    int largestPosition;

    int rootValue;
    int leftValue;
    int rightValue;
    int largestValue;


    while (heapSize >= 2 && rootPosition <= (heapSize - 2) / 2) {
        leftPosition = rootPosition * 2 + 1;
        rightPosition = leftPosition + 1;

        if (!getDequeValue(deque, elementCount, rootPosition, &rootValue)) {
            return 0;
        }

        largestPosition = rootPosition;
        largestValue = rootValue;

        if (leftPosition < heapSize) {
            if (!getDequeValue(deque, elementCount, leftPosition, &leftValue)) {
                return 0;
            }

            if (leftValue > largestValue) {
                largestPosition = leftPosition;
                largestValue = leftValue;
            }
        }

        if (rightPosition < heapSize) {
            if (!getDequeValue(deque, elementCount, rightPosition, &rightValue)) {
                return 0;
            }

            if (rightValue > largestValue) {
                largestPosition = rightPosition;
                largestValue = rightValue;
            }
        }

        if (largestPosition == rootPosition) {
            break;
        }

        if (!setDequeValue(deque, elementCount, rootPosition, largestValue)) {
            return 0;
        }

        if (!setDequeValue(deque, elementCount, largestPosition, rootValue)) {
            return 0;
        }

        rootPosition = largestPosition;
    }

    return 1;
}

int heapSort(Deque *deque) {
    int elementCount;
    int heapSize;
    int rootPosition;

    int maximumValue;
    int lastValue;


    if (deque == NULL) {
        return 0;
    }

    if (!getElementCount(deque, &elementCount)) {
        return 0;
    }

    if (elementCount < 2) {
        return 1;
    }

    rootPosition = elementCount / 2 - 1;

    while (rootPosition >= 0) {
        if (!heapifyDown(deque, elementCount, elementCount, rootPosition)) {
            return 0;
        }

        rootPosition--;
    }

    heapSize = elementCount;

    while (heapSize > 1) {
        if (!getDequeValue(deque, elementCount, 0, &maximumValue)) {
            return 0;
        }

        if (!getDequeValue(deque, elementCount, heapSize - 1, &lastValue)) {
            return 0;
        }

        if (!setDequeValue(deque, elementCount, 0, lastValue)) {
            return 0;
        }

        if (!setDequeValue(deque, elementCount, heapSize - 1, maximumValue)) {
            return 0;
        }

        heapSize--;

        if (!heapifyDown(deque, elementCount, heapSize, 0)) {
            return 0;
        }
    }

    return 1;
}
