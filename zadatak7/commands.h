#ifndef COMMANDS_H
#define COMMANDS_H

#include "stack.h"

int RunShell(StackPosition pathHead);
int ExecuteCommand(StackPosition pathHead, char* line);
int ChangeDir(StackPosition pathHead, char* name);
int GoToParent(StackPosition pathHead);
int IsValidName(char* name, int* isValid);
int PrintHelp(void);

#endif