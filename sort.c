#include "sort.h"

#include <stddef.h>

Node *takeFrontNode(Deque *deque) {
    Node *node;

    if (deque == NULL || deque->front == NULL) {
        return NULL;
    }

    node = deque->front;
    deque->front = node->next;

    if (deque->front == NULL) {
        deque->back = NULL;
    } else {
        deque->front->prev = NULL;
    }

    node->next = NULL;
    node->prev = NULL;

    return node;
}

void putBackNode(Deque *deque, Node *node) {
    if (deque == NULL || node == NULL) {
        return;
    }

    node->next = NULL;
    node->prev = deque->back;

    if (deque->back == NULL) {
        deque->front = node;
        deque->back = node;
    } else {
        deque->back->next = node;
        deque->back = node;
    }
}

void bubbleSort(Deque *deque) {
    Deque tempDeque;
    Deque *source;
    Deque *destination;
    Deque *tempPointer;

    Node *current;
    Node *next;

    int swapped;

    if (deque == NULL || deque->front == NULL) {
        return;
    }

    initializeDeque(&tempDeque);

    source = deque;
    destination = &tempDeque;

    swapped = 1;

    while (swapped == 1) {
        swapped = 0;

        current = takeFrontNode(source);

        while (source->front != NULL) {
            next = takeFrontNode(source);

            if (current->value > next->value) {
                putBackNode(destination, next);
                swapped = 1;
            } else {
                putBackNode(destination, current);
                current = next;
            }
        }

        putBackNode(destination, current);

        tempPointer = source;
        source = destination;
        destination = tempPointer;
    }

    if (source != deque) {
        *deque = *source;
    }
}

void detachNode(Deque *deque, Node *node) {
    if (deque == NULL || node == NULL) {
        return;
    }

    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        deque->front = node->next;
    }

    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        deque->back = node->prev;
    }

    node->next = NULL;
    node->prev = NULL;
}

void putFrontNode(Deque *deque, Node *node) {
    if (deque == NULL || node == NULL) {
        return;
    }

    node->prev = NULL;
    node->next = deque->front;

    if (deque->front == NULL) {
        deque->front = node;
        deque->back = node;
    } else {
        deque->front->prev = node;
        deque->front = node;
    }
}

void buildHeapTree(Deque *deque) {
    Node *current;
    Node *parent;

    if (deque == NULL || deque->front == NULL) {
        return;
    }

    current = deque->front;

    while (current != NULL) {
        current->heapLeft = NULL;
        current->heapRight = NULL;
        current->heapParent = NULL;

        current = current->next;
    }

    parent = deque->front;
    current = parent->next;

    while (current != NULL) {
        if (parent->heapLeft == NULL) {
            parent->heapLeft = current;
            current->heapParent = parent;
        } else {
            parent->heapRight = current;
            current->heapParent = parent;

            parent = parent->next;
        }

        current = current->next;
    }
}

Node *swapParentChild(Node *heapRoot, Node *parent, Node *child) {
    Node *grandParent;
    Node *parentLeft;
    Node *parentRight;
    Node *childLeft;
    Node *childRight;
    Node *sibling;

    int childIsLeft;

    if (parent == NULL || child == NULL) {
        return heapRoot;
    }

    grandParent = parent->heapParent;

    parentLeft = parent->heapLeft;
    parentRight = parent->heapRight;

    childLeft = child->heapLeft;
    childRight = child->heapRight;

    if (parentLeft == child) {
        childIsLeft = 1;
        sibling = parentRight;
    } else if (parentRight == child) {
        childIsLeft = 0;
        sibling = parentLeft;
    } else {
        return heapRoot;
    }

    if (grandParent == NULL) {
        heapRoot = child;
    } else if (grandParent->heapLeft == parent) {
        grandParent->heapLeft = child;
    } else {
        grandParent->heapRight = child;
    }

    child->heapParent = grandParent;

    if (childIsLeft == 1) {
        child->heapLeft = parent;
        child->heapRight = sibling;
    } else {
        child->heapLeft = sibling;
        child->heapRight = parent;
    }

    if (sibling != NULL) {
        sibling->heapParent = child;
    }

    parent->heapParent = child;
    parent->heapLeft = childLeft;
    parent->heapRight = childRight;

    if (childLeft != NULL) {
        childLeft->heapParent = parent;
    }

    if (childRight != NULL) {
        childRight->heapParent = parent;
    }

    return heapRoot;
}

