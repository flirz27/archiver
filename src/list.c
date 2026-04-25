#include "huffman.h"

#include <stdlib.h>

struct List{
    Tree* tree;
    struct List* next;
    struct List* prev;
};

Tree* getTreeFromList(List* const list){
    return list->tree;
}

List* findMinFreqInList(List* const list){
    if (list == NULL){
        return NULL;
    }
    const int minFreq = getTreeKeyFreq(getTreeFromList(list));
    List* minFreqNode = (List*)list;
    const List* curNode = list;
    while(curNode != NULL){
        const int currentFreq = getTreeKeyFreq(curNode->tree);
        if(minFreq > currentFreq){
            minFreqNode = (List*)curNode;
        }
        curNode = curNode->next;
    }
    return minFreqNode;
}

List* createList(void){
    List* const list = malloc(sizeof(List));
    if(list == NULL){
        return NULL;
    }
    list->next = NULL;
    list->prev = NULL;
    list->tree = NULL;
    return list;
}

List* addToList(List** const listHead, const unsigned char* const key, const int keyLen, const int freq){
    List* list = *listHead;
    int nullListHead = 0;
    if(list == NULL){
        (*listHead) = createList();
        if((*listHead) == NULL){
            return NULL;
        }
        list = *listHead;
        nullListHead = 1;
    }
    if(list->tree == NULL){
        Tree* const newTree = createTree();
        if(newTree == NULL){
            if(nullListHead){
                destroyList(&list);
            }
            return NULL;
        }
        if(addToTree(newTree, key, keyLen ,freq)){
            if(nullListHead){
                destroyList(&list);
            }
            destroyTree(newTree);
            return NULL;
        }
        list->tree = newTree;
        return list;
    }
    List* curNode = list;
    while(curNode->next != NULL){
        curNode = curNode->next;
    }
    List* newNode = createList();
    if(newNode == NULL){
        if(nullListHead){
            destroyList(&list);
        }
        return NULL;
    }
    Tree* const newTree = createTree();
    if(newTree == NULL){
        destroyList(&newNode);
        if(nullListHead){
            destroyList(&list);
        }
        return NULL;
    }
    if(addToTree(newTree, key, keyLen, freq)){
        destroyList(&newNode);
        if(nullListHead){
            destroyList(&list);
        }
        destroyTree(newTree);
        return NULL;
    }
    newNode->tree = newTree;
    newNode->next = NULL;
    newNode->prev = curNode;
    curNode->next = newNode;
    return newNode;
}

static List* findInList(const List* const list, const unsigned char* const key){
    if(list == NULL){
        return NULL;
    }
    if(list->tree != NULL && getTreeKey(list->tree) == key){
        return (List*)list;
    }
    else{
        return findInList(list->next, key);
    }
}

Tree* popFromList(List** const list, const unsigned char* const key){
    List* const toPop = findInList(*list, key);
    if(toPop == NULL){
        return NULL;
    }
    if(toPop->prev != NULL){
        toPop->prev->next = toPop->next;
    }
    if(toPop->next != NULL){
        toPop->next->prev = toPop->prev;
    }
    Tree* const tree = toPop->tree;
    if(toPop == *list){
        *list = (*list)->next;
    }
    free(toPop);
    return tree;
}

int destroyList(List** const list){
    if (list == NULL || *list == NULL) {
        return 1;
    }
    List* curList = (*list)->next;
    Tree* listTree = popFromList(list, getTreeKey((*list)->tree));
    if(listTree == NULL) {
        return 1;
    }
    destroyTree(listTree);
    if(curList != NULL) {
        return destroyList(&curList);
    }
    return 0;
}

List* getNextList(List* const list){
    return list->next;
}
