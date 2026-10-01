#include "ctx.h"
extern s16 D_800BCF90_randSeed;
extern u8 D_80179BD0_padBufs[];
s16 Ski_Rand_8011EF80(void) {
    s32 t, u;
    t = (D_800BCF90_randSeed - 0x789B) & 0xFFFF;
    u = (t << 9) | (t >> 7);
    t = (u ^ 0xBCDE) & 0xFFFF;
    u = (t << 14) | (t >> 2);
    t = (u + 0x1969) & 0xFFFF;
    u = (t << 15) | (t >> 1);
    D_800BCF90_randSeed = D_800BCF90_randSeed + u + D_80179BD0_padBufs[4] + D_80179BD0_padBufs[5] + D_80179BD0_padBufs[6] + D_80179BD0_padBufs[7];
    return D_800BCF90_randSeed;
}
