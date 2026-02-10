#ifndef READ_WRITE_H
#define READ_WRITE_H

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint32_t* data;
    size_t pos;
    size_t count;
    size_t size;
    FILE* fp;
} InputBuffer;

typedef struct {
    uint32_t* data;
    size_t pos;
    size_t size;
    FILE* fp;
} OutputBuffer;

int saveArrayToBinFile(const char* filename, const uint32_t* arr, size_t arrSize);

int initInputBuffer(InputBuffer* inputBuf, size_t bufSize, FILE* fp);
int initOutputBuffer(OutputBuffer* outputBuf, size_t bufSize, FILE* fp);
void freeInputBuffer(InputBuffer* inputBuf);
void freeOutputBuffer(OutputBuffer* outputBuf);

int readFromBuffer(InputBuffer* inputBuf, uint32_t* value);
void writeToBuffer(OutputBuffer* outputBuf, uint32_t value);
void flushOutputBuffer(OutputBuffer* outputBuf);

#endif