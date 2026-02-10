#ifndef RANDOM_H
#define RANDOM_H

#include <stdint.h>

typedef struct RandomNumGen
{
    uint32_t state;
} RandomNumGen;

void initRandomNumGen(RandomNumGen *rng);
uint32_t randomXorShift32(RandomNumGen *rng);

#endif