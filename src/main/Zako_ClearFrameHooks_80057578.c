#include "ctx.h"

extern u8 D_800E7865_zakoFrameHookCount;
extern u32 D_800B8DE0_zakoFrameHooks[];

void Zako_ClearFrameHooks_80057578(void) {
    s32 *var_v0;
    s32 var_v1;
    u8 *base;

    D_800E7865_zakoFrameHookCount = 0;
    var_v1 = 1;
    base = (u8 *)D_800B8DE0_zakoFrameHooks;
    var_v0 = (s32 *)(base + 4);
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
}
