#ifndef STACK_H
#define STACK_H

#include "tree.h"

struct _stackNode;
typedef struct _stackNode* StackPosition;
typedef struct _stackNode {
    Position treeNode;
    StackPosition next;
} StackNode;

int Push(StackPosition head, Position treeNode);
int RemoveTop(StackPosition head);
int FreeStack(StackPosition head);

#endif