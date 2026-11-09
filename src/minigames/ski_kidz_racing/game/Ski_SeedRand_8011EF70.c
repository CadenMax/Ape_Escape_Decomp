#include "ctx.h"
#include "ski.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_801404C8_randSeed = 0;

void Ski_SeedRand_8011EF70(void) {
    D_801404C8_randSeed = 0x1234;
}
