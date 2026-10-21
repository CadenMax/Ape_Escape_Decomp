#include "ctx.h"

typedef struct {
    u8 unk00[0x66];
    u16 rightMag;                       // 0x66 copy of Pad.rightMag (0-127)
    u8 unk68[8];
    u16 rightFwd;                       // 0x70 copy of Pad.rightFwd (right stick along the facing; 0x1000 while blocked)
} Scratch;

s32 PlayerCond_RightHeldBack_80064E0C(void) {
    s32 ret;
    s16 v;

    ret = 0;

    if (((Scratch *)0x1F800000)->rightMag != 0) {
        v = ((Scratch *)0x1F800000)->rightFwd;
        ret = v < -0xDDB;
    }

    return ret;
}
