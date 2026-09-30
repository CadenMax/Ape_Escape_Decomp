#include "ctx.h"

typedef struct {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB[5];
} Struct800F50D0;

extern Struct800F50D0 D_800F50D0_glows[];
extern u8 D_800B1C54_glowNext;

// Clears the 8 rings of D_800F50D0_glows and the cursor D_800B1C54_glowNext. Called by Effects_ClearPools_8006AA10.
void Effect_ClearGlows_8006EDAC(void) {
    s32 var_v1;
    u8 *base;
    Struct800F50D0 *var_v0;

    var_v1 = 7;
    base = (u8 *)D_800F50D0_glows;
    var_v0 = (Struct800F50D0 *)(base + 0x70);
    do {
        var_v0->unkA = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
    D_800B1C54_glowNext = 0;
}
