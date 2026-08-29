#include "ctx.h"

typedef struct Obj8013F484 {
    char pad0[0x44];
    u16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
} Obj8013F484;

extern void func_8006D5A8(SVECTOR *v);
extern void func_80058240(Obj8013F484 *o, s16 a, s16 b, s16 c, s32 d, s32 e, s32 f);

void func_8013F484(Obj8013F484 *arg0, s16 arg1, s16 arg2, s16 arg3) {
    SVECTOR sp20;

    sp20.vx = arg1;
    sp20.vy = arg2;
    sp20.vz = arg3;
    func_8006D5A8(&sp20);
    func_80058240(arg0, (s16)(arg0->unk44 + 0x32), sp20.vx, sp20.vy, (s32)sp20.vz, (s32)arg0->unk48, (s32)arg0->unk4A);
}
