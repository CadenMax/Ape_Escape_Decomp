#include "ctx.h"

typedef struct {
    u16 unk00[0x33];
    u16 rightMag;                       // 0x66 copy of Pad.rightMag (0-127)
    u16 unk68[4];
    s16 rightFwd : 16;                  // 0x70 copy of Pad.rightFwd (right stick along the facing; 0x1000 while blocked)
} Scratch;

s32 PlayerCond_RightHeldForward_80064DDC(void) {
    Scratch *p = (Scratch *)0x1F800000;
    s32 ret = 0;

    if (p->rightMag != 0) {
        ret = p->rightFwd > 0xDDB;
    }

    return ret;
}
