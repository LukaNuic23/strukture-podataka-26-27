#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include "constants.h"
#include "stack.h"

StackPosition CreateStackNode(DirPosition dir)
{
    StackPosition newNode = NULL;

    newNode = (StackPosition)malloc(sizeof(StackNode));
    if (!newNode) {
        printf("Memory allocation error!\n");
        return NULL;
    }

    newNode->dirLevel = dir;
    newNode->next = NULL;

    return newNode;
}

int Push(StackPosition head, DirPosition dir)
{
    StackPosition newNode = NULL;

    newNode = CreateStackNode(dir);
    if (!newNode) {
        return ALLOCATION_ERROR;
    }

    newNode->next = head->next;
    head->next = newNode;

    return SUCCESS;
}

int Pop(StackPosition head)
{
    StackPosition toDelete = NULL;

    if (!head->next) {
        return EMPTY_STACK;
    }

    toDelete = head->next;
    head->next = toDelete->next;
    free(toDelete);

    return SUCCESS;
}

int FreeStack(StackPosition head)
{
    while (head->next) {
        Pop(head);
    }

    return SUCCESS;
}

int CountStack(StackPosition head, int* count)
{
    StackPosition temp = NULL;

    *count = 0;
    temp = head->next;
    while (temp) {
        (*count)++;
        temp = temp->next;
    }

    return SUCCESS;
}

int PrintPath(StackPosition head)
{
    StackPosition temp = NULL;
    int count = 0;
    int level = 0;
    int i = 0;

    CountStack(head, &count);
    if (count == 0) {
        return EMPTY_STACK;
    }

    for (level = count - 1; level >= 0; level--) {
        temp = head->next;
        for (i = 0; i < level; i++) {
            temp = temp->next;
        }

        printf("%s", temp->dirLevel->name);
        if (level > 0) {
            printf("%s", PATH_SEPARATOR);
        }
    }

    return SUCCESS;
}