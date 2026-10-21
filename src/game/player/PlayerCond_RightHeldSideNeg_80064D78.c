#include "ctx.h"

typedef struct {
    u16 unk00[0x33];
    u16 rightMag;                       // 0x66 copy of Pad.rightMag (0-127)
    u16 unk68[5];
    s16 rightSide : 16;                 // 0x72 copy of Pad.rightSide (right stick across the facing)
} Scratch;

s32 PlayerCond_RightHeldSideNeg_80064D78(void) {
    Scratch *p = (Scratch *)0x1F800000;
    s32 ret = 0;

    if (p->rightMag != 0) {
        ret = p->rightSide < -0xDDB;
    }

    return ret;
}
