#include "ctx.h"
#include "boxing.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135E00_randSeed = 0;

void Boxing_SeedRand_80111D28(void) {
    D_80135E00_randSeed = 0x1234;
}
