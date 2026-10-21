#include "ctx.h"

extern s8 D_800EC392_heldGadget;

typedef struct ScratchData {
    u8 pad0[0x66];
    u16 rightMag;                       // 0x66 copy of Pad.rightMag (0-127)
    u8 pad68[0x70 - 0x68];
    s16 rightFwd;                       // 0x70 copy of Pad.rightFwd (right stick along the facing; 0x1000 while blocked)
} ScratchData;

#define SCRATCH ((ScratchData *)0x1F800000)

s32 PlayerCond_SlingshotPullBack_800651D8(void) {
    s32 ret;

    ret = 0;

    if ((SCRATCH->rightFwd < -0xB50) && (SCRATCH->rightMag >= 0x6FU)) {
        ret = D_800EC392_heldGadget == 3;
    }

    return ret;
}
