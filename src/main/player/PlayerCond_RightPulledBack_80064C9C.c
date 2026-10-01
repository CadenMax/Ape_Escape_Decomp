#include "ctx.h"

typedef struct {
    u8 pad0[0x66];
    u16 unk66;
    u8 pad68[8];
    u16 unk70;
} ScratchPad;

#define SCRATCH ((ScratchPad *)0x1F800000)

s32 PlayerCond_RightPulledBack_80064C9C(void) {
    s32 ret;

    ret = 0;
    if ((s16) SCRATCH->unk70 < -0xB50) {
        ret = (SCRATCH->unk66 < 0x6F) ^ 1;
    }
    return ret;
}
