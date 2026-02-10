#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include "radixSort_uint32.h"

int radixSort(uint32_t** arr, size_t n) {
    uint32_t* output = (uint32_t*)malloc(n*sizeof(uint32_t));
    if (output == NULL) {
        fprintf(stderr, "Error [Radix Sort]: Cannot allocate memory!\n");
        return -1;
    }

    for (int shift = 0; shift < 32; shift += 8) {
        uint32_t count[256] = {0};

        for (size_t i = 0; i < n; i++) {
            uint8_t byte = ((*arr)[i] >> shift) & 0xFF;
            count[byte]++;
        }

        for (int i = 1; i < 256; i++) {
            count[i] += count[i-1];
        }

        for (size_t i = n; i > 0; i--) {
            uint8_t byte = ((*arr)[i-1] >> shift) & 0xFF;
            output[count[byte] - 1] = (*arr)[i-1];
            count[byte]--;
        }

        // memcpy(arr, output, n*sizeof(uint32_t));
        uint32_t* temp = *arr;
        *arr = output;
        output = temp;
    }
    free(output);
    return 0;
}