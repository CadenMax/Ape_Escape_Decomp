#include "ctx.h"

typedef struct Scratch {
    u8 unk0[0x5E];
    u16 rightState;                     // 0x5E copy of Pad.state.s.right: 0 idle, 4 / 8 flick, 0x80 held, 0x10 / 0x20 spinning
    u8 unk60[0x10];
    s16 rightFwd : 16;                  // 0x70 copy of Pad.rightFwd (right stick along the facing; 0x1000 while blocked)
} Scratch;

extern s8 D_800EC392_heldGadget;

s32 PlayerCond_NetFlickForward_8006518C(void) {
    s32 ret;
    Scratch *p;

    ret = 0;
    p = (Scratch *)0x1F800000;
    if (p->rightFwd >= 0xB51) {
        if (p->rightState & 0xC) {
            ret = (D_800EC392_heldGadget == 1);
        }
    }

    return ret;
}
