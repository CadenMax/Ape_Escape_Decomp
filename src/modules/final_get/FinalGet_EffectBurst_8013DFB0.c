#include "ctx.h"

extern void Effect_SpawnFrom_8006974C(s32 a, s32 b, void *c, s32 d);
extern u8 D_80141F88_effectScripts[];

void FinalGet_EffectBurst_8013DFB0(s32 pos) {
    s32 n;

    n = 0x10;
    do {
        Effect_SpawnFrom_8006974C(0xC9, pos, D_80141F88_effectScripts, 0);
        Effect_SpawnFrom_8006974C(0xCA, pos, D_80141F88_effectScripts, 0);
        n -= 1;
    } while (n > 0);
}
