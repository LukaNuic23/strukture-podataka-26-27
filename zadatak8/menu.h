#ifndef MENU_H
#define MENU_H

#include "tree.h"

int RunMenu(Tree* tree);
int ExecuteChoice(Tree* tree, int choice, int* isRunning);
int PrintMenu(void);
int ReadInt(char* prompt, int* value);
int HandleInsert(Tree* tree);
int HandleDelete(Tree* tree);
int HandleFind(Tree* tree);
int HandlePrint(Tree* tree, int choice);
int HandleMinMax(Tree* tree);
int HandleStats(Tree* tree);

#endif