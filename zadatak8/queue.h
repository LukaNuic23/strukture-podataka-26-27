#ifndef QUEUE_H
#define QUEUE_H

#include "tree.h"

struct _queueNode;
typedef struct _queueNode* QueuePosition;
typedef struct _queueNode {
    Position treeNode;
    int level;
    QueuePosition next;
} QueueNode;

int Enqueue(QueuePosition head, Position treeNode, int level);
int RemoveFront(QueuePosition head);
int FreeQueue(QueuePosition head);

#endif