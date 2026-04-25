#include "huffman.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Tree* createHuffmanTree(const int* const table) {
    List *list = createList();
    Buffer *const textBuf = createBuffer(MAX_BUF_SIZE);
    if (textBuf == NULL) {
        destroyList(&list);
        return NULL;
    }
    for (int i = 0; i < MAX_CODE_INX; ++i) {
        if (table[i] != 0) {
            if (addToBuffer(textBuf, (unsigned char) i)) {
                deleteBuffer(textBuf);
                destroyList(&list);
                return NULL;
            }
            if (addToList(&list, getBufferData(textBuf), 1, table[i]) == NULL) {
                deleteBuffer(textBuf);
                destroyList(&list);
                return NULL;
            }
            refreshBuffer(textBuf);
        }
    }
    static const unsigned char endCodeCharacter = ' ';
    if (addToList(&list, &endCodeCharacter, -1, 1) == NULL) {
        deleteBuffer(textBuf);
        destroyList(&list);
        return NULL;
    }
    refreshBuffer(textBuf);
    while (getNextList(list) != NULL) {
        Tree *const firstMin = popFromList(&list, getTreeKey(getTreeFromList(findMinFreqInList(list))));
        if (firstMin == NULL) {
            deleteBuffer(textBuf);
            destroyList(&list);
            return NULL;
        }
        Tree *const secondMin = popFromList(&list, getTreeKey(getTreeFromList(findMinFreqInList(list))));
        if (secondMin == NULL) {
            destroyTree(firstMin);
            deleteBuffer(textBuf);
            destroyList(&list);
            return NULL;
        }
        const unsigned char *const firstKey = getTreeKey(firstMin);
        const unsigned char *const secondKey = getTreeKey(secondMin);
        const int len1 = getTreeKeyLen(firstMin);
        const int len2 = getTreeKeyLen(secondMin);
        for (int i = 0; i < len1; ++i) {
            if (addToBuffer(textBuf, firstKey[i])) {
                destroyTree(firstMin);
                destroyTree(secondMin);
                deleteBuffer(textBuf);
                destroyList(&list);
                return NULL;
            }
        }
        for (int i = 0; i < len2; ++i) {
            if (addToBuffer(textBuf, secondKey[i])) {
                destroyTree(firstMin);
                destroyTree(secondMin);
                deleteBuffer(textBuf);
                destroyList(&list);
                return NULL;
            }
        }
        List *newNode = addToList(&list, getBufferData(textBuf), len1 + len2,
                                  getTreeKeyFreq(firstMin) + getTreeKeyFreq(secondMin));
        if (newNode == NULL) {
            destroyTree(firstMin);
            destroyTree(secondMin);
            deleteBuffer(textBuf);
            destroyList(&list);
            return NULL;
        }
        Tree *const tree = getTreeFromList(newNode);
        if (addChildToTree(tree, firstMin)) {
            destroyTree(firstMin);
            destroyTree(secondMin);
            deleteBuffer(textBuf);
            destroyList(&list);
            return NULL;
        }
        if (addChildToTree(tree, secondMin)) {
            destroyTree(firstMin);
            destroyTree(secondMin);
            deleteBuffer(textBuf);
            destroyList(&list);
            return NULL;
        }

        refreshBuffer(textBuf);
    }
    deleteBuffer(textBuf);
    Tree *const huffmanTree = copyTree(getTreeFromList(list));
    destroyList(&list);
    if(huffmanTree == NULL){
        return NULL;
    }
    return huffmanTree;
}

static int findCodes(const Tree* const tree, unsigned char** const codeTable, Buffer* const order){
    if(getLeftTree(tree) == NULL && getRightTree(tree) == NULL){
        if(getBufferData(order)[0] == '\0'){
            int tableInx = 0;
            if(getTreeKeyLen(tree) == -1){
                tableInx = MAX_CODE_INX;
            } else {
                tableInx = (int)(getTreeKey(tree)[0]);
            }
            codeTable[tableInx][0] = '0';
            codeTable[tableInx][1] = '\0';
            return 0;
        }
        if(getTreeKeyLen(tree) == -1){
            strcpy((char*)codeTable[MAX_CODE_INX], (char*)getBufferData(order));
        } else {
            strcpy((char*)codeTable[(int)(getTreeKey(tree)[0])], (char*)getBufferData(order));
        }
    } else {
        if(addToBuffer(order, '0')){
            return 1;
        }
        if(findCodes(getLeftTree(tree), codeTable, order)){
            return 1;
        }
        if(addToBuffer(order, '1')){
            return 1;
        }
        if(findCodes(getRightTree(tree), codeTable, order)){
            return 1;
        }
    }
    popBuffer(order);
    return 0;
}

