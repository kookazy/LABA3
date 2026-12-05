#include "sort.h"

#include <stddef.h>

void bubbleSort(Deque *deque) {
    Node *left, *right, *current, *before, *after;

    if (deque == NULL || deque->size < 2) {
        return;
    }

    for (int i = 0; i < deque->size - 1; i++) {
        current = deque->front;
        for (int j = 0; j < deque->size - i - 1; j++) {
            left = current;
            right = current->next;

            if (left->value > right->value) {
                before = left->prev;
                after = right->next;

                if (before == NULL) {
                    deque->front = right;
                } else {
                    before->next = right;
                }

                if (after == NULL) {
                    deque->back = left;
                } else {
                    after->prev = left;
                }

                right->prev = before;
                right->next = left;

                left->prev = right;
                left->next = after;
            } else {
                current = right;
            }
        }
    }
}

void buildHeapTree(Deque *deque) {
    Node *parent;
    Node *child;
    Node *current;

    if (deque == NULL) {
        return;
    }

    current = deque->front;

    while (current != NULL) {
        current->heapLeft = NULL;
        current->heapRight = NULL;
        current->heapParent = NULL;

        current = current->next;
    }

    if (deque->size < 2) {
        return;
    }

    parent = deque->front;
    child = parent->next;

    while (child != NULL) {
        parent->heapLeft = child;
        child->heapParent = parent;
        child = child->next;
        if (child != NULL) {
            parent->heapRight = child;
            child->heapParent = parent;
            child = child->next;
        }
        parent = parent->next;
    }
}

void swapParentChild(Node **heapRoot, Node *parent, Node *child) {
    Node *grandParent, *sibling, *childLeft, *childRight;
    int childIsLeft;

    grandParent = parent->heapParent;

    childIsLeft = (parent->heapLeft == child);

    if (childIsLeft) {
        sibling = parent->heapRight;
    } else {
        sibling = parent->heapLeft;
    }

    childLeft = child->heapLeft;
    childRight = child->heapRight;

    if (grandParent == NULL) {
        *heapRoot = child;
    } else if (grandParent->heapLeft == parent) {
        grandParent->heapLeft = child;
    } else {
        grandParent->heapRight = child;
    }

    child->heapParent = grandParent;

    if (childIsLeft) {
        child->heapLeft = parent;
        child->heapRight = sibling;
    } else {
        child->heapLeft = sibling;
        child->heapRight = parent;
    }

    parent->heapParent = child;

    if (sibling != NULL) {
        sibling->heapParent = child;
    }

    parent->heapLeft = childLeft;
    parent->heapRight = childRight;

    if (childLeft != NULL) {
        childLeft->heapParent = parent;
    }

    if (childRight != NULL) {
        childRight->heapParent = parent;
    }
}

void heapifyDown(Node **heapRoot, Node *current) {
    Node *largest;

    if (heapRoot == NULL || current == NULL) {
        return;
    }
    
    while (current != NULL) {
        largest = current;

        if (current->heapLeft != NULL && current->heapLeft->value > largest->value) {
            largest = current->heapLeft;
        }

        if (current->heapRight != NULL && current->heapRight->value > largest->value) {
            largest = current->heapRight;
        }

        if (largest == current) {
            break;
        }

        swapParentChild(heapRoot, current, largest);
    }
}

void buildMaxHeap(Node **rootLink) {
    if (rootLink == NULL || *rootLink == NULL) {
        return;
    }

    buildMaxHeap(&(*rootLink)->heapLeft);
    buildMaxHeap(&(*rootLink)->heapRight);

    heapifyDown(rootLink, *rootLink);
}

Node *getHeapNodeByIndex(Node *root, int index) {
    Node *current;
    unsigned int position;
    unsigned int mask;

    if (root == NULL || index < 0) {
        return NULL;
    }

    current = root;
    position = (unsigned int) index + 1;
    mask = 1;

    while (mask <= position / 2) {
        mask <<= 1;
    }

    mask >>= 1;

    while (mask > 0 && current != NULL) {
        if ((position & mask) == 0) {
            current = current->heapLeft;
        } else {
            current = current->heapRight;
        }

        mask >>= 1;
    }

    return current;
}

void heapSort(Deque *deque) {
    Node *heapRoot;
    Node *sortedFront;
    Node *sortedBack;
    Node *maxNode;
    Node *lastNode;
    Node *lastParent;

    int heapSize;
    int originalSize;

    if (deque == NULL || deque->size < 2) {
        return;
    }

    originalSize = deque->size;

    buildHeapTree(deque);

    heapRoot = deque->front;
    buildMaxHeap(&heapRoot);

    sortedFront = NULL;
    sortedBack = NULL;

    heapSize = deque->size;

    while (heapSize > 0) {
        maxNode = heapRoot;

        if (heapSize > 1) {
            lastNode = getHeapNodeByIndex(heapRoot, heapSize - 1);
            lastParent = lastNode->heapParent;

            if (lastParent->heapLeft == lastNode) {
                lastParent->heapLeft = NULL;
            } else {
                lastParent->heapRight = NULL;
            }

            lastNode->heapParent = NULL;
            lastNode->heapLeft = maxNode->heapLeft;
            lastNode->heapRight = maxNode->heapRight;

            if (lastNode->heapLeft != NULL) {
                lastNode->heapLeft->heapParent = lastNode;
            }

            if (lastNode->heapRight != NULL) {
                lastNode->heapRight->heapParent = lastNode;
            }

            heapRoot = lastNode;
        } else {
            heapRoot = NULL;
        }

        maxNode->heapParent = NULL;
        maxNode->heapLeft = NULL;
        maxNode->heapRight = NULL;

        if (maxNode->prev != NULL) {
            maxNode->prev->next = maxNode->next;
        } else {
            deque->front = maxNode->next;
        }

        if (maxNode->next != NULL) {
            maxNode->next->prev = maxNode->prev;
        } else {
            deque->back = maxNode->prev;
        }

        deque->size--;

        maxNode->prev = NULL;
        maxNode->next = sortedFront;

        if (sortedFront != NULL) {
            sortedFront->prev = maxNode;
        } else {
            sortedBack = maxNode;
        }

        sortedFront = maxNode;

        heapSize--;

        if (heapSize > 0) {
            heapifyDown(&heapRoot, heapRoot);
        }
    }

    deque->front = sortedFront;
    deque->back = sortedBack;
    deque->size = originalSize;
}
