#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include "constants.h"
#include "directory.h"
#include "stack.h"
#include "commands.h"

int RunShell(StackPosition pathHead)
{
    char line[MAX_LINE] = { 0 };
    int status = SUCCESS;

    printf("Directory simulator. Type %s for list of commands.\n\n", CMD_HELP);

    while (status != EXIT_PROGRAM) {
        PrintPath(pathHead);
        printf("> ");

        if (!fgets(line, MAX_LINE, stdin)) {
            return SUCCESS;
        }

        status = ExecuteCommand(pathHead, line);
        if (status == ALLOCATION_ERROR) {
            return status;
        }
    }

    return SUCCESS;
}

int ExecuteCommand(StackPosition pathHead, char* line)
{
    char* command = NULL;
    char* argument = NULL;
    DirPosition current = NULL;
    int isValid = FALSE;

    command = strtok(line, DELIMITERS);
    if (!command) {
        return SUCCESS;
    }

    argument = strtok(NULL, DELIMITERS);
    current = pathHead->next->dirLevel;

    if (strcmp(command, CMD_MD) == 0) {
        if (!argument) {
            printf("The syntax of the command is incorrect.\n");
            return INPUT_ERROR;
        }

        IsValidName(argument, &isValid);
        if (!isValid) {
            printf("Invalid directory name.\n");
            return INPUT_ERROR;
        }

        return MakeDir(current, argument);
    }

    if (strcmp(command, CMD_CD) == 0) {
        if (!argument) {
            PrintPath(pathHead);
            printf("\n");
            return SUCCESS;
        }

        if (strcmp(argument, PARENT_DIR) == 0) {
            return GoToParent(pathHead);
        }

        return ChangeDir(pathHead, argument);
    }

    if (strcmp(command, CMD_CD_PARENT) == 0) {
        return GoToParent(pathHead);
    }

    if (strcmp(command, CMD_DIR) == 0) {
        printf(" Directory of ");
        PrintPath(pathHead);
        printf("\n\n");
        return ListDir(current);
    }

    if (strcmp(command, CMD_TREE) == 0) {
        return PrintTree(current, START_DEPTH);
    }

    if (strcmp(command, CMD_RD) == 0) {
        if (!argument) {
            printf("The syntax of the command is incorrect.\n");
            return INPUT_ERROR;
        }

        return RemoveDir(current, argument);
    }

    if (strcmp(command, CMD_HELP) == 0) {
        return PrintHelp();
    }

    if (strcmp(command, CMD_EXIT) == 0) {
        return EXIT_PROGRAM;
    }

    printf("'%s' is not recognized as a command. Type %s for list of commands.\n", command, CMD_HELP);

    return INPUT_ERROR;
}

int ChangeDir(StackPosition pathHead, char* name)
{
    DirPosition target = NULL;

    target = FindDir(pathHead->next->dirLevel, name);
    if (!target) {
        printf("The system cannot find the path specified.\n");
        return NOT_FOUND;
    }

    return Push(pathHead, target);
}

int GoToParent(StackPosition pathHead)
{
    if (!pathHead->next->next) {
        printf("Already in root directory.\n");
        return SUCCESS;
    }

    return Pop(pathHead);
}

int IsValidName(char* name, int* isValid)
{
    *isValid = TRUE;

    if (strlen(name) >= MAX_NAME) {
        *isValid = FALSE;
    }
    else if (strcmp(name, CURRENT_DIR) == 0 || strcmp(name, PARENT_DIR) == 0) {
        *isValid = FALSE;
    }
    else if (strchr(name, PATH_SEPARATOR_CHAR)) {
        *isValid = FALSE;
    }

    return SUCCESS;
}

int PrintHelp(void)
{
    printf("%-12s Creates a directory\n", "md <name>");
    printf("%-12s Changes the current directory\n", "cd <name>");
    printf("%-12s Goes back to the parent directory\n", "cd..");
    printf("%-12s Lists subdirectories of the current directory\n", "dir");
    printf("%-12s Shows the directory structure from the current directory\n", "tree");
    printf("%-12s Removes a directory with all its subdirectories\n", "rd <name>");
    printf("%-12s Shows this list\n", "help");
    printf("%-12s Exits the program\n", "exit");

    return SUCCESS;
}