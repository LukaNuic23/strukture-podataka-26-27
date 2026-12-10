#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "constants.h"
#include "directory.h"

DirPosition CreateDirNode(char* name)
{
    DirPosition newDir = NULL;

    newDir = (DirPosition)malloc(sizeof(Directory));
    if (!newDir) {
        printf("Memory allocation error!\n");
        return NULL;
    }

    newDir->name = (char*)malloc(strlen(name) + NULL_TERMINATOR);
    if (!newDir->name) {
        printf("Memory allocation error!\n");
        free(newDir);
        return NULL;
    }

    strcpy(newDir->name, name);
    newDir->next = NULL;
    newDir->subDir = NULL;

    return newDir;
}

DirPosition FindDir(DirPosition current, char* name)
{
    DirPosition temp = NULL;

    temp = current->subDir;
    while (temp && strcmp(temp->name, name) != 0) {
        temp = temp->next;
    }

    return temp;
}

int MakeDir(DirPosition current, char* name)
{
    DirPosition newDir = NULL;
    DirPosition prev = NULL;
    DirPosition temp = NULL;

    if (FindDir(current, name)) {
        printf("A subdirectory %s already exists.\n", name);
        return ALREADY_EXISTS;
    }

    newDir = CreateDirNode(name);
    if (!newDir) {
        return ALLOCATION_ERROR;
    }

    temp = current->subDir;
    while (temp && strcmp(temp->name, name) < 0) {
        prev = temp;
        temp = temp->next;
    }

    newDir->next = temp;
    if (!prev) {
        current->subDir = newDir;
    }
    else {
        prev->next = newDir;
    }

    return SUCCESS;
}

int ListDir(DirPosition current)
{
    DirPosition temp = NULL;
    int count = 0;

    temp = current->subDir;
    while (temp) {
        printf("    <DIR>    %s\n", temp->name);
        count++;
        temp = temp->next;
    }

    printf("            %d Dir(s)\n", count);

    return SUCCESS;
}

int PrintIndent(int depth)
{
    int i = 0;

    for (i = 0; i < depth * INDENT_SIZE; i++) {
        printf(" ");
    }

    return SUCCESS;
}

int PrintTree(DirPosition current, int depth)
{
    DirPosition currentSD = NULL;

    PrintIndent(depth);
    printf("%s\n", current->name);

    currentSD = current->subDir;
    while (currentSD) {
        PrintTree(currentSD, depth + 1);
        currentSD = currentSD->next;
    }

    return SUCCESS;
}

int RemoveDir(DirPosition current, char* name)
{
    DirPosition prev = NULL;
    DirPosition target = NULL;

    target = current->subDir;
    while (target && strcmp(target->name, name) != 0) {
        prev = target;
        target = target->next;
    }

    if (!target) {
        printf("The system cannot find the path specified.\n");
        return NOT_FOUND;
    }

    if (!prev) {
        current->subDir = target->next;
    }
    else {
        prev->next = target->next;
    }

    return FreeTree(target);
}

int FreeTree(DirPosition dir)
{
    DirPosition currentSD = NULL;
    DirPosition toDelete = NULL;

    if (!dir) {
        return SUCCESS;
    }

    currentSD = dir->subDir;
    while (currentSD) {
        toDelete = currentSD;
        currentSD = currentSD->next;
        FreeTree(toDelete);
    }

    free(dir->name);
    free(dir);

    return SUCCESS;
}