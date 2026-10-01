#include "ctx.h"

typedef struct {
    s32 unk00[21];
    s32 unk54;
    s32 unk58;
    u16 unk5C;
} PadRegs;

// Player condition 50: L3 newly pressed with the stick neutral. States 1 and 2 go to 0x10 (take cover)
// on it; see PlayerCond_L3Held_80065274.
s32 PlayerCond_L3Pressed_80065B48(void) {
    u32 ret;
    PadRegs *p;

    p = (PadRegs *)0x1F800000;
    ret = 0;
    if (*(u16 *)0x1F80005C == 0) {
        ret = ret < (u32)(p->unk54 & p->unk58 & 0x200);
    }
    return ret;
}
