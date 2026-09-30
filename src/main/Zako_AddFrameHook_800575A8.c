#include "ctx.h"

typedef struct {
    u8 unk0[5];
    u8 unk5;
} Struct800E7860;

extern u8 D_800E7865_zakoFrameHookCount;
extern Struct800E7860 D_800E7860_zakoGen;
extern s32 D_800B8DE0_zakoFrameHooks[2];

s32 Zako_AddFrameHook_800575A8(s32 hook) {
    s32 i;

    if (D_800E7865_zakoFrameHookCount >= 2) {
        return 0;
    }
    for (i = 1; i >= 0; i--) {
        if (D_800B8DE0_zakoFrameHooks[i] == hook) {
            return 2;
        }
    }
    D_800B8DE0_zakoFrameHooks[D_800E7860_zakoGen.unk5] = hook;
    D_800E7860_zakoGen.unk5++;
    return 1;
}
