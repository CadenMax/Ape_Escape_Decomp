#include "ctx.h"

typedef struct {
    u8 pad00[0x54];
    u32 unk54;
    u8 pad58[6];
    u16 unk5E;
} ScratchRegs;

s32 PlayerCond_R3Held_80065108(void) {
    ScratchRegs *p;
    u32 ret;

    p = (ScratchRegs *)0x1F800000;
    ret = 0;
    if (p->unk5E == 0) {
        ret = ret < (p->unk54 & 0x400);
    }
    return ret;
}
