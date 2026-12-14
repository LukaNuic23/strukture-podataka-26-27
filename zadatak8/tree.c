#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "constants.h"
#include "tree.h"
#include "queue.h"
#include "stack.h"

Position CreateNode(int value)
{
    Position newNode = NULL;

    newNode = (Position)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

int InsertValue(Tree* tree, int value)
{
    Position parent = NULL;
    Position current = tree->root;
    Position newNode = NULL;

    while (current) {
        if (value == current->value) {
            return DUPLICATE;
        }
        parent = current;
        if (value < current->value) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    newNode = CreateNode(value);
    if (!newNode) {
        return MALLOC_ERROR;
    }

    if (!parent) {
        tree->root = newNode;
    }
    else if (value < parent->value) {
        parent->left = newNode;
    }
    else {
        parent->right = newNode;
    }

    return SUCCESS;
}

int DeleteValue(Tree* tree, int value)
{
    Position parent = NULL;
    Position current = tree->root;
    Position successorParent = NULL;
    Position successor = NULL;
    Position child = NULL;

    while (current && current->value != value) {
        parent = current;
        if (value < current->value) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    if (!current) {
        return NOT_FOUND;
    }

    if (current->left && current->right) {
        successorParent = current;
        successor = current->right;
        while (successor->left) {
            successorParent = successor;
            successor = successor->left;
        }
        current->value = successor->value;
        parent = successorParent;
        current = successor;
    }

    if (current->left) {
        child = current->left;
    }
    else {
        child = current->right;
    }

    if (!parent) {
        tree->root = child;
    }
    else if (parent->left == current) {
        parent->left = child;
    }
    else {
        parent->right = child;
    }

    free(current);

    return SUCCESS;
}

int FindValue(Position root, int value, int* isFound, int* level)
{
    Position current = root;

    *isFound = FALSE;
    *level = ROOT_LEVEL;

    while (current) {
        if (value == current->value) {
            *isFound = TRUE;
            return SUCCESS;
        }
        if (value < current->value) {
            current = current->left;
        }
        else {
            current = current->right;
        }
        (*level)++;
    }

    *level = NO_LEVEL;

    return SUCCESS;
}

int FindMin(Position root, int* min)
{
    Position current = root;

    if (!current) {
        return EMPTY_TREE;
    }

    while (current->left) {
        current = current->left;
    }
    *min = current->value;

    return SUCCESS;
}

int FindMax(Position root, int* max)
{
    Position current = root;

    if (!current) {
        return EMPTY_TREE;
    }

    while (current->right) {
        current = current->right;
    }
    *max = current->value;

    return SUCCESS;
}

int PrintInorder(Position root)
{
    StackNode head = { NULL, NULL };
    Position current = root;
    int status = SUCCESS;

    while (current || head.next) {
        while (current) {
            status = Push(&head, current);
            if (status != SUCCESS) {
                FreeStack(&head);
                return status;
            }
            current = current->left;
        }

        current = head.next->treeNode;
        RemoveTop(&head);

        printf("%d ", current->value);
        current = current->right;
    }

    return SUCCESS;
}

int PrintPreorder(Position root)
{
    StackNode head = { NULL, NULL };
    Position current = NULL;
    int status = SUCCESS;

    if (!root) {
        return SUCCESS;
    }

    status = Push(&head, root);
    if (status != SUCCESS) {
        return status;
    }

    while (head.next) {
        current = head.next->treeNode;
        RemoveTop(&head);

        printf("%d ", current->value);

        if (current->right) {
            status = Push(&head, current->right);
        }
        if (status == SUCCESS && current->left) {
            status = Push(&head, current->left);
        }
        if (status != SUCCESS) {
            FreeStack(&head);
            return status;
        }
    }

    return SUCCESS;
}

int PrintPostorder(Position root)
{
    StackNode toVisit = { NULL, NULL };
    StackNode output = { NULL, NULL };
    Position current = NULL;
    int status = SUCCESS;

    if (!root) {
        return SUCCESS;
    }

    status = Push(&toVisit, root);
    if (status != SUCCESS) {
        return status;
    }

    while (toVisit.next) {
        current = toVisit.next->treeNode;
        RemoveTop(&toVisit);

        status = Push(&output, current);
        if (status == SUCCESS && current->left) {
            status = Push(&toVisit, current->left);
        }
        if (status == SUCCESS && current->right) {
            status = Push(&toVisit, current->right);
        }
        if (status != SUCCESS) {
            FreeStack(&toVisit);
            FreeStack(&output);
            return status;
        }
    }

    while (output.next) {
        printf("%d ", output.next->treeNode->value);
        RemoveTop(&output);
    }

    return SUCCESS;
}

int PrintLevelOrder(Position root)
{
    QueueNode head = { NULL, 0, NULL };
    QueuePosition front = NULL;
    Position current = NULL;
    int currentLevel = NO_LEVEL;
    int level = ROOT_LEVEL;
    int status = SUCCESS;

    if (!root) {
        return EMPTY_TREE;
    }

    status = Enqueue(&head, root, ROOT_LEVEL);
    if (status != SUCCESS) {
        return status;
    }

    while (head.next) {
        front = head.next;
        current = front->treeNode;
        level = front->level;

        if (level != currentLevel) {
            if (currentLevel != NO_LEVEL) {
                printf("\n");
            }
            printf("Level %d: ", level);
            currentLevel = level;
        }
        printf("%d ", current->value);

        if (current->left) {
            status = Enqueue(&head, current->left, level + 1);
        }
        if (status == SUCCESS && current->right) {
            status = Enqueue(&head, current->right, level + 1);
        }
        if (status != SUCCESS) {
            FreeQueue(&head);
            return status;
        }

        RemoveFront(&head);
    }
    printf("\n");

    return SUCCESS;
}

int GetHeight(Position root, int* height)
{
    QueueNode head = { NULL, 0, NULL };
    Position current = NULL;
    int level = ROOT_LEVEL;
    int status = SUCCESS;

    *height = EMPTY_HEIGHT;

    if (!root) {
        return SUCCESS;
    }

    status = Enqueue(&head, root, ROOT_LEVEL);
    if (status != SUCCESS) {
        return status;
    }

    while (head.next) {
        current = head.next->treeNode;
        level = head.next->level;
        RemoveFront(&head);

        if (level + 1 > *height) {
            *height = level + 1;
        }

        if (current->left) {
            status = Enqueue(&head, current->left, level + 1);
        }
        if (status == SUCCESS && current->right) {
            status = Enqueue(&head, current->right, level + 1);
        }
        if (status != SUCCESS) {
            FreeQueue(&head);
            return status;
        }
    }

    return SUCCESS;
}

int CountNodes(Position root, int* count)
{
    StackNode head = { NULL, NULL };
    Position current = NULL;
    int status = SUCCESS;

    *count = 0;

    if (!root) {
        return SUCCESS;
    }

    status = Push(&head, root);
    if (status != SUCCESS) {
        return status;
    }

    while (head.next) {
        current = head.next->treeNode;
        RemoveTop(&head);

        (*count)++;

        if (current->left) {
            status = Push(&head, current->left);
        }
        if (status == SUCCESS && current->right) {
            status = Push(&head, current->right);
        }
        if (status != SUCCESS) {
            FreeStack(&head);
            return status;
        }
    }

    return SUCCESS;
}

int FreeTree(Position root)
{
    Position current = root;
    Position leftChild = NULL;
    Position next = NULL;

    while (current) {
        if (current->left) {
            leftChild = current->left;
            current->left = leftChild->right;
            leftChild->right = current;
            current = leftChild;
        }
        else {
            next = current->right;
            free(current);
            current = next;
        }
    }

    return SUCCESS;
}