#include "ctx.h"

extern u8 D_800E7865_zakoFrameHookCount;
extern u32 D_800B8DE0_zakoFrameHooks[];

void Zako_ClearFrameHooks_80057578(void) {
    u32 *p;
    s32 i;
    u32 *base;

    D_800E7865_zakoFrameHookCount = 0;
    i = 1;
    base = D_800B8DE0_zakoFrameHooks;
    p = base + 1;
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
