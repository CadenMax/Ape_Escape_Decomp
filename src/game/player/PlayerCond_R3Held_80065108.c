#include "ctx.h"

typedef struct {
    u8 pad00[0x54];
    u32 held;                           // 0x54 copy of Pad.held (0 or masked while input is blocked)
    u8 pad58[6];
    u16 rightState;                     // 0x5E copy of Pad.state.s.right: 0 idle, 4 / 8 flick, 0x80 held, 0x10 / 0x20 spinning
} ScratchRegs;

s32 PlayerCond_R3Held_80065108(void) {
    ScratchRegs *p;
    u32 ret;

    p = (ScratchRegs *)0x1F800000;
    ret = 0;

    if (p->rightState == 0) {
        ret = ret < (p->held & 0x400);
    }

    return ret;
}
