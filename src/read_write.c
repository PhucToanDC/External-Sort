#include "read_write.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int saveArrayToBinFile(const char* filename, const uint32_t* arr, size_t arrSize) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error [Save array]: Cannot open file!");
        return -1;
    }
    // setvbuf(fp, NULL, _IOFBF, 1024*1024);
    size_t written = fwrite(arr, sizeof(uint32_t), arrSize, fp);
    fclose(fp);

    if (written != arrSize) {
        fprintf(stderr, "Error [Save array]: Save file failed!\n");
        remove(filename);
        return -1;
    }
    return 0;
}

int initInputBuffer(InputBuffer* inputBuf, size_t bufSize, FILE* fp) {
    inputBuf->data = (uint32_t*)malloc(bufSize*sizeof(uint32_t));
    if (inputBuf->data == NULL) return -1;
    inputBuf->size = bufSize;
    inputBuf->pos = 0;
    inputBuf->count = fread(inputBuf->data, sizeof(uint32_t), bufSize, fp);
    inputBuf->fp = fp;
    return 0;
}
int initOutputBuffer(OutputBuffer* outputBuf, size_t bufSize, FILE* fp) {
    outputBuf->data = (uint32_t*)malloc(bufSize*sizeof(uint32_t));
    if (outputBuf->data == NULL) return -1;
    outputBuf->size = bufSize;
    outputBuf->pos = 0;
    outputBuf->fp = fp;
    return 0;
}
void freeInputBuffer(InputBuffer* inputBuf) {
    if (inputBuf->data) free(inputBuf->data);
}
void freeOutputBuffer(OutputBuffer* outputBuf) {
    if (outputBuf->data) free(outputBuf->data);
}

int readFromBuffer(InputBuffer* inputBuf, uint32_t* value) {
    if (inputBuf->pos >= inputBuf->count) {
        inputBuf->pos = 0;
        inputBuf->count = fread(inputBuf->data, sizeof(uint32_t), inputBuf->size, inputBuf->fp);
        if (inputBuf->count == 0) return 0;
    }
    *value = inputBuf->data[inputBuf->pos++];
    return 1;
}
void writeToBuffer(OutputBuffer* outputBuf, uint32_t value) {
    outputBuf->data[outputBuf->pos++] = value;
    if (outputBuf->pos >= outputBuf->size) {
        fwrite(outputBuf->data, sizeof(uint32_t), outputBuf->size, outputBuf->fp);
        outputBuf->pos = 0;
    }
}

void flushOutputBuffer(OutputBuffer* outputBuf) {
    if (outputBuf->pos > 0) {
        fwrite(outputBuf->data, sizeof(uint32_t), outputBuf->pos, outputBuf->fp);
        outputBuf->pos = 0;
    }
}