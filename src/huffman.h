#ifndef LAB5_HUFFMAN_H
#define LAB5_HUFFMAN_H

#include "buffer.h"
#include "list.h"
#include "tree.h"

#include <stdio.h>

#define MAX_BUF_SIZE 10000
#define MAX_BYTE_POS 7
#define MAX_CODE_INX 256

Tree* createHuffmanTree(const int* const table);
int decrypt(FILE* const stream, Tree* const htree, char* outName);
void deleteCodeTable(unsigned char** const table);
unsigned char** getHuffmanCodes(Tree* const htree);
int encrypt(FILE* const in, FILE* const out, const int n, unsigned char** const codesTable);

#endif
