#ifndef LAB5_TREE_H
#define LAB5_TREE_H

#include <bits/types/FILE.h>

typedef struct Tree Tree;

int addChildToTree(Tree* const tree, Tree* const child);
int addToTree(Tree* const tree, const unsigned char* const key, const int keyLen, const int freq);
Tree* copyTree(const Tree* const tree);
Tree* createTree(void);
void destroyTree(Tree* const tree);
Tree* readTreeFromFile(FILE* const file);
const unsigned char* getTreeKey(const Tree* const tree);
int getTreeKeyFreq(const Tree* const tree);
int getTreeKeyLen(const Tree* const node);
void writeTreeInFile(FILE* const file, const Tree* const node);
const Tree* getRightTree(const Tree* const tree);
const Tree* getLeftTree(const Tree* const tree);

#endif
