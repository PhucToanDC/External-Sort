#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "random.h"
#include "radixSort_uint32.h"
#include "read_write.h"
#include "heap.h"

#define TOTAL_ELEMENTS (1ULL << 32) // 2^32 numbers
#define NUM_CHUNK_ARRS 8
#define CHUNK_ARR_SIZE (TOTAL_ELEMENTS / NUM_CHUNK_ARRS)
#define INPUT_BUFFER_SIZE (2 * 1024 * 1024)
#define OUTPUT_BUFFER_SIZE (16 * 1024 * 1024)

void printArray(uint32_t* arr, size_t n);
void printResult(const char* filename);

int main() {
    // CREATE AND SORT ARRAYS
    uint32_t* arr = (uint32_t*)malloc(CHUNK_ARR_SIZE * sizeof(uint32_t));
    if (arr == NULL) {
        fprintf(stderr, "Error: Cannot allocate memory for arr!\n");
        return 1;
    }

    RandomNumGen rng;
    initRandomNumGen(&rng);

    double totalSortTimeTaken = 0;
    
    for (int chunk_id = 0; chunk_id < NUM_CHUNK_ARRS; chunk_id++) {
        for (size_t i = 0; i < CHUNK_ARR_SIZE; i++) {
            arr[i] = randomXorShift32(&rng);
        }

        clock_t start = clock();
        if (radixSort(&arr, CHUNK_ARR_SIZE) == -1) {
            return 1;
        }
        clock_t end = clock();
        double timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("Array %02d sorted in: %f seconds\n", chunk_id+1, timeTaken);
        totalSortTimeTaken += timeTaken;

        char filename[20];
        snprintf(filename, sizeof(filename), "array_%02d.bin", chunk_id+1);
        if (saveArrayToBinFile(filename, arr, CHUNK_ARR_SIZE) == 0) {
            printf("Saved array %d at: %s\n\n", chunk_id+1, filename);
        }
        else return 1;
    }
    free(arr);
    printf("Total sorting time: %.2f seconds - %.2f minutes\n", totalSortTimeTaken, totalSortTimeTaken/60);
    printf("\nMerging...\n");

    // MERGE ARRAYS
    InputBuffer inputBuf[NUM_CHUNK_ARRS];
    OutputBuffer outputBuf;

    HeapNode minHeap[NUM_CHUNK_ARRS];
    int heapSize = 0;

    for (int chunk_id = 0; chunk_id < NUM_CHUNK_ARRS; chunk_id++) {
        char filename[20];
        snprintf(filename, sizeof(filename), "array_%02d.bin", chunk_id+1);

        FILE* fp = fopen(filename, "rb");
        if (fp == NULL) {
            perror("Error: Cannot open input file!");
            return 1;
        }
        setvbuf(fp, NULL, _IONBF, 0);

        if (initInputBuffer(&inputBuf[chunk_id], INPUT_BUFFER_SIZE, fp) != 0) {
            fprintf(stderr, "Error: Failed to init input buffer %d!\n", chunk_id);
            return 1;
        }
    }

    const char* outputFilename = "sorted.bin";
    FILE* outputFile = fopen(outputFilename, "wb");
    if (outputFile == NULL) {
        perror("Error: Cannot open output file!");
        return 1;
    }

    if (initOutputBuffer(&outputBuf, OUTPUT_BUFFER_SIZE, outputFile) != 0) {
        fprintf(stderr, "Error: Failed to init output buffer!\n");
        return 1;
    }
    setvbuf(outputFile, NULL, _IONBF, 0);

    // Build Min-Heap
    for (int chunk_id = 0; chunk_id < NUM_CHUNK_ARRS; chunk_id++) {
        uint32_t val;
        if (readFromBuffer(&inputBuf[chunk_id], &val)) {
            minHeap[heapSize].value = val;
            minHeap[heapSize].fileIndex = chunk_id;
            heapSize++;
        }
    }
    buildMinHeap(minHeap, heapSize);

    size_t count = 0;

    clock_t start = clock();
    while (heapSize > 0) {
        writeToBuffer(&outputBuf, minHeap[0].value);
        count++;

        int srcFileIdx = minHeap[0].fileIndex;
        uint32_t nextVal;

        if (readFromBuffer(&inputBuf[srcFileIdx], &nextVal)) {
            minHeap[0].value = nextVal;
        } else {
            // End Of File
            minHeap[0] = minHeap[heapSize - 1];
            heapSize--;
        }

        if (heapSize > 0) {
            minHeapifyDown(minHeap, heapSize, 0);
        }
    }
    flushOutputBuffer(&outputBuf);

    clock_t end = clock();
    double timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;
    totalSortTimeTaken += timeTaken;
    printf("Result saved at: %s\n", outputFilename);
    printf("Total sorting & merging time: %.2f seconds - %.2f minutes\n", totalSortTimeTaken, totalSortTimeTaken/60);

    if (count == TOTAL_ELEMENTS) {
        printf("Merged Successfully! Sorted total: %llu elements\n", TOTAL_ELEMENTS);
    } else {
        printf("Merged failed!\n");
    }

    for (int i = 0; i < NUM_CHUNK_ARRS; i++) {
        fclose(inputBuf[i].fp);
        freeInputBuffer(&inputBuf[i]);
    }
    fclose(outputFile);
    freeOutputBuffer(&outputBuf);

    // printResult(outputFilename);
    
    return 0;
}

void printArray(uint32_t* arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%u\n", arr[i]);
    }
    printf("\n");
}

void printResult(const char* filename) {
    FILE* resultFile = fopen(filename, "rb");
    uint32_t val;
    uint32_t preVal;
    size_t count = 0;

    while (fread(&val, sizeof(uint32_t), 1, resultFile) == 1) {
        count++;
        printf("%10u\n", val);
        if (count > 1 && val < preVal) {
            printf("Error: Sorted failed!\n");
        }
        preVal = val;
    }
    fclose(resultFile);
    if (count != TOTAL_ELEMENTS) {
        printf("Error: Less elements than expected!\n");
    }
    else printf("Sorted Successfully!\n");
}