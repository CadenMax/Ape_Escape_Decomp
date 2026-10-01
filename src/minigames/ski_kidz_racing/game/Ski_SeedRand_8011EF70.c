#include "ctx.h"

extern s16 D_800BCF90_randSeed;

void Ski_SeedRand_8011EF70(void) {
    D_800BCF90_randSeed = 0x1234;
}
