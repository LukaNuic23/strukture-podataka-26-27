#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "constants.h"
#include "tree.h"
#include "menu.h"

int main(void)
{
    Tree tree = { NULL };
    int status = SUCCESS;

    status = RunMenu(&tree);

    FreeTree(tree.root);
    tree.root = NULL;

    if (status != SUCCESS) {
        printf("Program ended with error %d.\n", status);
    }

    return status;
}