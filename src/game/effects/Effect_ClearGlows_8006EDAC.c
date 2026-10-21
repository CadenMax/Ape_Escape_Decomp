#include "ctx.h"

typedef struct {
    u8 unk0[0xA];
    u8 life;                            // 0x0A 0 = free
    u8 unkB[5];
} Struct800F50D0;

extern Struct800F50D0 D_800F50D0_glows[];
extern u8 D_800B1C54_glowNext;

// Clears the 8 glow entries of D_800F50D0_glows and the cursor D_800B1C54_glowNext. Called by Effects_ClearPools_8006AA10.
void Effect_ClearGlows_8006EDAC(void) {
    s32 i;
    u8 *base;
    Struct800F50D0 *p;

    i = 7;
    base = (u8 *)D_800F50D0_glows;
    p = (Struct800F50D0 *)(base + 0x70);
    do {
        p->life = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);

    D_800B1C54_glowNext = 0;
}
