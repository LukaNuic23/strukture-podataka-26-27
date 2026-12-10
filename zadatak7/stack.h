#ifndef STACK_H
#define STACK_H

#include "directory.h"

struct stackNode;
typedef struct stackNode* StackPosition;

typedef struct stackNode {
    DirPosition dirLevel;
    StackPosition next;
} StackNode;

StackPosition CreateStackNode(DirPosition dir);
int Push(StackPosition head, DirPosition dir);
int Pop(StackPosition head);
int FreeStack(StackPosition head);
int CountStack(StackPosition head, int* count);
int PrintPath(StackPosition head);

#endif