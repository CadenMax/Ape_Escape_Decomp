#include "ctx.h"

extern s16 D_800BCEFC_randSeed;

void Boxing_SeedRand_80111D28(void) {
    D_800BCEFC_randSeed = 0x1234;
}
