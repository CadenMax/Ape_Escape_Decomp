#include "ctx.h"

typedef struct Scratch {
    char pad0[0x5E];
    u16 rightState;                     // 0x5E copy of Pad.state.s.right: 0 idle, 4 / 8 flick, 0x80 held, 0x10 / 0x20 spinning
    char pad60[0x18];
    u16 rightSpin;                      // 0x78 copy of Pad.rightSpin (signed spin score)
} Scratch;

s32 PlayerCond_RightSpinFast_80065148(void) {
    Scratch *p;
    s32 ret;
    s32 val;

    ret = 0;
    p = (Scratch *)0x1F800000;
    if (p->rightState & 0x30) {
        val = (s16)p->rightSpin;
        if (val < 0) {
            val = -val;
        }

        ret = (val < 0x15) ^ 1;
    }

    return ret;
}