Node *heapifyDown(Node *heapRoot, Node *current) {
    Node *largest;

    while (current != NULL) {
        largest = current;

        if (current->heapLeft != NULL &&
            current->heapLeft->value > largest->value) {
            largest = current->heapLeft;
            }

        if (current->heapRight != NULL &&
            current->heapRight->value > largest->value) {
            largest = current->heapRight;
            }

        if (largest == current) {
            break;
        }

        heapRoot = swapParentChild(heapRoot, current, largest);
    }

    return heapRoot;
}

int countDequeNodes(Deque *deque) {
    Node *current;
    int count = 0;

    if (deque == NULL) {
        return 0;
    }

    current = deque->front;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}

Node *getHeapNodeByIndex(Node *root, int index) {
    Node *parent;

    if (root == NULL || index < 1) {
        return NULL;
    }

    if (index == 1) {
        return root;
    }

    parent = getHeapNodeByIndex(root, index / 2);

    if (parent == NULL) {
        return NULL;
    }

    if (index % 2 == 0) {
        return parent->heapLeft;
    }

    return parent->heapRight;
}

Node *buildMaxHeap(Deque *deque) {
    Node *heapRoot;
    Node *current;

    int count;
    int index;

    if (deque == NULL || deque->front == NULL) {
        return NULL;
    }

    buildHeapTree(deque);

    heapRoot = deque->front;
    count = countDequeNodes(deque);

    index = count / 2;

    while (index >= 1) {
        current = getHeapNodeByIndex(heapRoot, index);

        if (current != NULL) {
            heapRoot = heapifyDown(heapRoot, current);
        }

        index--;
    }

    return heapRoot;
}

void heapSort(Deque *deque) {
    Deque sortedDeque;

    Node *heapRoot;
    Node *maxNode;
    Node *lastNode;
    Node *lastParent;

    Node *oldLeft;
    Node *oldRight;

    int count;

    if (deque == NULL || deque->front == NULL) {
        return;
    }

    initializeDeque(&sortedDeque);

    count = countDequeNodes(deque);
    heapRoot = buildMaxHeap(deque);

    while (count > 0) {
        maxNode = heapRoot;

        if (count == 1) {
            detachNode(deque, maxNode);

            maxNode->heapLeft = NULL;
            maxNode->heapRight = NULL;
            maxNode->heapParent = NULL;

            putFrontNode(&sortedDeque, maxNode);
            break;
        }

        lastNode = getHeapNodeByIndex(heapRoot, count);
        lastParent = lastNode->heapParent;

        oldLeft = heapRoot->heapLeft;
        oldRight = heapRoot->heapRight;

        if (lastParent->heapLeft == lastNode) {
            lastParent->heapLeft = NULL;
        } else if (lastParent->heapRight == lastNode) {
            lastParent->heapRight = NULL;
        }

        lastNode->heapParent = NULL;
        lastNode->heapLeft = oldLeft;
        lastNode->heapRight = oldRight;

        if (lastNode->heapLeft == lastNode) {
            lastNode->heapLeft = NULL;
        }

        if (lastNode->heapRight == lastNode) {
            lastNode->heapRight = NULL;
        }

        if (lastNode->heapLeft != NULL) {
            lastNode->heapLeft->heapParent = lastNode;
        }

        if (lastNode->heapRight != NULL) {
            lastNode->heapRight->heapParent = lastNode;
        }

        maxNode->heapLeft = NULL;
        maxNode->heapRight = NULL;
        maxNode->heapParent = NULL;

        detachNode(deque, maxNode);

        heapRoot = lastNode;
        heapRoot = heapifyDown(heapRoot, heapRoot);

        putFrontNode(&sortedDeque, maxNode);

        count--;
    }

    *deque = sortedDeque;
}