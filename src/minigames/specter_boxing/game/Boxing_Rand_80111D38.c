#include "ctx.h"
#include "boxing.h"

extern u16 D_80135E00_randSeed;

s16 Boxing_Rand_80111D38(void) {
    u16 t;

    t = D_80135E00_randSeed - 0x789B;
    t = (t >> 7) | (t << 9);
    t ^= 0xBCDE;
    t = (t >> 2) | (t << 14);
    t += 0x1969;
    t = (t >> 1) | (t << 15);
    D_80135E00_randSeed += t;
    return D_80135E00_randSeed;
}
