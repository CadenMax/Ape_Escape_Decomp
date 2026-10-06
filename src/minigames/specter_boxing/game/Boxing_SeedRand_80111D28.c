#include "ctx.h"

extern s16 D_80135E00_randSeed;

void Boxing_SeedRand_80111D28(void) {
    D_80135E00_randSeed = 0x1234;
}
