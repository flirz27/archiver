#include "huffman.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Tree{
    unsigned char* key;
    int keyLen;
    int frequency;
    struct Tree* left;
    struct Tree* right;
};

Tree* copyTree(const Tree* const tree){
    Tree* const copy = createTree();
    if(copy == NULL){
        return NULL;
    }
    copy->keyLen = tree->keyLen;
    copy->frequency = tree->frequency;
    if(addToTree(copy, getTreeKey(tree), getTreeKeyLen(tree), getTreeKeyFreq(tree))){
        destroyTree(copy);
        return NULL;
    }
    if(tree->left != NULL){
        copy->left = copyTree(tree->left);
        if(copy->left == NULL){
            destroyTree(copy);
            return NULL;
        }
    }
    if(tree->right != NULL){
        copy->right= copyTree(tree->right);
        if(copy->right == NULL){
            destroyTree(copy);
            return NULL;
        }
    }
    return copy;
}

const Tree* getRightTree(const Tree* const tree){
    return tree->right;
}

const Tree* getLeftTree(const Tree* const tree){
    return tree->left;
}

Tree* createTree(void){
    Tree* const tree = malloc(sizeof(Tree));
    if (tree == NULL) {
        return NULL;
    }
    tree->left = NULL;
    tree->right = NULL;
    tree->keyLen = 0;
    tree->frequency = 0;
    tree->key = NULL;
    return tree;
}

int addToTree(Tree* const tree, const unsigned char* const key, const int keyLen, const int freq){
    if (tree->key != NULL) {
        free(tree->key);
    }
    if (keyLen > 0){
        tree->key = calloc(keyLen, sizeof(unsigned char));
    }
    tree->keyLen = keyLen;
    for (int i = 0; i < keyLen; ++i){
        tree->key[i] = key[i];
    }
    tree->frequency = freq;
    return 0;
}

void destroyTree(Tree* const tree){
    if (tree == NULL){
        return;
    }
    destroyTree(tree->left);
    destroyTree(tree->right);
    free(tree->key);
    free(tree);
}

const unsigned char* getTreeKey(const Tree* const tree){
    return tree->key;
}

int getTreeKeyFreq(const Tree* const tree){
    return tree->frequency;
}

int addChildToTree(Tree* const tree, Tree* const child){
    if (tree->left == NULL){
        tree->left = child;
        return 0;
    }
    else if (tree->right == NULL){
        tree->right = child;
        return 0;
    }
    return 1;
}

void writeTreeInFile(FILE* const file, const Tree* const node){
    if (node == NULL){
        const unsigned char null = ' ';
        fwrite(&null, sizeof(unsigned char), 1, file);
        return;
    }
    if (node->keyLen == -1){
        const unsigned char marker = '2';
        fwrite(&marker, sizeof(unsigned char), 1, file);
    }
    else if (node->left == NULL && node->right == NULL){
        const unsigned char marker = '1';
        fwrite(&marker, sizeof(unsigned char), 1, file);
        const unsigned char character = getTreeKey(node)[0];
        fwrite(&character, sizeof(unsigned char), 1, file);
    }
    else {
        const unsigned char leaf = '0';
        fwrite(&leaf, sizeof(unsigned char), 1, file);
    }
    writeTreeInFile(file, node->left);
    writeTreeInFile(file, node->right);
}

Tree* readTreeFromFile(FILE* const file){
    int input = 0;
    unsigned char character = 0;
    if (fread(&input, sizeof(unsigned char), 1, file) == 0){
        return NULL;
    }
    if (input == ' ' || input == EOF){
        return NULL;
    }
    Tree* const node = createTree();
    if (node == NULL) {
        return NULL;
    }
    node->key = calloc(1, sizeof(unsigned char));
    if(node->key == NULL){
        destroyTree(node);
        return NULL;
    }
    if (input == '2') {
        node->keyLen = -1;
    }
    if (input == '1'){
        if (fread(&character, sizeof(unsigned char), 1, file) == 0){
            destroyTree(node);
            return NULL;
        }
        node->key[0] = character;
        node->keyLen = 1;
    }
    node->left = readTreeFromFile(file);
    node->right = readTreeFromFile(file);
    return node;
}

int getTreeKeyLen(const Tree* const node){
    return node->keyLen;
}
