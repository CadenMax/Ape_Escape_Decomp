#include "ctx.h"

typedef struct {
    s32 unk00[21];
    s32 unk54;
    s32 unk58;
    u16 unk5C;
} PadRegs;

// Player condition 50: L3 newly pressed with the stick neutral (dive).
s32 PlayerCond_DivePressed_80065B48(void) {
    u32 var_a0;
    PadRegs *p;

    p = (PadRegs *)0x1F800000;
    var_a0 = 0;
    if (*(u16 *)0x1F80005C == 0) {
        var_a0 = var_a0 < (u32)(p->unk54 & p->unk58 & 0x200);
    }
    return var_a0;
}
