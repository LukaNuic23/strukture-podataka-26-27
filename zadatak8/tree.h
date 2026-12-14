#ifndef TREE_H
#define TREE_H

struct _node;
typedef struct _node* Position;
typedef struct _node {
    int value;
    Position left;
    Position right;
} Node;

typedef struct _tree {
    Position root;
} Tree;

Position CreateNode(int value);
int InsertValue(Tree* tree, int value);
int DeleteValue(Tree* tree, int value);
int FindValue(Position root, int value, int* isFound, int* level);
int FindMin(Position root, int* min);
int FindMax(Position root, int* max);
int PrintInorder(Position root);
int PrintPreorder(Position root);
int PrintPostorder(Position root);
int PrintLevelOrder(Position root);
int GetHeight(Position root, int* height);
int CountNodes(Position root, int* count);
int FreeTree(Position root);

#endif