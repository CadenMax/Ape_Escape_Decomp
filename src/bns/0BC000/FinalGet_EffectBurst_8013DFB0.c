#include "ctx.h"

extern void Effect_SpawnFrom_8006974C(s32 a, s32 b, void *c, s32 d);
extern u8 D_80141F88_fxScripts[];

void FinalGet_EffectBurst_8013DFB0(s32 arg0) {
    s32 var_s0;

    var_s0 = 0x10;
    do {
        Effect_SpawnFrom_8006974C(0xC9, arg0, D_80141F88_fxScripts, 0);
        Effect_SpawnFrom_8006974C(0xCA, arg0, D_80141F88_fxScripts, 0);
        var_s0 -= 1;
    } while (var_s0 > 0);
}
