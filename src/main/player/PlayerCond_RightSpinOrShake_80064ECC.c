#include "ctx.h"

typedef struct {
    u8 pad0[0x5E];
    u16 unk5E;
    u8 pad60[0x1C];
    u16 unk7C;
} SioRegs;

s32 PlayerCond_RightSpinOrShake_80064ECC(void) {
    SioRegs *regs;
    s32 ret;

    regs = (SioRegs *)0x1F800000;
    ret = 0;
    if ((regs->unk5E & 0x30) || (s16)regs->unk7C >= 0x321) {
        ret = 1;
    }
    return ret;
}
