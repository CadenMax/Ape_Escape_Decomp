#include "ctx.h"

extern s8 D_800EC392_heldGadget;

typedef struct ScratchData {
    u8 pad0[0x66];
    u16 unk66;
    u8 pad68[0x70 - 0x68];
    s16 unk70;
} ScratchData;

#define SCRATCH ((ScratchData *)0x1F800000)

s32 PlayerCond_SlingshotPullBack_800651D8(void) {
    s32 ret;

    ret = 0;
    if ((SCRATCH->unk70 < -0xB50) && (SCRATCH->unk66 >= 0x6FU)) {
        ret = D_800EC392_heldGadget == 3;
    }
    return ret;
}
