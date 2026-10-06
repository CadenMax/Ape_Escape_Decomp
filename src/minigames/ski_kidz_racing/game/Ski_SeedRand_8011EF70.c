#include "ctx.h"

extern s16 D_801404C8_randSeed;

void Ski_SeedRand_8011EF70(void) {
    D_801404C8_randSeed = 0x1234;
}
