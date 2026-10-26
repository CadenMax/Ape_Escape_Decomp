#include "ctx.h"
#include "zako.h"

extern u8 D_800E7865_zakoFrameHookCount;
extern s32 D_800B8DE0_zakoFrameHooks[2];

s32 Zako_AddFrameHook_800575A8(void *hook) {
    s32 i;

    if (D_800E7865_zakoFrameHookCount >= 2) {
        return 0;
    }

    for (i = 1; i >= 0; i--) {
        if (D_800B8DE0_zakoFrameHooks[i] == (s32)hook) {
            return 2;
        }
    }

    D_800B8DE0_zakoFrameHooks[D_800E7860_zakoGen.hookCount] = (s32)hook;
    D_800E7860_zakoGen.hookCount++;
    return 1;
}
