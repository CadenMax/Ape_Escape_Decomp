#include "ctx.h"

extern u8 D_800E7865_zakoFrameHookCount;
extern u32 D_800B8DE0_zakoFrameHooks[];

void Zako_ClearFrameHooks_80057578(void) {
    s32 *p;
    s32 i;
    u8 *base;

    D_800E7865_zakoFrameHookCount = 0;
    i = 1;
    base = (u8 *)D_800B8DE0_zakoFrameHooks;
    p = (s32 *)(base + 4);
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
