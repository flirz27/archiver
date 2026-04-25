#ifndef LAB5_LIST_H
#define LAB5_LIST_H

#include "tree.h"

typedef struct List List;

List* addToList(List** const listHead, const unsigned char* const key, const int keyLen, const int freq);
List* createList(void);
int destroyList(List** const list);
List* findMinFreqInList(List* const list);
Tree* getTreeFromList(List* const list);
Tree* popFromList(List** const list, const unsigned char* const key);
List* getNextList(List* const list);

#endif
