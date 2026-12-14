#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "constants.h"
#include "stack.h"

int Push(StackPosition head, Position treeNode)
{
    StackPosition newElement = NULL;

    newElement = (StackPosition)malloc(sizeof(StackNode));
    if (!newElement) {
        printf("Memory allocation failed.\n");
        return MALLOC_ERROR;
    }

    newElement->treeNode = treeNode;
    newElement->next = head->next;
    head->next = newElement;

    return SUCCESS;
}

int RemoveTop(StackPosition head)
{
    StackPosition toDelete = head->next;

    if (!toDelete) {
        return SUCCESS;
    }

    head->next = toDelete->next;
    free(toDelete);

    return SUCCESS;
}

int FreeStack(StackPosition head)
{
    while (head->next) {
        RemoveTop(head);
    }

    return SUCCESS;
}