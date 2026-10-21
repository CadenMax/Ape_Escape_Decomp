#include "ctx.h"

typedef struct {
    u8 pad0[0x66];
    u16 rightMag;                       // 0x66 copy of Pad.rightMag (0-127)
    u8 pad68[8];
    u16 rightFwd;                       // 0x70 copy of Pad.rightFwd (right stick along the facing; 0x1000 while blocked)
} ScratchPad;

#define SCRATCH ((ScratchPad *)0x1F800000)

s32 PlayerCond_RightPulledBack_80064C9C(void) {
    s32 ret;

    ret = 0;

    if ((s16) SCRATCH->rightFwd < -0xB50) {
        ret = (SCRATCH->rightMag < 0x6F) ^ 1;
    }

    return ret;
}
