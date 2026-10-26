#include "ctx.h"
#include "ski.h"
#include "pad.h"
extern s16 D_801404C8_randSeed;
extern PadRecv D_80179BD0_padBufs[];
s16 Ski_Rand_8011EF80(void) {
    s32 t, u;
    t = (D_801404C8_randSeed - 0x789B) & 0xFFFF;
    u = (t << 9) | (t >> 7);
    t = (u ^ 0xBCDE) & 0xFFFF;
    u = (t << 14) | (t >> 2);
    t = (u + 0x1969) & 0xFFFF;
    u = (t << 15) | (t >> 1);
    D_801404C8_randSeed = D_801404C8_randSeed + u + D_80179BD0_padBufs[0].rx + D_80179BD0_padBufs[0].ry + D_80179BD0_padBufs[0].lx + D_80179BD0_padBufs[0].ly;
    return D_801404C8_randSeed;
}
