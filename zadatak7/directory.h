#ifndef DIRECTORY_H
#define DIRECTORY_H

struct directory;
typedef struct directory* DirPosition;

typedef struct directory {
    char* name;
    DirPosition next;
    DirPosition subDir;
} Directory;

DirPosition CreateDirNode(char* name);
DirPosition FindDir(DirPosition current, char* name);
int MakeDir(DirPosition current, char* name);
int ListDir(DirPosition current);
int PrintIndent(int depth);
int PrintTree(DirPosition current, int depth);
int RemoveDir(DirPosition current, char* name);
int FreeTree(DirPosition dir);

#endif