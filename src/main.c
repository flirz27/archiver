#include "huffman.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]){
    char* filename = argv[2];
    FILE* inputFile = fopen(filename ,"rb");
    FILE* const stream = inputFile;
    char mode = *argv[1];

    if(mode == 'c'){
        int fileCnt = 0;
        int freqTable[MAX_CODE_INX + 1] = {0};
        freqTable[MAX_CODE_INX] = 1;
        unsigned char input = 0;

        while(1){
            if(fread(&input, sizeof(unsigned char), 1, stream) == 0){
                break;
            }
            ++fileCnt;
            ++freqTable[input];
        }

        rewind(stream);

        Tree* const huffmanTree = createHuffmanTree(freqTable);
        if(huffmanTree == NULL){
            fclose(stream);
            return 0;
        }

        unsigned char** const codesTable = getHuffmanCodes(huffmanTree);
        if(codesTable == NULL){
            destroyTree(huffmanTree);
            fclose(stream);
            return 0;
        }


        char* outFilename = argv[3];
        FILE* const out = fopen(outFilename, "wb");
        if(out == NULL){
            deleteCodeTable(codesTable);
            destroyTree(huffmanTree);
            fclose(stream);
            return 0;
        }
        if(encrypt(stream, out, fileCnt, codesTable)){
            deleteCodeTable(codesTable);
            destroyTree(huffmanTree);
            fclose(stream);
            fclose(out);
            return 0;
        }

        deleteCodeTable(codesTable);
        fclose(out);

        char threeName[FILENAME_MAX];
        sprintf(threeName, "%s%s", "htree_for_", filename);

        FILE* const treeFile = fopen(threeName, "w");
        if(treeFile == NULL){
            destroyTree(huffmanTree);
            fclose(stream);
            return 0;
        }
        writeTreeInFile(treeFile, huffmanTree);
        destroyTree(huffmanTree);
        fclose(treeFile);
    }

    if(mode == 'd'){
        FILE* const treeFile = fopen(argv[3], "rb");
        if(treeFile == NULL){
            fclose(stream);
            return 0;
        }
        Tree* const huffmanTree = readTreeFromFile(treeFile);
        fclose(treeFile);
        if(huffmanTree == NULL){
            fclose(stream);
            return 0;
        }

        char* outFilename = argv[4];

        if(decrypt(stream, huffmanTree, outFilename)){
            destroyTree(huffmanTree);
            fclose(stream);
            return 0;
        }

        destroyTree(huffmanTree);
    }

    fclose(stream);
    return 0;
}
