#include "ctx.h"

typedef struct Unk8013ED30 {
    u8 unk00[0x44];
    u16 unk44;
    u16 unk46;
    s16 unk48;
    s16 unk4A;
} Unk8013ED30;

extern void func_8006D5A8(SVECTOR *);
extern void func_80058240(Unk8013ED30 *, s16, s16, s16, s32, s32, s32);

void func_8013ED30(Unk8013ED30 *arg0, s16 arg1, s16 arg2, s16 arg3) {
    SVECTOR sp20;

    sp20.vx = arg1;
    sp20.vy = arg2;
    sp20.vz = arg3;
    func_8006D5A8(&sp20);
    func_80058240(arg0, (s16)(arg0->unk44 + 0x32), sp20.vx, sp20.vy, (s32)sp20.vz, (s32)arg0->unk48, (s32)arg0->unk4A);
}