void deleteCodeTable(unsigned char** const table){
    for(int i = 0; i <= MAX_CODE_INX; ++i){
        free(table[i]);
    }
    free(table);
}

unsigned char** getHuffmanCodes(Tree* const htree){
    unsigned char** const codeTable = calloc(MAX_CODE_INX + 1, sizeof(unsigned char*));
    if(codeTable == NULL){
        return NULL;
    }
    for(int i = 0; i < MAX_CODE_INX + 1; ++i){
        codeTable[i] = calloc(MAX_BUF_SIZE / 10, sizeof(unsigned char));
        if(codeTable[i] == NULL){
            deleteCodeTable(codeTable);
            return NULL;
        }
    }
    Buffer* const order = createBuffer(MAX_BUF_SIZE);
    if(order == NULL){
        deleteCodeTable(codeTable);
        return NULL;
    }
    if(findCodes(htree, codeTable, order)){
        deleteCodeTable(codeTable);
        deleteBuffer(order);
        return NULL;
    }
    deleteBuffer(order);
    return codeTable;
}

static void writeBit(unsigned char* const byte, const int value, const int pos){
    if(value){
        *byte |= (1 << pos);
    } else {
        *byte &= ~(1 << pos);
    }
}

int encrypt(FILE* const in, FILE* const out, const int n, unsigned char** const codesTable){
    int pos = MAX_BYTE_POS;
    unsigned char inByte = 0;
    unsigned char outByte = 0;
    int cnt = 0;
    while(cnt < n){
        if(fread(&inByte, sizeof(unsigned char), 1, in) == 0){
            return 0;
        }
        const unsigned char* const code = codesTable[inByte];
        for(int j = 0; code[j] != '\0'; ++j){
            if(pos > -1){
                writeBit(&outByte, code[j] == '1', pos);
                --pos;
            } else {
                if(fwrite(&outByte, sizeof(unsigned char), 1, out) == 0){
                    return 1;
                }
                outByte = 0;
                pos = MAX_BYTE_POS;
                writeBit(&outByte, code[j] == '1', pos);
                --pos;
            }
        }
        ++cnt;
    }

    const unsigned char* const endCode = codesTable[MAX_CODE_INX];
    for(int j = 0; endCode[j] != '\0'; ++j){
        if(pos > -1){
            writeBit(&outByte, endCode[j] == '1', pos);
            --pos;
        } else {
            if(fwrite(&outByte, sizeof(unsigned char), 1, out) == 0){
                return 1;
            }
            outByte = 0;
            pos = MAX_BYTE_POS;
            writeBit(&outByte, endCode[j] == '1', pos);
            --pos;
        }
    }

    if(pos < MAX_BYTE_POS){
        if(fwrite(&outByte, sizeof(unsigned char), 1, out) == 0){
            return 1;
        }
    }

    return 0;
}

static int getBit(const int input, const int pos){
    return (input & (1 << pos));
}

int decrypt(FILE* const stream, Tree* const huffmanTree, char* outName){
    if(getTreeKeyLen(huffmanTree) == -1){
        return 0;
    }
    const Tree* curNode = huffmanTree;
    unsigned char inputCode = 0;
    int outFlag = 1;
    FILE* outfile = fopen(outName, "w+");

    while(outFlag){
        if(fread(&inputCode, sizeof(unsigned char), 1, stream) == 0){
            return 1;
        }
        for(int i = MAX_BYTE_POS; i > -1; --i){
            if(getBit(inputCode, i)){
                curNode = getRightTree(curNode);
            } else {
                curNode = getLeftTree(curNode);
            }
            if(getLeftTree(curNode) == NULL && getRightTree(curNode) == NULL){
                const unsigned char* const str = getTreeKey(curNode);
                if(getTreeKeyLen(curNode) == -1){
                    outFlag = 0;
                    break;
                }
                fprintf(outfile, "%c", str[0]);
                curNode = huffmanTree;
            }
        }
    }
    return 0;
}
