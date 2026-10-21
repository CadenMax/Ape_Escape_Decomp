#include "ctx.h"

typedef struct {
    u8 pad0[0x5E];
    u16 rightState;                     // 0x5E copy of Pad.state.s.right: 0 idle, 4 / 8 flick, 0x80 held, 0x10 / 0x20 spinning
    u8 pad60[0x1C];
    u16 rightTravel;                    // 0x7C copy of Pad.rightTravel (right stick shaking)
} SioRegs;

s32 PlayerCond_RightSpinOrShake_80064ECC(void) {
    SioRegs *regs;
    s32 ret;

    regs = (SioRegs *)0x1F800000;
    ret = 0;

    if ((regs->rightState & 0x30) || (s16)regs->rightTravel >= 0x321) {
        ret = 1;
    }

    return ret;
}
