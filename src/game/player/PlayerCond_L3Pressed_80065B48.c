#include "ctx.h"

typedef struct {
    s32 unk00[21];
    s32 held;                           // 0x54 copy of Pad.held (0 or masked while input is blocked)
    s32 changed;                        // 0x58 copy of Pad.changed; held & changed = newly pressed
    u16 leftState;                      // 0x5C copy of Pad.state.s.left: 0 idle, 2 / 4 / 8 by leftMag
} PadRegs;

// Player condition 50: L3 newly pressed with the stick neutral. States 1 and 2 go to 0x10 (take cover)
// on it; see PlayerCond_L3Held_80065274.
s32 PlayerCond_L3Pressed_80065B48(void) {
    u32 ret;
    PadRegs *p;

    p = (PadRegs *)0x1F800000;
    ret = 0;

    if (*(u16 *)0x1F80005C == 0) {
        ret = ret < (u32)(p->held & p->changed & 0x200);
    }

    return ret;
}
