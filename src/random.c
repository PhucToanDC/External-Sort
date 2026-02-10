#include <stdint.h>
#include <time.h>
#include "random.h"

// typedef struct RandomNumGen
// {
//     uint32_t state;
// } RandomNumGen;

void initRandomNumGen(RandomNumGen *rng) {
    uint32_t seed = (uint32_t)time(NULL);
    rng->state = seed ? seed : 1;
}

uint32_t randomXorShift32(RandomNumGen *rng) {
    uint32_t x = rng->state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng->state = x;
    return x;
}