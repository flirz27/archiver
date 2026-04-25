#include "huffman.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

struct Buffer{
    unsigned char* data;
    int maxSize;
    int curSize;
};

const unsigned char* getBufferData(const Buffer* const buffer){
    if (buffer == NULL) {
        return NULL;
    }
    return buffer->data;
}

void refreshBuffer(Buffer* const buffer){
    if (buffer == NULL || buffer->data == NULL){
        return;
    }
    memset(buffer->data, '\0', buffer->curSize);
    buffer->curSize = 0;
}

static int changeBufferSize(Buffer* const buffer, const int newSize){
    if (buffer == NULL || newSize <= 0){
        return 1;
    }
    unsigned char* temp = realloc(buffer->data, newSize);
    if (temp == NULL) {
        return 1;
    }
    buffer->data = temp;
    buffer->maxSize = newSize;
    return 0;
}

int addToBuffer(Buffer* const buffer, const unsigned char character){
    if (buffer == NULL){
        return 1;
    }
    if (buffer->curSize == INT_MAX){
        return 1;
    }
    if (buffer->curSize + 1 > buffer->maxSize){
        const int increment = MAX_BUF_SIZE / 10;
        int newSize;
        if (increment > INT_MAX - buffer->maxSize){
            return 1;
        }
        newSize = buffer->maxSize + increment;
        if (changeBufferSize(buffer, newSize)){
            return 1;
        }
    }
    buffer->data[buffer->curSize] = character;
    ++buffer->curSize;
    return 0;
}

Buffer* createBuffer(const int size){
    if (size <= 0) {
        return NULL;
    }
    Buffer* buffer = calloc(1, sizeof(Buffer));
    if (buffer == NULL){
        return NULL;
    }
    buffer->data = calloc(size, sizeof(unsigned char));
    if (buffer->data == NULL){
        free(buffer);
        return NULL;
    }
    buffer->maxSize = size;
    buffer->curSize = 0;
    return buffer;
}

int deleteBuffer(Buffer* const buffer){
    if (buffer == NULL){
        return 1;
    }
    free(buffer->data);
    free(buffer);
    return 0;
}

void popBuffer(Buffer* const buffer){
    if (buffer == NULL || buffer->curSize <= 0) {
        return;
    }
    buffer->data[buffer->curSize - 1] = '\0';
    --buffer->curSize;
}
