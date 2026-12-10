#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "constants.h"
#include "directory.h"
#include "stack.h"
#include "commands.h"

int main()
{
    DirPosition root = NULL;
    StackNode pathHead = { NULL, NULL };
    int status = SUCCESS;

    root = CreateDirNode(ROOT_NAME);
    if (!root) {
        return ALLOCATION_ERROR;
    }

    status = Push(&pathHead, root);
    if (status != SUCCESS) {
        FreeTree(root);
        return status;
    }

    status = RunShell(&pathHead);

    FreeStack(&pathHead);
    FreeTree(root);

    return status;
}