#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "constants.h"
#include "menu.h"

int RunMenu(Tree* tree)
{
    int choice = CHOICE_EXIT;
    int isRunning = TRUE;
    int status = SUCCESS;

    PrintMenu();

    while (isRunning) {
        status = ReadInt("\nChoice: ", &choice);
        if (status == INPUT_END) {
            return SUCCESS;
        }
        if (status == INPUT_ERROR) {
            continue;
        }

        status = ExecuteChoice(tree, choice, &isRunning);
        if (status == MALLOC_ERROR) {
            return status;
        }
        if (status == INPUT_END) {
            return SUCCESS;
        }
    }

    return SUCCESS;
}

int ExecuteChoice(Tree* tree, int choice, int* isRunning)
{
    switch (choice) {
    case CHOICE_EXIT:
        *isRunning = FALSE;
        return SUCCESS;
    case CHOICE_INSERT:
        return HandleInsert(tree);
    case CHOICE_DELETE:
        return HandleDelete(tree);
    case CHOICE_FIND:
        return HandleFind(tree);
    case CHOICE_INORDER:
    case CHOICE_PREORDER:
    case CHOICE_POSTORDER:
    case CHOICE_LEVELORDER:
        return HandlePrint(tree, choice);
    case CHOICE_MIN_MAX:
        return HandleMinMax(tree);
    case CHOICE_STATS:
        return HandleStats(tree);
    case CHOICE_MENU:
        return PrintMenu();
    default:
        printf("Unknown choice. Enter %d to show the menu.\n", CHOICE_MENU);
        return INPUT_ERROR;
    }
}

int PrintMenu(void)
{
    printf("\n--- Binary search tree ---\n");
    printf("%2d - Insert a value\n", CHOICE_INSERT);
    printf("%2d - Delete a value\n", CHOICE_DELETE);
    printf("%2d - Find a value\n", CHOICE_FIND);
    printf("%2d - Print inorder\n", CHOICE_INORDER);
    printf("%2d - Print preorder\n", CHOICE_PREORDER);
    printf("%2d - Print postorder\n", CHOICE_POSTORDER);
    printf("%2d - Print level order\n", CHOICE_LEVELORDER);
    printf("%2d - Show min and max\n", CHOICE_MIN_MAX);
    printf("%2d - Show height and node count\n", CHOICE_STATS);
    printf("%2d - Show this menu\n", CHOICE_MENU);
    printf("%2d - Exit\n", CHOICE_EXIT);

    return SUCCESS;
}

int ReadInt(char* prompt, int* value)
{
    char line[MAX_LINE] = { 0 };
    char extra = '\0';

    printf("%s", prompt);

    if (!fgets(line, MAX_LINE, stdin)) {
        return INPUT_END;
    }

    if (sscanf(line, "%d %c", value, &extra) != 1) {
        printf("Invalid input, enter a whole number.\n");
        return INPUT_ERROR;
    }

    return SUCCESS;
}

int HandleInsert(Tree* tree)
{
    int value = 0;
    int status = SUCCESS;

    status = ReadInt("Value to insert: ", &value);
    if (status != SUCCESS) {
        return status;
    }

    status = InsertValue(tree, value);
    if (status == DUPLICATE) {
        printf("Value %d is already in the tree.\n", value);
        return SUCCESS;
    }
    if (status != SUCCESS) {
        return status;
    }

    printf("Value %d inserted.\n", value);

    return SUCCESS;
}

int HandleDelete(Tree* tree)
{
    int value = 0;
    int status = SUCCESS;

    if (!tree->root) {
        printf("The tree is empty.\n");
        return SUCCESS;
    }

    status = ReadInt("Value to delete: ", &value);
    if (status != SUCCESS) {
        return status;
    }

    status = DeleteValue(tree, value);
    if (status == NOT_FOUND) {
        printf("Value %d is not in the tree.\n", value);
        return SUCCESS;
    }

    printf("Value %d deleted.\n", value);

    return SUCCESS;
}

int HandleFind(Tree* tree)
{
    int value = 0;
    int isFound = FALSE;
    int level = NO_LEVEL;
    int status = SUCCESS;

    if (!tree->root) {
        printf("The tree is empty.\n");
        return SUCCESS;
    }

    status = ReadInt("Value to find: ", &value);
    if (status != SUCCESS) {
        return status;
    }

    FindValue(tree->root, value, &isFound, &level);
    if (isFound) {
        printf("Value %d found on level %d.\n", value, level);
    }
    else {
        printf("Value %d is not in the tree.\n", value);
    }

    return SUCCESS;
}

int HandlePrint(Tree* tree, int choice)
{
    int status = SUCCESS;

    if (!tree->root) {
        printf("The tree is empty.\n");
        return SUCCESS;
    }

    switch (choice) {
    case CHOICE_INORDER:
        printf("Inorder: ");
        status = PrintInorder(tree->root);
        break;
    case CHOICE_PREORDER:
        printf("Preorder: ");
        status = PrintPreorder(tree->root);
        break;
    case CHOICE_POSTORDER:
        printf("Postorder: ");
        status = PrintPostorder(tree->root);
        break;
    case CHOICE_LEVELORDER:
        return PrintLevelOrder(tree->root);
    default:
        return INPUT_ERROR;
    }
    printf("\n");

    return status;
}

int HandleMinMax(Tree* tree)
{
    int min = 0;
    int max = 0;

    if (FindMin(tree->root, &min) == EMPTY_TREE) {
        printf("The tree is empty.\n");
        return SUCCESS;
    }
    FindMax(tree->root, &max);

    printf("Min: %d, max: %d\n", min, max);

    return SUCCESS;
}

int HandleStats(Tree* tree)
{
    int height = EMPTY_HEIGHT;
    int count = 0;
    int status = SUCCESS;

    status = GetHeight(tree->root, &height);
    if (status != SUCCESS) {
        return status;
    }

    status = CountNodes(tree->root, &count);
    if (status != SUCCESS) {
        return status;
    }

    printf("Height: %d, number of nodes: %d\n", height, count);

    return SUCCESS;
}