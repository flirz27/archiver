#ifndef LAB5_BUFFER_H
#define LAB5_BUFFER_H

typedef struct Buffer Buffer;

int addToBuffer(Buffer* const buffer, const unsigned char character);
Buffer* createBuffer(const int size);
int deleteBuffer(Buffer* const buffer);
const unsigned char* getBufferData(const Buffer* const buffer);
void popBuffer(Buffer* const buffer);
void refreshBuffer(Buffer* const buffer);

#endif
