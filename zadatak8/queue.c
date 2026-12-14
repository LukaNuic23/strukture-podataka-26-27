#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "constants.h"
#include "queue.h"

int Enqueue(QueuePosition head, Position treeNode, int level)
{
    QueuePosition last = head;
    QueuePosition newElement = NULL;

    newElement = (QueuePosition)malloc(sizeof(QueueNode));
    if (!newElement) {
        printf("Memory allocation failed.\n");
        return MALLOC_ERROR;
    }

    newElement->treeNode = treeNode;
    newElement->level = level;
    newElement->next = NULL;

    while (last->next) {
        last = last->next;
    }
    last->next = newElement;

    return SUCCESS;
}

int RemoveFront(QueuePosition head)
{
    QueuePosition toDelete = head->next;

    if (!toDelete) {
        return SUCCESS;
    }

    head->next = toDelete->next;
    free(toDelete);

    return SUCCESS;
}

int FreeQueue(QueuePosition head)
{
    while (head->next) {
        RemoveFront(head);
    }

    return SUCCESS;
}